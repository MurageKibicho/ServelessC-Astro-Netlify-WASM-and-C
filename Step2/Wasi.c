#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <math.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <inttypes.h>
#define MAX_FILENAME_LENGTH 256
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"
//clear && gcc Wasi.c  -lm -o m.o && ./m.o
/*
emcc Wasi.c \
    -O3 \
    -s STANDALONE_WASM=1 \
    -s EXPORTED_FUNCTIONS='["_CompiledCorrect","_process_strings","_malloc","_free"]' \
    -Wl,--no-entry \
    -o lookup.wasm


*/

void process_strings(char **strings, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s\n", strings[i]);
    }
}
int CompiledCorrect()
{
    return 1;
}
