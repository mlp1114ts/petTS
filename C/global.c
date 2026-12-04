#pragma once
#include <SDL3/SDL.h>
#include <stdbool.h>


SDL_Window* global_window;
SDL_Renderer* global_renderer;
bool global_inWall = false;
bool global_canDrag = false;

#define WX assets_adtRslW(360)
#define WY assets_adtRslH(360)
#define GW assets_adtRslW(1500)
#define GH assets_adtRslH(550)

SDL_Rect SSIZE;

#define PET_InWallLimit assets_adtRslW(213)
#define TS_OFFSETX assets_adtRslW(261-131)
#define TS_OFFSETY assets_adtRslH(591-174)