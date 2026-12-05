#include <SDL3/SDL.h>

#include "extra.c"
#include "ball.c"
#include "bubbles.c"


void pet_fallAn(){
    int wx,wy;
    SDL_Event e;
    SDL_GetWindowPosition(global_window,&wx,&wy);
    SDL_SetWindowPosition(global_window,wx,0);
    extra_blit1(asset_sixStars,asset_sixStars_rect,0,0);
    SDL_RenderPresent(global_renderer);
    int _d = 90;
    for(int i = 0;i < wy;++i){
        if (extra_getEvent(SDL_EVENT_QUIT,&e))
            extra_quit(true);
        SDL_Delay(1000 / _d++);
        SDL_SetWindowPosition(global_window,wx,i);
    }
    SDL_Delay(800);
}

void pet_startAn(){
    SDL_Event e;
    for(int i = 0;i < 15;++i){
        if (extra_getEvent(SDL_EVENT_QUIT,&e)) 
            extra_quit(true);
        extra_draw(8,
            extra_blit(
                assets_start_,
                i,
                0,0
            );
        );
    }
    for(int i = 0;i < extra_assetsLen(assets_sayhi);++i){
        if (extra_getEvent(SDL_EVENT_QUIT,&e)) 
            extra_quit(true);
        extra_draw(30,
            extra_blit(
                assets_sayhi,
                i,
                0,0
            );
        );
    }
    for(int i = 15;i < extra_assetsLen(assets_start_);++i){
        if (extra_getEvent(SDL_EVENT_QUIT,&e)) 
            extra_quit(true);
        extra_draw(8,
            extra_blit(
                assets_start_,
                i,
                0,0
            );
        );
    }
}

bool pet_input(){
    SDL_Event e;
    static float mx,my;
    while (SDL_PollEvent(&e)){
        switch (e.type){
            case SDL_EVENT_QUIT:return false;
            case SDL_EVENT_KEY_DOWN:
                switch (e.key.key){
                    case SDLK_ESCAPE:return false;
                    case SDLK_B:
                        ball_Ball();
                        extra_draw(15,
                            extra_blit(
                                assets_blink,
                                0,
                                0,0
                            );
                        );
                        break;
                    case SDLK_U:
                        bubble_Bubble();
                        extra_draw(15,
                            extra_blit(
                                assets_blink,
                                0,
                                0,0
                            );
                        );
                        break;
                }
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if (e.button.button == SDL_BUTTON_LEFT){
                    mx = e.button.x;
                    my = e.button.y;
#                   ifndef _WIN32
                    SDL_Rect rect = {mx,my,1,1};
                    SDL_Surface* sp = SDL_RenderReadPixels(
                        global_renderer,
                        &rect
                    );
                    if(!sp) break;
                    Uint8 alpha = 0;
                    SDL_ReadSurfacePixel(
                        sp,
                        0,0,
                        NULL,NULL,NULL,&alpha
                    );
                    SDL_DestroySurface(sp);
                    if (alpha < 100) break;
#                   endif
                    global_inWall = false;
                    global_canDrag = true;
                    extra_draw(15,
                        extra_blit(
                            assets_blink,
                            0,
                            0,0
                        );
                    );
                }
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP:
                if (e.button.button == SDL_BUTTON_LEFT){
                    global_canDrag = false;
                    int wx,wy;
                    SDL_GetWindowPosition(
                        global_window,
                        &wx,&wy
                    );
                    if(SSIZE.w - wx < PET_InWallLimit){
                        SDL_SetWindowPosition(
                            global_window,
                            SSIZE.w - PET_InWallLimit,
                            wy
                        );
                        for(
                            int i = 0;
                            i < extra_assetsLen(assets_inWall);
                            ++i
                        ){
                            extra_draw(20,
                                extra_blit(
                                    assets_inWall,
                                    i,
                                    0,0
                                );
                            );
                        }
                        return global_inWall = true;
                    }
                }
                break;
            case SDL_EVENT_MOUSE_MOTION:
                if (global_canDrag && (e.motion.state & SDL_BUTTON_LMASK)){
                    int wx,wy;
                    SDL_GetWindowPosition(
                        global_window,
                        &wx,&wy
                    );
                    SDL_SetWindowPosition(
                        global_window,
                        wx-mx+e.motion.x,
                        wy-my+e.motion.y
                    );
                }
        }
    }
    return true;
}

void pet_mainloop(){
    static int doBlink = 0;
    static int count = 0;
    while (true){
        if(!pet_input()) return;
        if (global_inWall){
            SDL_Delay(130);
            continue;
        }
        if (extra_forloopWithDelay(
                doBlink,
                count,
                extra_assetsLen(assets_blink),
                150
            ) == 0) {
                SDL_Delay(1000 / 15);
                continue;
            }
        extra_draw(15,
            extra_blit(
                assets_blink,
                doBlink,
                0,0
            );
        );
    }
}

void pet_Pet(){
#   ifndef CMD_DBG
    pet_startAn();
#   else
    extra_draw(15,
        extra_blit(
            assets_blink,
            0,
            0,0
        );
    );
#   endif
    pet_mainloop();
}