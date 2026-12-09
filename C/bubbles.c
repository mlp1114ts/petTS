#include <SDL3/SDL.h>
#include <setjmp.h>
#include "extra.c"

# define BUBBLE_MAX_BUBBLE 7
# define BUBBLE_MIN_PATHLEN 60
# define BUBBLE_MAX_ERRORLEN 30


typedef struct {
    int round,total,overed,catched;
    int idxs[BUBBLE_MAX_BUBBLE];
    int curSize[BUBBLE_MAX_BUBBLE];
    int size[BUBBLE_MAX_BUBBLE];
    bool idxCanNext[BUBBLE_MAX_BUBBLE];
    char colors[BUBBLE_MAX_BUBBLE];
    Extra_List* bubbles[BUBBLE_MAX_BUBBLE];
} BubbleStatus;

int bubble_input(BubbleStatus* status){
    SDL_Event e;
    if (
        extra_getEvent(
            SDL_EVENT_MOUSE_BUTTON_DOWN,
            &e
        ) &&
        e.button.button == SDL_BUTTON_LEFT
    ){
        SDL_FPoint p = {e.button.x,e.button.y};
        for(int i = 0;i < status->total;++i){
            if (!status->bubbles[i]) continue;
            SDL_FPoint o = {
                status->bubbles[i]->
                ele[status->idxs[i]].x + 
                (float)status->curSize[i] / 2,
                status->bubbles[i]->
                ele[status->idxs[i]].y + 
                (float)status->curSize[i] / 2,
            };
            if(extra_isPointInCircle(
                &p,
                &o,
                (float)status->curSize[i] / 2
            )) return i;
        }
    }
    return -1;
}

#define bubble_isOut(total,overed) ((overed) >= ((total)-1) / 3 + 1)


void bubble_getMidEnd(
    int maxSize,
    float k,
    SDL_FPoint* st,
    SDL_FPoint* mid,
    SDL_FPoint* end
){
    // (x - stx) / (endx - stx) = (y - sty) / (endy - sty)
    // k = (endy - sty) / (endx - stx)
    //     substitute endy = 0 ->
    // (x - stx) * k = y - sty ->
    // res = {stx - sty / k,0}

    //     substitute endy = -maxSize ->
    // x = -(maxSize + sty) / k + stx ->
    // end = {stx - (maxSize + sty) / k,-maxSize}

    //     substitute endx = SSIZE.w ->
    // res = {SSIZE.w,(SSIZE.w - stx) * k + sty}

    float x = st->x - st->y / k;
    if(x <= SSIZE.w){
        end->x = st->x - (maxSize + st->y) / k;
        end->y = -maxSize;
    } else {
        end->x = SSIZE.w;
        end->y = (SSIZE.w - st->x) * k + st->y;
    }
    mid->x = (end->x + st->x) / 2 + extra_randint(
        assets_adtRslW(-5),
        assets_adtRslW(5)
    );
    mid->y = (end->y + st->y) / 2 + extra_randint(
        assets_adtRslH(-5),
        assets_adtRslH(5)
    );
}

jmp_buf _bubble_ljb;

void bubble_roundInit(int round,SDL_FPoint* st,BubbleStatus* status){
    status->round = ++round;
    status->total = extra_randint(1,min(round,BUBBLE_MAX_BUBBLE));
    status->overed = (status->catched = 0);
    memset(status->idxs,0,status->total * sizeof(int));
    int nullc = 0;
    for(int i = 0;i < status->total;++i){
        status->curSize[i] = 30;
        status->colors[i] = extra_randint(0,3);
        status->size[i] = extra_randint(
            assets_adtRslH(80),
            assets_adtRslH(185)
        );
        float k;
        SDL_FPoint mid,end;
        bubble_getMidEnd(
            status->size[i],
            k = -tanf(extra_d2r(extra_randint(15,75))),
            st,&mid,&end
        );
        // Although returning NULL is ok.
        status->bubbles[i] = extra_ballPath(4,st,&end,&mid);
        if (status->bubbles[i]){
            if(status->bubbles[i]->len < BUBBLE_MIN_PATHLEN)
                status->idxCanNext[i] = false;
            else status->idxCanNext[i] = true;
            if (status->bubbles[i]->len < BUBBLE_MAX_ERRORLEN){
                SDL_free(status->bubbles[i]);
                status->bubbles[i] = NULL;
            }
        } else ++nullc;
        if(!status->bubbles[i]) ++status->catched;
    }
    if (round > 3 && nullc == status->total)
        longjmp(_bubble_ljb,1);
}

