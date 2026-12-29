import path from "node:path";
import { createRequire } from "node:module";

const require = createRequire(import.meta.url);

const { GetWasm } = require("./middleware/getWasm.cjs");

const wasmPath = path.join(
    process.cwd(),
    "wasm",
    "math.wasm"
);

export default async (request) =>
{
    try
    {
        const a = 10; 
        const b = 7;
        const wasm = await GetWasm(wasmPath);
        const result = wasm.exports.add(a, b);
        return Response.json({ result });
    }
    catch(error)
    {
        console.error("Calculation error:", error);
        return Response.json({ error: error.message },{ status: 500 });
    }
};
