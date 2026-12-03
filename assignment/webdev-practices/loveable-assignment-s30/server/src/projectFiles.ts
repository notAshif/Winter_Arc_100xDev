import { lstat, readdir, readFile, writeFile } from "node:fs/promises";
import path from "node:path";
import { fileURLToPath } from "node:url";
import type { ProjectFile } from "./types.js";

const currentFile = fileURLToPath(import.meta.url);
const currentDirectory = path.dirname(currentFile);
const projectRoot = path.resolve(currentDirectory, "../../project");

const editableExtensions = new Set([
  ".css",
  ".html",
  ".js",
  ".jsx",
  ".json",
  ".ts",
  ".tsx",
]);
const ignoredDirectories = new Set(["node_modules", "dist", ".vite"]);

export async function listProjectFiles(): Promise<ProjectFile[]> {
  if (!(await lstat(projectRoot)).isDirectory()) {
    throw new Error("The project root must be a regular directory.");
  }
  const paths = await walkProject(projectRoot);
  const files = await Promise.all(
    paths.map(async (filePath) => ({
      path: toProjectPath(filePath),
      content: await readFile(filePath, "utf8"),
    })),
  );

  return files.sort((left, right) => left.path.localeCompare(right.path));
}

export async function readProjectFile(relativePath: string): Promise<string> {
  const files = await listProjectFiles();
  const file = files.find((entry) => entry.path === relativePath);
  if (!file) throw new Error("Project file not found.");
  return file.content;
}

export async function writeProjectFile(relativePath: string, content: string): Promise<void> {
  if (typeof relativePath !== "string" || typeof content !== "string") {
    throw new Error("Expected a file path and text content.");
  }
  const files = await listProjectFiles();

  const file = files.find((entry) => entry.path === relativePath);
  if (!file) throw new Error("Project file not found.");

  const filePath = path.join(projectRoot, file.path);
  const stats = await lstat(filePath);
  if (!stats.isFile() || stats.nlink !== 1) {
    throw new Error("The editable project file must be a regular file without links.");
  }

  await writeFile(filePath, content, "utf8");
}

async function walkProject(directory: string): Promise<string[]> {
  const entries = await readdir(directory, { withFileTypes: true });
  const files: string[] = [];

  for (const entry of entries) {
    const fullPath = path.join(directory, entry.name);

    if (entry.isDirectory()) {
      if (!ignoredDirectories.has(entry.name)) {
        files.push(...(await walkProject(fullPath)));
      }
      continue;
    }

    if (entry.isFile() && editableExtensions.has(path.extname(entry.name))) {
      files.push(fullPath);
    }
  }

  return files;
}

function toProjectPath(filePath: string) {
  return path.relative(projectRoot, filePath).split(path.sep).join("/");
}
