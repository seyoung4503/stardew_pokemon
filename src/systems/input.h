#ifndef INPUT_H
#define INPUT_H

#include "../platform/platform.h"
#include <stdbool.h>

static inline bool input_key_down(const PlatformInput *input, int key) {
    return key < KEY_MAX && input->keys_down[key];
}

static inline bool input_key_pressed(const PlatformInput *input, int key) {
    return key < KEY_MAX && input->keys_down[key] && !input->keys_down_prev[key];
}

static inline bool input_key_released(const PlatformInput *input, int key) {
    return key < KEY_MAX && !input->keys_down[key] && input->keys_down_prev[key];
}

#endif
