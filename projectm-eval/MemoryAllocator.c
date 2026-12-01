#include "MemoryAllocator.h"

#undef malloc
#undef calloc
#undef realloc
#undef free
#undef strdup

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

typedef void* (*prjm_malloc_fn)(size_t);
typedef void* (*prjm_realloc_fn)(void*, size_t);
typedef void (*prjm_free_fn)(void*);

static _Atomic(prjm_malloc_fn) g_malloc;
static _Atomic(prjm_realloc_fn) g_realloc;
static _Atomic(prjm_free_fn) g_free;

void projectm_eval_set_memory_functions(prjm_malloc_fn malloc_fn,
                                        prjm_realloc_fn realloc_fn,
                                        prjm_free_fn free_fn)
{
    atomic_store_explicit(&g_malloc, malloc_fn, memory_order_release);
    atomic_store_explicit(&g_realloc, realloc_fn, memory_order_release);
    atomic_store_explicit(&g_free, free_fn, memory_order_release);
}

void* prjm_mem_malloc(size_t size)
{
    const prjm_malloc_fn fn = atomic_load_explicit(&g_malloc, memory_order_acquire);
    return fn ? fn(size ? size : 1) : malloc(size ? size : 1);
}

void* prjm_mem_calloc(size_t count, size_t size)
{
    if (size != 0 && count > (size_t)-1 / size)
        return NULL;
    const size_t bytes = count * size;
    const prjm_malloc_fn fn = atomic_load_explicit(&g_malloc, memory_order_acquire);
    void* ptr = fn ? fn(bytes ? bytes : 1) : malloc(bytes ? bytes : 1);
    if (ptr) memset(ptr, 0, bytes);
    return ptr;
}

void* prjm_mem_realloc(void* ptr, size_t size)
{
    const prjm_realloc_fn fn = atomic_load_explicit(&g_realloc, memory_order_acquire);
    return fn ? fn(ptr, size ? size : 1) : realloc(ptr, size ? size : 1);
}

void prjm_mem_free(void* ptr)
{
    if (!ptr) return;
    const prjm_free_fn fn = atomic_load_explicit(&g_free, memory_order_acquire);
    if (fn) fn(ptr);
    else free(ptr);
}

char* prjm_mem_strdup(const char* text)
{
    if (!text) return NULL;
    const size_t length = strlen(text) + 1;
    char* copy = (char*)prjm_mem_malloc(length);
    if (copy) memcpy(copy, text, length);
    return copy;
}
