#ifndef SAVE_H
#define SAVE_H

#include "../core/types.h"

#define SAVE_MAGIC   0x46415250  /* "FARP" */
#define SAVE_VERSION 1

bool save_game(const char *path);
bool load_game(const char *path);

#endif
