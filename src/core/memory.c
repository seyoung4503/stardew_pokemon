#include "memory.h"
#include <stdlib.h>
#include <string.h>

Arena arena_create(size_t size) {
    Arena a;
    a.base = (u8 *)malloc(size);
    a.size = size;
    a.used = 0;
    if (a.base) {
        memset(a.base, 0, size);
    }
    return a;
}

void *arena_alloc(Arena *arena, size_t bytes) {
    /* Align to 8 bytes */
    size_t aligned = (bytes + 7) & ~(size_t)7;
    if (arena->used + aligned > arena->size) {
        return NULL;
    }
    void *ptr = arena->base + arena->used;
    arena->used += aligned;
    return ptr;
}

void arena_reset(Arena *arena) {
    arena->used = 0;
}

void arena_destroy(Arena *arena) {
    free(arena->base);
    arena->base = NULL;
    arena->size = 0;
    arena->used = 0;
}

FrameArena frame_arena_create(size_t size) {
    FrameArena fa;
    fa.base = (u8 *)malloc(size);
    fa.size = size;
    fa.used = 0;
    return fa;
}

void *frame_alloc(FrameArena *fa, size_t bytes) {
    size_t aligned = (bytes + 7) & ~(size_t)7;
    if (fa->used + aligned > fa->size) {
        return NULL;
    }
    void *ptr = fa->base + fa->used;
    fa->used += aligned;
    return ptr;
}

void frame_reset(FrameArena *fa) {
    fa->used = 0;
}

void frame_arena_destroy(FrameArena *fa) {
    free(fa->base);
    fa->base = NULL;
    fa->size = 0;
    fa->used = 0;
}
