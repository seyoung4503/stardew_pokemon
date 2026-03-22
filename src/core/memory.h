#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"

/* Arena allocator: bump pointer, free all at once */
typedef struct {
    u8    *base;
    size_t size;
    size_t used;
} Arena;

Arena  arena_create(size_t size);
void  *arena_alloc(Arena *arena, size_t bytes);
void   arena_reset(Arena *arena);
void   arena_destroy(Arena *arena);

/* Frame allocator: reset every frame */
typedef struct {
    u8    *base;
    size_t size;
    size_t used;
} FrameArena;

FrameArena frame_arena_create(size_t size);
void      *frame_alloc(FrameArena *fa, size_t bytes);
void       frame_reset(FrameArena *fa);
void       frame_arena_destroy(FrameArena *fa);

#endif
