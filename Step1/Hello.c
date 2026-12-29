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
//clear && gcc Hello.c  -lm -o m.o && ./m.o
/*
emcc Hello.c \
  -O3 \
  -s STANDALONE_WASM=1 \
  -s EXPORTED_FUNCTIONS='["_CompiledCorrect"]' \
  -Wl,--no-entry \
  -o lookup.wasm

*/


void CompiledCorrect()
{
	printf("Compile correct");
}

