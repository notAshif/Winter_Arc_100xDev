import { fileURLToPath } from "node:url";
import { ApiError } from "@google/genai";
import cors from "cors";
import { config } from "dotenv";
import express from "express";
import { generateWithGemini } from "./gemini.js";
import { listProjectFiles } from "./projectFiles.js";
import type { Message, ProjectSnapshot } from "./types.js";

config({ path: [".env", fileURLToPath(new URL("../../.env", import.meta.url))] });

const app = express();
const port = Number(process.env.PORT ?? 8787);
const previewUrl = process.env.PROJECT_PREVIEW_URL ?? "http://localhost:5174";
const messageHistory: Message[] = [];
let updatingProject = false;

const systemPrompt = [
  "Use the conversation to understand the latest request for the React app in project/.",
  "Read the relevant files with the file tools before editing. Use paths relative to project/.",
  "Edit only the files needed. Prefer src/App.tsx and src/styles.css for page changes.",
  "When writing a file, send its complete contents and use existing dependencies.",
  "Briefly report what changed or what prevented the edit.",
].join("\n");

app.use(cors());
app.use(express.json({ limit: "1mb" }));

async function getProjectSnapshot(): Promise<ProjectSnapshot> {
  const files = await listProjectFiles();

  return {
    summary: "Editable React project",
    messageHistory: [...messageHistory],
    files,
    updatedAt: new Date().toISOString(),
    previewUrl,
  };
}

app.get("/api/health", (_request, response) => {
  response.json({ ok: true });
});

app.get("/api/project", async (_request, response) => {
  try {
    return response.json(await getProjectSnapshot());
  } catch (error) {
    console.error("Could not load project files:", error);
    return response.status(500).json({ error: "Could not load project files." });
  }
});

app.post("/api/messages", async (request, response) => {
  const message = request.body?.message;
  if (typeof message !== "string" || !message.trim()) {
    return response.status(400).json({ error: "Enter a message." });
  }

  if (updatingProject) {
    return response.status(409).json({ error: "A project update is already running." });
  }

  updatingProject = true;

  try {
    messageHistory.push({
      role: "user",
      content: message.trim(),
      createdAt: new Date().toISOString(),
    });

    const files = await listProjectFiles();
    const prompt = [
      `Project files: ${JSON.stringify(files.map((file) => file.path))}`,
      `Conversation: ${JSON.stringify(messageHistory)}`,
    ].join("\n");

    const assistantReply = await generateWithGemini(prompt, systemPrompt);
    messageHistory.push({
      role: "assistant",
      content: assistantReply,
      createdAt: new Date().toISOString(),
    });

    return response.json(await getProjectSnapshot());
  } catch (error) {
    if (error instanceof ApiError && error.status === 429) {
      return response.status(429).json({ error: "Gemini quota exceeded. Try again after your quota resets." });
    }

    console.error("Could not complete the project update:", error);
    return response.status(500).json({ error: "Could not complete the project update." });
  } finally {
    updatingProject = false;
  }
});

app.listen(port, () => {
  console.log(`Server listening on http://localhost:${port}`);
});
