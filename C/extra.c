#pragma once

#include <math.h>
#include <stdlib.h>

#include <SDL3/SDL.h>

#include "assets.h"
#include "global.c"

# ifndef min
#   define min(a,b) (((a) < (b)) ? (a) : (b))
# endif

bool extra_getEvent(Uint32 type,SDL_Event *event){
    SDL_Event e;
    while (SDL_PollEvent(&e))
        if (e.type == type) {
            *event = e;
            return true;
        }
    return false;
}

void extra_quit(bool freeTex){
    if (freeTex) assets_FreeAllAssets();
    SDL_DestroyRenderer(global_renderer);
    SDL_DestroyWindow(global_window);
    SDL_Quit();
    exit(EXIT_SUCCESS);
}

#define extra_blit1(texture,rect,px,py) do {\
    rect.x = px;\
    rect.y = py;\
    SDL_RenderTexture(\
        global_renderer,\
        texture,\
        NULL,\
        &rect\
    );\
} while(0)

// 'i' is used only once, so it can take any argument
#define extra_blit(texture,i,px,py) do {\
    texture##_rect.x = px;\
    texture##_rect.y = py;\
    SDL_FRect d = {\
        (i)*texture##_origwh.x,\
        0,\
        texture##_origwh.x,\
        texture##_origwh.y\
    };\
    SDL_RenderTexture(\
        global_renderer,\
        texture,\
        &d,\
        &texture##_rect\
    );\
} while(0)

#define extra_blit_resize(texture,i,px,py,sw,sh) do {\
    SDL_FRect d = {\
        i*texture##_origwh.x,\
        0,\
        texture##_origwh.x,\
        texture##_origwh.y\
    };\
    SDL_FRect n = {px,py,sw,sh};\
    SDL_RenderTexture(\
        global_renderer,\
        texture,\
        &d,\
        &n\
    );\
} while(0)

#define extra_draw(fps,content) do {\
    SDL_RenderClear(global_renderer);\
    content;\
    SDL_RenderPresent(global_renderer);\
    SDL_Delay(1000 / (fps));\
} while(0)

#define extra_assetsLen(assets) (assets##_len)

#define extra_forloopWithDelay(i,count,end,n) ( \
    count < (n) ? \
    (++count,0) : \
    (++i < (end) ? \
    i : \
    (count = (i = 0))) \
)

#define extra_forloop(i,end) ( \
    i < (end) ? \
    i++ : \
    (i = 0)\
)

typedef struct{
    size_t len,
           mem;
    SDL_FPoint ele[];
} Extra_List;

# define _extra_outLenToMem(len) \
    ((len)*sizeof(SDL_FPoint) + sizeof(Extra_List))

Extra_List* _extra_appendOut(
    Extra_List* out,
    SDL_FPoint* ele
){
    if(out->len < out->mem){
        out->ele[out->len++] = *ele;
        return out;
    }
    Extra_List* t = SDL_realloc(
        out,
        _extra_outLenToMem(out->mem += 30)
    );
    if(!t){
        SDL_free(out);
        return NULL;
    }
    t->ele[t->len++] = *ele;
    return t;
}

Extra_List* _extra_subdiv(
    int subIdx,
    float t0,SDL_FPoint* p0,
    float t1,SDL_FPoint* p1,
    SDL_FPoint* start,
    SDL_FPoint* end,
    SDL_FPoint* ct,
    Extra_List* out
){
    if(!out)return NULL;
    float t = 0.5 * (t0 + t1);
    //  B(t) = (1-t)**2 * P0 + 2 * t * (1-t) * Pc + t**2 * P1
    float s = 1 - t;
    float a = s * s,b = 2 * s * t,c = t * t;
    SDL_FPoint p = {
        a * start->x + b * ct->x + c * end->x,
        a * start->y + b * ct->y + c * end->y
    };
    float dx = p1->x - p0->x,dy = p1->y - p0->y;
    float chord = sqrt(dx * dx + dy * dy);
    if (
        chord <= 
        assets_adtRslW(5 * powf(10,-subIdx)) + 
        assets_adtRslH(5 * powf(10,-subIdx)) / 2
    ) return _extra_appendOut(out,p1);
    float ex = p.x - p0->x,ey = p.y - p0->y;
    if(fabs(dx * ey - dy * ex) / chord <=
        assets_adtRslW(3 * powf(10,-subIdx)) + 
        assets_adtRslH(3 * powf(10,-subIdx)) / 2
    ) return _extra_appendOut(out,p1);
    out = _extra_subdiv(subIdx,t0,p0,t,&p,start,end,ct,out);
    return _extra_subdiv(subIdx,t,&p,t1,p1,start,end,ct,out);
}

Extra_List* extra_ballPath(
    int subIdx,
    SDL_FPoint* start,
    SDL_FPoint* end,
    SDL_FPoint* mid
){
    float u = 0.5,
        denom = 2 * u * (1 - u);
#   define EXTRA_OUT_INIT 200
    Extra_List* out = SDL_malloc(_extra_outLenToMem(EXTRA_OUT_INIT));
    if (!out) return NULL;
    out->mem = EXTRA_OUT_INIT;
    out->ele[0] = *start;
    out->len = 1;
    SDL_FPoint t = {
        (mid->x - (1-u)*(1-u)*start->x - u*u*end->x) / denom,
        (mid->y - (1-u)*(1-u)*start->y - u*u*end->y) / denom
    };
    return _extra_subdiv(
        subIdx,
        0,start,
        1,end,
        start,
        end,
        &t,
        out
    );
}

bool extra_isPointInCircle(SDL_FPoint* p,SDL_FPoint* o,float r){
    return 
        (p->x-o->x)*(p->x-o->x)+
        (p->y-o->y)*(p->y-o->y)
        <= r*r;
}

bool extra_isPointInRect(SDL_Point* p,SDL_Rect* r){
    int rlx = r->x + r->w,rdy = r->y + r->h;
    return
        r->x <= p->x &&
        p->x <= rlx &&
        r->y <= p->y &&
        p->y <= rdy;
}

int extra_randint(int a,int b){
    return SDL_rand(b + 1 - a) + a;
}

#ifdef _WIN32
#include <windows.h>
/*
    I don't know what the principle is either.
    But this function can cut the program's
    resource usage in half.
*/
void extra_setRealTransp(HANDLE hwnd){
    SetWindowLongPtr(
        hwnd,
        GWL_EXSTYLE,
        GetWindowLongPtr(
            hwnd,
            GWL_EXSTYLE
        ) | WS_EX_LAYERED
    );
    SetLayeredWindowAttributes(
        hwnd,
        0x000001,
        0,
        LWA_COLORKEY
    );
}
#endif

# define extra_d2r(d) ((d) * (3.1415926535897932 / 180))