#include "headers/resources.h"

#include "raylib.h"


/* ---------------------------------------------------------- */
/* ------------- MEMORY ALLOCATION FOR TEXTURES ------------- */

Texture2D BACKGROUND_MENU = {};
Texture2D TEXTURE_TILE_PATH_DEFAULT = {};
Texture2D TEXTURE_TILE_PATH_ANGLE = {};
Texture2D TEXTURE_TILE_EMPTY = {};



/* ---------------------------------------------------------- */
/* --------------------- LOAD RESOURCES --------------------- */

void load_resources()
{
    BACKGROUND_MENU = LoadTexture("assets/bg-1.jpg");
    TEXTURE_TILE_PATH_DEFAULT = LoadTexture("assets/tile-path-default.jpg");
    TEXTURE_TILE_PATH_ANGLE = LoadTexture("assets/tile-path-angle.jpg");
    TEXTURE_TILE_EMPTY = LoadTexture("assets/tile-empty.jpg");
}



/* ---------------------------------------------------------- */
/* -------------------- UNLOAD RESOURCES -------------------- */

void unload_resources()
{
    UnloadTexture(BACKGROUND_MENU);
    UnloadTexture(TEXTURE_TILE_PATH_DEFAULT);
    UnloadTexture(TEXTURE_TILE_PATH_ANGLE);
    UnloadTexture(TEXTURE_TILE_EMPTY);
}
