const path = require('node:path');
const { GetWasm } = require('./middleware/getWasm.cjs');

const wasmPath = path.join(process.cwd(), 'wasm', 'lookup.wasm');

exports.handler = async (event) => {
    try {
        const { instance } = await GetWasm(wasmPath);
        const wasm = instance.exports;

        const primes = wasm.TestPrimeFactorization();

        if (!primes) throw new Error('Prime factorization allocation failed');

        try {
            wasm.PrintPrimeFactorization(primes, 3);
        } finally {
            wasm.kibicho_free_prime_factorization_array(primes, 3);
        }

        return {
            statusCode: 200,
            body: JSON.stringify({
                success: true,
                message: 'Prime factorization test completed successfully.'
            })
        };
    } catch (error) {
        console.error('Prime factorization error:', error);

        return {
            statusCode: 500,
            body: JSON.stringify({
                success: false,
                error: error.message
            })
        };
    }
};
