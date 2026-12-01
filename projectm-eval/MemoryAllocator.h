/**
 * @file MemoryAllocator.h
 * @brief Internal allocation hooks for projectM-eval.
 */
#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void* prjm_mem_malloc(size_t size);
void* prjm_mem_calloc(size_t count, size_t size);
void* prjm_mem_realloc(void* ptr, size_t size);
void prjm_mem_free(void* ptr);
char* prjm_mem_strdup(const char* text);

#ifdef __cplusplus
}
#endif

#define malloc  prjm_mem_malloc
#define calloc  prjm_mem_calloc
#define realloc prjm_mem_realloc
#define free    prjm_mem_free
#define strdup  prjm_mem_strdup
