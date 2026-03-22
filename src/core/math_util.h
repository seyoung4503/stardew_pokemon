#ifndef MATH_UTIL_H
#define MATH_UTIL_H

#include "types.h"

static inline i32 clamp_i(i32 val, i32 lo, i32 hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

static inline f32 clamp_f(f32 val, f32 lo, f32 hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

static inline i32 min_i(i32 a, i32 b) { return a < b ? a : b; }
static inline i32 max_i(i32 a, i32 b) { return a > b ? a : b; }
static inline f32 min_f(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 max_f(f32 a, f32 b) { return a > b ? a : b; }

static inline f32 lerp_f(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

static inline i32 abs_i(i32 val) { return val < 0 ? -val : val; }

#endif
