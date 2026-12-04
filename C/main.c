#include <SDL3/SDL.h>

#include "extra.c"
#include "pet.c"


int main(){
    SDL_Init(SDL_INIT_VIDEO);
    ASSERT(
        SDL_GetDisplayBounds(
            SDL_GetPrimaryDisplay(),
            &SSIZE
        ),
        0,
    );
    global_window = SDL_CreateWindow(
        "",
        WX,WY,
        SDL_WINDOW_TRANSPARENT |
#       ifndef CMD_DBG
            SDL_WINDOW_BORDERLESS |
#       endif
        SDL_WINDOW_ALWAYS_ON_TOP |
        SDL_WINDOW_UTILITY
    );
    global_renderer = SDL_CreateRenderer(
        global_window,
        NULL
    );
    ASSERT(
        global_window && global_renderer,
        0,
        extra_quit(false);
    );
#   ifdef _WIN32
    extra_setRealTransp(
        SDL_GetPointerProperty(
            SDL_GetWindowProperties(
                global_window
            ),
            SDL_PROP_WINDOW_WIN32_HWND_POINTER,
            0
        )
    );
#   endif
#   ifndef CMD_DBG
    ASSERT(asset_Load_sixStars(global_renderer),0,);
    pet_fallAn();
    asset_Free_sixStars();
#   endif
    ASSERT(assets_LoadAllAssets(global_renderer),0,);
    SDL_SetRenderDrawBlendMode(
        global_renderer,
        SDL_BLENDMODE_BLEND
    );
    SDL_SetRenderDrawColor(
        global_renderer,
        1,0,0,0
    );
    pet_Pet();
    extra_quit(true);
    return 0;
}
