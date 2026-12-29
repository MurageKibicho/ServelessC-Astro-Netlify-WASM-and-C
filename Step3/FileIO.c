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
//clear && gcc FileIO.c  -lm -o m.o && ./m.o
/*
emcc FileIO.c \
    -O3 \
    -s STANDALONE_WASM=1 \
    -s EXPORTED_FUNCTIONS='["_CompiledCorrect","_ProcessFiles","_malloc","_free"]' \
    -Wl,--no-entry \
    -o lookup.wasm


*/

void ProcessFiles(uint8_t **files,char **fileNames,uint32_t *sizes,int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("File: %s | Size: %u bytes\n",fileNames[i],sizes[i]);
        uint8_t *data = files[i];
        for (uint32_t j = 0; j < sizes[i]; j++)
        {
            uint8_t byte = data[j];
            // Process individual bytes here
        }
    }
}
int CompiledCorrect()
{
    return 1;
}
