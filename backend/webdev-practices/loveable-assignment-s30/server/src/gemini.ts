import { GoogleGenAI } from "@google/genai";
import type { Content, Part } from "@google/genai";
import { runFileTools, tools } from "./tools.js";
import { Message } from "./types.js";

export async function generateWithGemini(latestMessage: string, messageHistory: Message[], systemPrompt: string): Promise<string> {
  const apiKey = process.env.GEMINI_API_KEY;
  if (!apiKey) {
    return "Mock mode: GEMINI_API_KEY is not configured, so no files were changed.";
  }

  const ai = new GoogleGenAI({ apiKey });
  const model = process.env.GEMINI_MODEL || "gemini-3.5-flash-lite";

  let prevMessage = ""
  for (const item of messageHistory) {
    prevMessage += `${item.role}: ${item.content}`
  }

  const contents: Content[] = [{
    role: "user", parts: [{
      ...messageHistory, text: `${systemPrompt} You can list, read, and write files in the project folder. Most changes go in src/App.tsx and src/styles.css. When finished, reply with a short summary for the user. ${prevMessage} user: ${latestMessage}`,
    }]
  }];

  for (let round = 0; round < 8; round++) {
    const result = await ai.models.generateContent({
      model,
      contents,
      config: { tools, systemInstruction: systemPrompt },
    });

    const calls = result.functionCalls ?? [];
    if (calls.length === 0) {
      let reply = result.text?.trim();
      if (!reply) throw new Error("Gemini returned an empty reply.");
      return reply;
    }

    const modelTurn = result.candidates?.[0]?.content;
    if (modelTurn) {
      contents.push(modelTurn);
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
  throw new Error("Exceeded maximum tool-calling rounds without a final response.");

}
