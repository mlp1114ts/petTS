#include <SDL3/SDL.h>
#include "extra.c"

bool ball_input(float ballx,float bally){
    SDL_Event e;
    if (
        extra_getEvent(
            SDL_EVENT_MOUSE_BUTTON_DOWN,
            &e
        ) &&
        e.button.button == SDL_BUTTON_LEFT
    ){
        SDL_FPoint o = {ballx,bally};
        SDL_FPoint p = {e.button.x,e.button.y};
        return extra_isPointInCircle(
            &p,
            &o,
            (assets_ball_rect.h + assets_ball_rect.w) / 4
        );
    }
    return false;
}

#define BALL_FPS 90

bool ball_playBall(){
    Extra_List* path;
    SDL_FPoint ballStart = {
        assets_adtRslW(410),
        assets_adtRslH(372)
    };
    while(true){
        while(true){
            // Even if there are a million paths,
            // in fact,none of them have fewer than 24 points.
            // This is just fallback code.
            SDL_FPoint ballEnd = {
                extra_randint(
                    ballStart.x+assets_adtRslW(400),
                    ballStart.x+assets_adtRslW(1000)
                ),
                GH - assets_adtRslH(70)
            };
            SDL_FPoint ballMid = {
                extra_randint(
                    ballStart.x+assets_adtRslW(200),
                    ballEnd.x-assets_adtRslW(200)
                ),
                extra_randint(
                    assets_adtRslH(35),
                    assets_adtRslH(200)
                )
            };
            path = 
            extra_ballPath(&ballStart,&ballEnd,&ballMid);
            ASSERT(path,false,);
            if (path->len > 24)break;
            SDL_free(path);
        }
        SDL_FPoint* pathp = path->ele;
        static int bi = 0;
        // TODO Consider reusing memory, only alloc at the start of this game and free at the end
        // This requires moving the memory alloc code here and greatly modifying the function 'extra_ballPath'
        for(int i = 6;i < extra_assetsLen(assets_catchBall);++i){
#           define _BALL_CATCHED_BALL do{\
                extra_draw(BALL_FPS,\
                    extra_blit(\
                        assets_catchBall,\
                        i,\
                        0,0\
                    );\
                    extra_blit(\
                        assets_ball,\
                        extra_forloop(\
                            bi,\
                            extra_assetsLen(assets_ball)\
                        ),\
                        pathp->x,pathp->y\
                    );\
                    ++pathp;\
                );\
            } while(0)
            _BALL_CATCHED_BALL;
            _BALL_CATCHED_BALL;
            _BALL_CATCHED_BALL;
            _BALL_CATCHED_BALL;
            SDL_PumpEvents();
            SDL_FlushEvents(0,0x7fffffff);
        }
        for(int i = pathp - path->ele;i < path->len;++i){
            pathp = path->ele + i;
            extra_draw(BALL_FPS,
                extra_blit(
                    assets_catchBall,
                    0,
                    0,0
                );
                extra_blit(
                    assets_ball,
                    extra_forloop(
                        bi,
                        extra_assetsLen(assets_ball)
                    ),
                    pathp->x,pathp->y
                );
            );
            if(
                ball_input(
                    pathp->x + assets_ball_rect.w / 2,
                    pathp->y + assets_ball_rect.h / 2
                )
            ) goto playerCatched;
        }
        SDL_free(path);
        return true;
        playerCatched:{
            SDL_FPoint _last = *pathp;
            SDL_free(path);
            float ft = (_last.x - ballStart.x) / 4;
            float _offset = 0;
            while(true){
                SDL_FPoint _mid = {
                    extra_randint(
                        ballStart.x + ft - _offset,
                        ballStart.x + ft * 3 + _offset
                    ),
                    extra_randint(
                        assets_adtRslH(35),
                        _last.y
                    )
                };
                path = extra_ballPath(
                    &_last,
                    &ballStart,&_mid
                );
                ASSERT(path,false,);
                if(path->len > 24)break;
                SDL_free(path);
                _offset += 3;
            }
            pathp = path->ele + path->len - 24;
            for(
                SDL_FPoint* i = path->ele;
                i < pathp;
                ++i
            ){
                extra_draw(BALL_FPS,
                    extra_blit(
                        assets_catchBall,
                        0,
                        0,0
                    );
                    extra_blit(
                        assets_ball,
                        extra_forloop(
                            bi,
                            extra_assetsLen(assets_ball)
                        ),
                        i->x,i->y
                    );
                );
                SDL_PumpEvents();
                SDL_FlushEvents(0,0x7fffffff);
            }
            for(int i = 0;i < 6;++i){
                _BALL_CATCHED_BALL;
                _BALL_CATCHED_BALL;
                _BALL_CATCHED_BALL;
                _BALL_CATCHED_BALL;
                SDL_PumpEvents();
                SDL_FlushEvents(0,0x7fffffff);
            }
            SDL_free(path);
        }
    }
    return false;
}

void ball_failBall(){
    for(int i = 0;i < extra_assetsLen(assets_lol);++i){
        extra_draw(15,
            extra_blit(
                assets_lol,
                i,
                0,0
            );
        );
    }
    int wx,wy;
    SDL_GetWindowPosition(global_window,&wx,&wy);
    for(int i = 3;i >= 0;--i){
        extra_draw(15,
            extra_blit(
                assets_startBall,
                i,
                0,0
            );
        );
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
            assets_adtRslW(100),
            SSIZE.w-WX-TS_OFFSETX
        );
        p.y = extra_randint(
            assets_adtRslH(100),
            SSIZE.h-WY-TS_OFFSETY
        );
    }while(extra_isPointInRect(&p, &r));
    SDL_SetWindowSize(
        global_window,
        assets_teleport_rect.w,
        assets_teleport_rect.h
    );
    SDL_SetWindowPosition(global_window,p.x,p.y);
    for(
        int i = extra_assetsLen(assets_teleport)-1;
        i > extra_assetsLen(assets_teleport)-5;
        --i
    ){
        extra_draw(15,
            extra_blit(
                assets_teleport,
                i,
                0,0
            );
        );
    }
    SDL_SetWindowSize(
        global_window,
        WX,
        WY
    );
    SDL_RenderClear(global_renderer);
    SDL_RenderPresent(global_renderer);
    SDL_SetWindowPosition(
        global_window,
        p.x+TS_OFFSETX,
        p.y+TS_OFFSETY
    );
}

void ball_prepareBall(){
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

void ball_Ball(){
#   ifdef _WIN32
    SDL_SetRenderDrawColor(
        global_renderer,
        0,0,0,0
    );
#   endif
    ball_prepareBall();
    if(ball_playBall())
        ball_failBall();
#   ifdef _WIN32
    SDL_SetRenderDrawColor(
        global_renderer,
        1,0,0,0
    );
#   endif
    SDL_PumpEvents();
    SDL_FlushEvents(0,0x7fffffff);
}