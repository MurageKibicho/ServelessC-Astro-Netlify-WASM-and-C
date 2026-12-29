import path from "node:path";
import { createRequire } from "node:module";

const require = createRequire(import.meta.url);
const { GetWasm } = require("./middleware/getWasm.cjs");

const wasmPath = path.join(
    process.cwd(),
    "wasm",
    "lookup.wasm"
);

function ProcessStrings(instance, strings)
{
    const wasm = instance.exports;
    const encoder = new TextEncoder();

    const pointers = wasm.malloc(strings.length * 4);

    if (!pointers && strings.length > 0)
        throw new Error("WASM allocation failed");

    const allocated = [];

    try
    {
        for (let i = 0; i < strings.length; i++)
        {
            const bytes = encoder.encode(strings[i] + "\0");

            const ptr = wasm.malloc(bytes.length);

            if (!ptr)
                throw new Error("WASM string allocation failed");

            allocated.push(ptr);

            new Uint8Array(
                wasm.memory.buffer,
                ptr,
                bytes.length
            ).set(bytes);

            new DataView(wasm.memory.buffer)
                .setUint32(pointers + i * 4, ptr, true);
        }

        wasm.process_strings(pointers, strings.length);
    }
    finally
    {
        allocated.forEach(ptr => wasm.free(ptr));

        if (pointers)
            wasm.free(pointers);
    }
}

export default async (request) =>
{
    try
    {
        const { instance } = await GetWasm(wasmPath);

        const result = instance.exports.CompiledCorrect();

        const strings = [
            "Kibicho",
            "Lookup",
            "WebAssembly",
            "Kenya"
        ];

        ProcessStrings(instance, strings);

        return Response.json({
            result,
            stringsProcessed: strings.length
        });
    }
    catch(error)
    {
        console.error("Calculation error:", error);

        return Response.json(
            { error: error.message },
            { status: 500 }
        );
    }
};
