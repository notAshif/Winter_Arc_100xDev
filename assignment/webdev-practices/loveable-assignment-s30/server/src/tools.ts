import { Type } from "@google/genai";
import type { FunctionCall, Tool } from "@google/genai";
import { listProjectFiles, readProjectFile, writeProjectFile } from "./projectFiles.js";

export const tools: Tool[] = [
  {
    functionDeclarations: [
      {
        name: "list_project_file",
        description: "List the paths of editable files in the React project.",
      },
      {
        name: "read_project_file",
        description: "Read the contents of an editable file using a project-relative path.",
        parameters: {
          type: Type.OBJECT,
          properties: { path: { type: Type.STRING } },
          required: ["path"],
        },
      },
      {
        name: "write_project_file",
        description: "Replace an existing editable file with the complete text provided.",
        parameters: {
          type: Type.OBJECT,
          properties: { path: { type: Type.STRING }, content: { type: Type.STRING } },
          required: ["path", "content"],
        },
      },
    ],
  },
];

export async function runFileTools(call: FunctionCall): Promise<Record<string, unknown>> {
  const { path, content } = call.args ?? {};

  try {
    if (call.name === "list_project_file") {
      const files = await listProjectFiles();
      return { path: files.map((file) => file.path) };
    }

    if (typeof path !== "string") {
      return { error: "Provide a project-relative path." };
    }

    if (call.name === "read_project_file") {
      return { path, content: await readProjectFile(path) };
    }

    if (call.name === "write_project_file" && typeof content === "string") {
      await writeProjectFile(path, content);
      return { path, written: true };
    }

    return { error: "Unknown file tool or missing required arguments." };
  } catch {
    return { error: "The file operation failed. Use an existing editable project path." };
  }
}