/**
    \returns -1 -> break and fail
    \returns 0 -> continue
    \returns 1 -> next round
*/
int bubble_stepBubble(BubbleStatus* status){
    for(int i = 0;i < status->total;++i){
        if(status->bubbles[i] == NULL) continue;
        if (status->curSize[i] < status->size[i]) status->curSize[i] += 3;
        if (status->bubbles[i]->len < BUBBLE_MIN_PATHLEN){
            if (status->idxCanNext[i]) {
                ++status->idxs[i];
                status->idxCanNext[i] = false;
            }
            else status->idxCanNext[i] = true;
        } else ++status->idxs[i];
        if (status->idxs[i] == status->bubbles[i]->len){
            SDL_free(status->bubbles[i]);
            status->bubbles[i] = NULL;
            ++status->overed;
        }
    }
    if (bubble_isOut(status->total,status->overed)) return -1;
    if(status->overed + status->catched == status->total) return 1;
    return 0;
}

bool bubble_playBubble(SDL_Point p){
    SDL_FPoint bubbleStart = {
        p.x + assets_adtRslW(410),
        p.y + assets_adtRslH(280)
    };
    int round = 0;
    BubbleStatus status;
    ROUND:{
        bubble_roundInit(round,&bubbleStart,&status);
        for(int i = 0;i < 5;++i){
            extra_draw(15,
                extra_blit(
                    assets_blowBubble,
                    i,
                    p.x,p.y
                );
            );
        }
        int doLookup = 5,lookingup = 0;
        while(true){    
            extra_draw(30,
                for(int i = 0;i < status.total;++i){
                    if (!status.bubbles[i])continue;
                    extra_blit_resize(
                        assets_bubble,
                        status.colors[i],
                        status.bubbles[i]->ele[status.idxs[i]].x,
                        status.bubbles[i]->ele[status.idxs[i]].y,
                        status.curSize[i],
                        status.curSize[i]
                    );
                }
                if (doLookup < extra_assetsLen(assets_blowBubble)){
                    extra_blit(
                        assets_blowBubble,
                        doLookup++,
                        p.x,p.y
                    );
                }
                else {
                    extra_blit(
                        assets_blowBubble,
                        extra_forloop(
                            lookingup,
                            extra_assetsLen(assets_blowBubble) - 1 - 15
                        ) + 15,
                        p.x,p.y
                    );
                }
            );
            int catched = bubble_input(&status);
            if(catched != -1){
                SDL_free(status.bubbles[catched]);
                status.bubbles[catched] = NULL;
                ++status.catched;
            }
            switch (bubble_stepBubble(&status)){
                case -1:
                    for(int i = 0;i < status.total;++i)
                        SDL_free(status.bubbles[i]);
                    return true;
                case 0:continue;
                case 1:
                    ++round;
                    goto ROUND;
            }
        }
    }
}

SDL_Point bubble_prepareBubble(){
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
            assets_adtRslW(300),
            SSIZE.w-GW-assets_adtRslW(300)
        );
        p.y = extra_randint(
            GH / 2,
            SSIZE.h-GH-assets_adtRslH(50)
        );
    }while(extra_isPointInRect(&p, &r));
    SDL_SetWindowPosition(global_window,0,0);
    SDL_SetWindowSize(global_window,SSIZE.w,p.y + GH);
    for(int i = 0;i < extra_assetsLen(assets_startBubble);++i){
        extra_draw(15,
            extra_blit(
                assets_startBubble,
                i,
                p.x,p.y
            );
        );
        SDL_PumpEvents();
        SDL_FlushEvents(0,0x7fffffff);
    }
    return p;
}

void bubble_failBubble(SDL_Point _p){
    for(int i = 0;i < extra_assetsLen(assets_lol);++i){
        extra_draw(15,
            extra_blit(
                assets_lol,
                i,
                _p.x,_p.y
            );
        );
    }
    for(int i = 3;i >= 0;--i){
        extra_draw(15,
            extra_blit(
                assets_startBall,
                i,
                _p.x,_p.y
            );
        );
    }
    SDL_Point p;
    SDL_Rect r = {
        _p.x-assets_adtRslW(100),
        _p.y-assets_adtRslH(100),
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

void bubble_Bubble(){
#   ifdef _WIN32
    SDL_SetRenderDrawColor(
        global_renderer,
        0,0,0,0
    );
#   endif
    if(setjmp(_bubble_ljb) != 1){
        SDL_Point p = bubble_prepareBubble();
        if(bubble_playBubble(p))
            bubble_failBubble(p);
    }
#   ifdef _WIN32
    SDL_SetRenderDrawColor(
        global_renderer,
        1,0,0,0
    );
#   endif
    SDL_PumpEvents();
    SDL_FlushEvents(0,0x7fffffff);
}