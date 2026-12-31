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
#include <ctype.h>
#include <sys/time.h>
#include <unistd.h>
#include <inttypes.h>
#define MAX_FILENAME_LENGTH 256
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"
#define KibichoLookupBF16Matrix_Index2D(x, y, cols) ((x) * (cols) + (y))
//clear && gcc KibichoLookup.c  -lm -o m.o && ./m.o
/*
emcc hello.c \
    -O3 \
    -s STANDALONE_WASM=1 \
    -s EXPORTED_FUNCTIONS='["_kibicho_create_prime_factorization_array","_kibicho_free_prime_factorization_array","_malloc","_free"]' \
    -Wl,--no-entry \
    -o lookup.wasm

*/
static inline float KibichoTensor_BF16_To_FP32(uint16_t h)
{
	union{float f;uint32_t i;} u;
	u.i = (uint32_t)h << 16;
	return u.f;
}

static inline uint16_t KibichoTensor_FP32_To_BF16(float s)
{
	uint16_t h;
	union{float f;uint32_t i;} u;
	u.f = s;
	if((u.i & 0x7fffffff) > 0x7f800000)
	{ /* nan */
		h = (u.i >> 16) | 64; /* force to quiet */
		return h;
	}
	return (u.i + (0x7fff + ((u.i >> 16) & 1))) >> 16;
}
void ProcessFiles(uint8_t **files,char **fileNames,uint32_t *sizes,int fileCount)
{
	for(int i = 0; i < fileCount; i++)
	{
		printf("File: %s | Size: %u bytes\n",fileNames[i],sizes[i]);
		size_t begin,end,heegnerIndex;int logPower;double baseA;
		int result = sscanf(fileNames[i], "%ld_%ld_%d_%ld_%lf",&begin, &end,&logPower,&heegnerIndex,&baseA);
		assert(result == 5);
		printf("Begin: %ld, End:%ld, HeegnerIn:%ld, Base: (%.7f ^ %d)\n",begin, end, heegnerIndex, baseA, logPower);
		uint8_t *data = files[i];
		uint32_t j = 0;
		int count = 0;
		while(j < sizes[i])
		{
			if(j+1 == sizes[i]){break;}
			//Read factor count
			while(j < sizes[i] && isspace(data[j])){j++;}
			assert(j < sizes[i] && data[j++] == '|');
			assert(j < sizes[i] && isdigit(data[j]));
			size_t factorCount = 0;
			while(j < sizes[i] && isdigit(data[j])){factorCount = factorCount * 10 + (data[j++] - '0');}
			assert(j < sizes[i] && data[j++] == '|');
			printf("(%d): FactorCount : %ld",count,factorCount);
			for(size_t k = 0; k < factorCount; k++)
			{
				assert(j < sizes[i] && data[j++] == '(');
				//Parse prime
				assert(j < sizes[i] && isdigit(data[j]));
				int prime = 0;
				while(j < sizes[i] && isdigit(data[j]))prime = prime * 10 + (data[j++] - '0');
				//Skip whitespace
				while(j < sizes[i] && isspace(data[j]))j++;
				assert(j < sizes[i] && data[j++] == '^');
				//Skip whitespace
				while(j < sizes[i] && isspace(data[j]))j++;
				//Parse signed exponent
				int negative = 0;
				if(j < sizes[i] && data[j] == '-'){negative = 1;j++;}
				assert(j < sizes[i] && isdigit(data[j]));
				int exponent = 0;
				while(j < sizes[i] && isdigit(data[j]))exponent = exponent * 10 + (data[j++] - '0');
				if(negative)exponent = -exponent;
				assert(j < sizes[i] && data[j++] == ')');
				assert(j < sizes[i] && data[j++] == ',');
				while(j < sizes[i] && isspace(data[j]))j++;
				printf("(%d ^ %d), ", prime, exponent);
			}
			double approximation = 0;
			assert(j + sizeof(double) <= sizes[i]);
			memcpy(&approximation, data + j, sizeof(double));
			j += sizeof(double);
			uint16_t bf16Value = KibichoTensor_FP32_To_BF16(approximation);
			printf("|%u| (%u / %u)\n",bf16Value, j, sizes[i]);
			count += 1;
		}
	}
}

int CompiledCorrect()
{
    return 1;
}
