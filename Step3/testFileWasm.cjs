import path from "node:path";
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const { GetWasm } = require("./middleware/getWasm.cjs");
const {GetFileNamesInDirectory} = require('./middleware/getFileNames.cjs');
const fileNameDirectoryPath = path.join(process.cwd(),'privatefiles');
const wasmPath = path.join(process.cwd(),"wasm","lookup.wasm");
const fs = require('node:fs/promises');

async function ProcessFiles(instance, filePaths)
{
    const wasm = instance.exports;
    const textEncoder = new TextEncoder();
    const fileCount = filePaths.length;
    if(fileCount === 0){return;}
    const filePointers = wasm.malloc(fileCount * 4);
    const fileNamePointers = wasm.malloc(fileCount * 4);
    const fileSizes = wasm.malloc(fileCount * 4);
    if(!filePointers || !fileSizes || !fileNamePointers)
    {
        if(fileNamePointers){wasm.free(fileNamePointers);}
        if(filePointers){wasm.free(filePointers);}
        if(fileSizes){wasm.free(fileSizes);}
        throw new Error("WASM allocation failed");
    }
    const allocated = [];
    try
    {
        for(let i = 0; i < fileCount; i++)
        {
            const fileBytes = await fs.readFile(path.join(fileNameDirectoryPath, filePaths[i]));
            const filePointer = wasm.malloc(fileBytes.length || 1);
            const fileNameBytes = textEncoder.encode(filePaths[i] + "\0");
            const fileNamePointer = wasm.malloc(fileNameBytes.length);
            if(!filePointer || !fileNamePointer){throw new Error("File allocation failed");}
            allocated.push(filePointer);allocated.push(fileNamePointer);
           
            new Uint8Array(wasm.memory.buffer,filePointer,fileBytes.length).set(fileBytes);
            new Uint8Array(wasm.memory.buffer,fileNamePointer,fileNameBytes.length).set(fileNameBytes);
            new DataView(wasm.memory.buffer).setUint32(fileNamePointers + i * 4, fileNamePointer, true);
        
            new DataView(wasm.memory.buffer).setUint32(filePointers + i * 4,filePointer,true);
            new DataView(wasm.memory.buffer).setUint32(fileSizes + i * 4,fileBytes.length,true);
        }
        wasm.ProcessFiles(filePointers,fileNamePointers,fileSizes,fileCount);

    }
    finally
    {
        allocated.forEach(ptr => wasm.free(ptr));
        wasm.free(filePointers);
        wasm.free(fileNamePointers);
        wasm.free(fileSizes);
    }
}

export default async (request) =>
{
    try
    {
        const { instance } = await GetWasm(wasmPath);
        const filePaths = await GetFileNamesInDirectory(fileNameDirectoryPath);
        await ProcessFiles(instance, filePaths);
        console.log('File Count:', filePaths.length);

        return Response.json({fileNames: filePaths});
    }
    catch(error)
    {
        console.error("Calculation error:", error);
        return Response.json({ error: error.message },{ status: 500 });
    }
};
