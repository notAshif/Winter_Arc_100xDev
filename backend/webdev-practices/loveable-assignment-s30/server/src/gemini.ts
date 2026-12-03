import { GoogleGenAI } from "@google/genai";
import type { Content, Part } from "@google/genai";
import { runFileTools, tools } from "./tools.js";

export async function generateWithGemini(prompt: string, systemPrompt: string): Promise<string> {
  const apiKey = process.env.GEMINI_API_KEY;
  if (!apiKey) {
    return "Mock mode: GEMINI_API_KEY is not configured, so no files were changed.";
  }

  const ai = new GoogleGenAI({ apiKey });
  const model = process.env.GEMINI_MODEL || "gemini-3.5-flash-lite";
  const contents: Content[] = [{ role: "user", parts: [{ text: prompt }] }];


  while (true) {
    const result = await ai.models.generateContent({
      model,
      contents,
      config: { tools, systemInstruction: systemPrompt },
    });

    const calls = result.functionCalls ?? [];
    if (calls.length === 0) {
      const reply = result.text?.trim();
      if (!reply) throw new Error("Gemini returned an empty reply.");
      return reply;
    }

    const parts: Part[] = [];
    for (const call of calls) {
      parts.push({
        functionResponse: {
          id: call.id,
          name: call.name,
          response: await runFileTools(call),
        },
      });
    }

    contents.push({ role: "user", parts });
  }

  throw new Error("Gemini reached the file tool round limit.");
}
