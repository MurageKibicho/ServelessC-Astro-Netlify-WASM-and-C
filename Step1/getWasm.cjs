const fs = require('node:fs/promises');

const cachedWasm = new Map();
const wasmPromises = new Map();

async function GetWasm(wasmPath)
{
    // Reuse existing WASM instance
    if(cachedWasm.has(wasmPath))
    {
        return cachedWasm.get(wasmPath);
    }

    // Prevent multiple simultaneous initializations
    if(!wasmPromises.has(wasmPath))
    {
        const promise = (async () =>
        {
            try
            {
                const buffer = await fs.readFile(wasmPath);

                const result = await WebAssembly.instantiate(buffer,{});

                cachedWasm.set(wasmPath, result.instance);

                return result.instance;
            }
            catch(error)
            {
                throw new Error(`Failed to load WASM module '${wasmPath}': ${error.message}`,{ cause: error });
            }
        })();

        wasmPromises.set(wasmPath, promise);
        promise.catch(() =>{ wasmPromises.delete(wasmPath);});
    }
    return wasmPromises.get(wasmPath);
}

module.exports = { GetWasm };
