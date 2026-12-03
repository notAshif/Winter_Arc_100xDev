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

const systemPrompt = "You help update a small React app.Use tools to read and write files in the project folder."

app.use(cors());
app.use(express.json({ limit: "1mb" }));

app.get("/api/health", (_request, response) => {
  response.json({ ok: true });
});

app.get("/api/project", async (_request, response) => {
  try {
    const files = await listProjectFiles();

    const snapshot: ProjectSnapshot = {
      summary: "Editable React project",
      messageHistory: [...messageHistory],
      files,
      updatedAt: new Date().toISOString(),
      previewUrl,
    };

    return response.status(200).json(snapshot);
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
 
    const assistantReply = await generateWithGemini(message, messageHistory, systemPrompt);

    messageHistory.push({
      role: "assistant",
      content: assistantReply,
      createdAt: new Date().toISOString(),
    });
    const snapshot: ProjectSnapshot = {
      summary: "Editable React project",
      messageHistory: [...messageHistory],
      files,
      updatedAt: new Date().toISOString(),
      previewUrl,
    };
    return response.status(200).json(snapshot);
  } catch (error) {

    return response.status(500).json({ error: "Internal server error" });

  } finally {
    updatingProject = false;
  }
});

app.listen(port, () => {
  console.log(`Server listening on http://localhost:${port}`);
});
