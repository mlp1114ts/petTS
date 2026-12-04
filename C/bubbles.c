#include <SDL3/SDL.h>
#include "extra.c"


void bubble_prepareBubble(){
    int wx,wy;
    SDL_GetWindowPosition(global_window,&wx,&wy);
    SDL_SetWindowSize(
        global_window,
        assets_teleport_rect.w,
        assets_teleport_rect.h
    );
    SDL_RenderClear(global_renderer);
    SDL_RenderPresent(global_renderer);
    SDL_SetWindowPosition(
        global_window,
        wx-TS_OFFSETX,
        wy-TS_OFFSETY
    );
    for(int i = 0;i < extra_assetsLen(assets_teleport);++i){
        extra_draw(25,
            extra_blit(
                assets_teleport,
                i,
                0,0
            );
        );
        SDL_PumpEvents();
        SDL_FlushEvents(0,0x7fffffff);
    }
    SDL_Point p;
    SDL_Rect r = {
        wx-assets_adtRslW(100),
        wy-assets_adtRslH(100),
        assets_adtRslW(200),
        assets_adtRslH(200)
    };
    do{
        p.x = extra_randint(
            assets_adtRslW(50),
            SSIZE.w-GW-assets_adtRslW(50)
        );
        p.y = extra_randint(
            assets_adtRslH(50),
            SSIZE.h-GH-assets_adtRslH(50)
        );
    }while(extra_isPointInRect(&p, &r));
    SDL_SetWindowPosition(global_window,p.x,p.y);
    SDL_SetWindowSize(global_window,GW,GH);
    for(int i = 0;i < extra_assetsLen(assets_startBall);++i){
        extra_draw(15,
            extra_blit(
                assets_startBall,
                i,
                0,0
            );
        );
        SDL_PumpEvents();
        SDL_FlushEvents(0,0x7fffffff);
    }
}


void bubble_Bubble(){
    
}