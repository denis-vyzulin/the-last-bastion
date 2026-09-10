#ifndef RESOURCES_H_
#define RESOURCES_H_

#include "raylib.h"

extern Texture2D BACKGROUND_MENU;
extern Texture2D TEXTURE_TILE_PATH_DEFAULT;
extern Texture2D TEXTURE_TILE_PATH_ANGLE;
extern Texture2D TEXTURE_TILE_EMPTY;

void load_resources();
void unload_resources();

#endif // RESOURCES_H_