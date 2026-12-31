#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
/*
emcc hello.c \
    -O3 \
    -s STANDALONE_WASM=1 \
    -s EXPORTED_FUNCTIONS='["_TestPrimeFactorization","_PrintPrimeFactorization","_kibicho_create_prime_factorization_array","_kibicho_free_prime_factorization_array","_malloc","_free"]' \
    -Wl,--no-entry \
    -o lookup.wasm

*/
struct kibicho_prime_factorization_struct {
    uint32_t *numPrimes, *denPrimes;
    uint32_t *numExponents, *denExponents;
    size_t numCount, denCount;
    double approximation;
};

typedef struct kibicho_prime_factorization_struct *KibichoPrimeFactorization;

KibichoPrimeFactorization *kibicho_create_prime_factorization_array(size_t size) {
    return size ? calloc(size, sizeof(KibichoPrimeFactorization)) : NULL;
}

void kibicho_free_prime_factorization_array(KibichoPrimeFactorization *primes, size_t size) {
    if (!primes) return;
    for (size_t i = 0; i < size; i++) {
        if (primes[i]) {
            free(primes[i]->numPrimes);
            free(primes[i]->denPrimes);
            free(primes[i]->numExponents);
            free(primes[i]->denExponents);
            free(primes[i]);
        }
    }
    free(primes);
}

__attribute__((used))
KibichoPrimeFactorization *TestPrimeFactorization(void) {
    KibichoPrimeFactorization *primes = kibicho_create_prime_factorization_array(3);
    if (!primes) return NULL;

    const uint32_t numPrimes[3][3] = {
        {2, 3, 5}, {2, 3, 7}, {2, 5, 11}
    };
    const uint32_t denPrimes[3][2] = {
        {2, 7}, {3, 5}, {2, 3}
    };
    const uint32_t numExp[3][3] = {
        {3, 2, 1}, {4, 1, 2}, {2, 3, 1}
    };
    const uint32_t denExp[3][2] = {
        {2, 1}, {1, 2}, {3, 1}
    };

    for (size_t i = 0; i < 3; i++) {
        primes[i] = calloc(1, sizeof(struct kibicho_prime_factorization_struct));
        if (!primes[i]) {
            kibicho_free_prime_factorization_array(primes, 3);
            return NULL;
        }

        KibichoPrimeFactorization p = primes[i];
        p->numCount = 3;
        p->denCount = 2;

        p->numPrimes = malloc(3 * sizeof(uint32_t));
        p->denPrimes = malloc(2 * sizeof(uint32_t));
        p->numExponents = malloc(3 * sizeof(uint32_t));
        p->denExponents = malloc(2 * sizeof(uint32_t));

        if (!p->numPrimes || !p->denPrimes ||
            !p->numExponents || !p->denExponents) {
            kibicho_free_prime_factorization_array(primes, 3);
            return NULL;
        }

        for (size_t j = 0; j < 3; j++) {
            p->numPrimes[j] = numPrimes[i][j];
            p->numExponents[j] = numExp[i][j];
        }

        for (size_t j = 0; j < 2; j++) {
            p->denPrimes[j] = denPrimes[i][j];
            p->denExponents[j] = denExp[i][j];
        }

        p->approximation = 0.0;
    }

    return primes;
}

__attribute__((used))
void PrintPrimeFactorization(KibichoPrimeFactorization *primes, size_t count) {
    if (!primes) return;

    for (size_t i = 0; i < count; i++) {
        KibichoPrimeFactorization p = primes[i];
        if (!p) continue;

        printf("\nFactorization %zu:\n", i);

        printf("Numerator: ");
        for (size_t j = 0; j < p->numCount; j++)
            printf("%s%u^%u", j ? " * " : "", p->numPrimes[j], p->numExponents[j]);

        printf("\nDenominator: ");
        for (size_t j = 0; j < p->denCount; j++)
            printf("%s%u^%u", j ? " * " : "", p->denPrimes[j], p->denExponents[j]);

        printf("\nApproximation: %f\n", p->approximation);
    }
}
