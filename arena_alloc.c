
// this is a lib that some of my projects will use to make doing basic things simpler 

#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdint.h>

typedef struct arena {
    uint8_t *memory;
    size_t capacity;
    size_t offset;
} arena;

typedef size_t arena_marker;

/* Creation / destruction */
arena arena_create(size_t capacity);
void arena_destroy(arena *a);

/* Allocation */
void *arena_alloc(arena *a, size_t size);
void *arena_alloc_aligned(arena *a, size_t size, size_t alignment);
void *arena_alloc_zero(arena *a, size_t size);

/* State management */
void arena_reset(arena *a);
arena_marker arena_get_marker(arena *a);
void arena_restore(arena *a, arena_marker marker);

/* Helpers */
size_t arena_remaining(const arena *a);

#endif /* ARENA_H */


#define ARENA_IMPLEMENTATION // TODO comment out this when finished 

#ifdef ARENA_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>

static size_t arena_align_forward(size_t ptr, size_t align)
{
    size_t mod = ptr & (align - 1);

    if (mod != 0)
        ptr += align - mod;

    return ptr;
}

arena arena_create(size_t capacity)
{
    arena a;

    a.memory = (uint8_t *)malloc(capacity);
    a.capacity = capacity;
    a.offset = 0;

    return a;
}

void arena_destroy(arena *a)
{
    if (!a)
        return;

    free(a->memory);

    a->memory = NULL;
    a->capacity = 0;
    a->offset = 0;
}

void *arena_alloc_aligned(arena *a, size_t size, size_t alignment)
{
    if (!a || !a->memory)
        return NULL;

    size_t current = (size_t)(a->memory + a->offset);
    size_t aligned = arena_align_forward(current, alignment);

    size_t adjustment = aligned - current;

    if (a->offset + adjustment + size > a->capacity)
        return NULL;

    void *result = a->memory + a->offset + adjustment;

    a->offset += adjustment + size;

    return result;
}

void *arena_alloc(arena *a, size_t size)
{
    return arena_alloc_aligned(a, size, sizeof(void *));
}

void *arena_alloc_zero(arena *a, size_t size)
{
    void *ptr = arena_alloc(a, size);

    if (ptr)
        memset(ptr, 0, size);

    return ptr;
}

void arena_reset(arena *a)
{
    if (a)
        a->offset = 0;
}

arena_marker arena_get_marker(arena *a)
{
    return a ? a->offset : 0;
}

void arena_restore(arena *a, arena_marker marker)
{
    if (!a)
        return;

    if (marker <= a->capacity)
        a->offset = marker;
}

size_t arena_remaining(const arena *a)
{
    if (!a)
        return 0;

    return a->capacity - a->offset;
}

#endif /* ARENA_IMPLEMENTATION */
