const fs = require('node:fs/promises');

const cachedWasm = new Map();
const wasmPromises = new Map();
const { WASI } = require('node:wasi');
async function GetWasm(wasmPath)
{
    //Reuse existing WASM instance TODO: In Prod turn on
    //if(cachedWasm.has(wasmPath)){return cachedWasm.get(wasmPath);}
    //Prevent multiple simultaneous initializations
    if(!wasmPromises.has(wasmPath))
    {
        const promise = (async () =>
        {
            try
            {
                const buffer = await fs.readFile(wasmPath);
                const wasi = new WASI({
                    version: 'preview1',
                    args: [],
                    env: {},
                    preopens: {}
                });
                const result = await WebAssembly.instantiate(buffer,{wasi_snapshot_preview1: wasi.wasiImport});
                const instance = result.instance;
                wasi.initialize(instance);
                cachedWasm.set(wasmPath, {instance, wasi});
                return {instance, wasi};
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
