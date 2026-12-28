// Parked: score 1210.
#include "common.h"

typedef struct  {
    u8 pad0[4];
    s32 name;
    u8 id;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u16 endResult;
    u16 skipResult;
    u8 pad12[2];
} Movie;
typedef struct PlayerVtbl PlayerVtbl;
typedef struct  {
    PlayerVtbl *vtbl;
} Player;
struct PlayerVtbl {
    u8 pad0[0x14];
    void (*destroy)(Player *);
    void (*open)(Player *, s32);
    void (*stop)(Player *);
    s32 (*getStatus)(Player *);
    void (*getTime)(Player *, s32 *, s32 *);
    void (*pause)(Player *, s32);
    void (*setVolume)(Player *, s32);
};
typedef struct  {
    s16 state;
    s32 start;
    s32 end;
    u16 line;
    u16 unkE;
    s16 x;
    s16 y;
    f32 fadeIn;
    f32 fadeOut;
    f32 alpha;
} Subtitle;
typedef struct  {
    f32 x;
    f32 y;
    s32 unk8;
    f32 scaleX;
    f32 scaleY;
    s32 unk14;
    void *texture;
    void *rect;
} Sprite;
typedef struct  {
    u8 pad0[0x14];
} Rect;
typedef struct  {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Color;
extern Player *D_0010C4E4;
extern Movie D_0010B280[];
extern s32 D_0010CB88;
extern u8 D_0010CB9A;
extern Subtitle D_0010BED8[];
extern u8 D_0010BC88[];
extern Rect D_0010BC90[];
extern Sprite D_0010D098;
extern Color D_0010D0C0;
extern void func_00109390(s32, s32, s32 *, s32 *, s32 *, s32 *);

inline static void drawLine(f32 x, f32 y, f32 line) {
    D_0010D098.unk14 = 0;
    D_0010D098.scaleX = 1.0f;
    D_0010D098.scaleY = 1.0f;
    D_0010D098.x = x;
    D_0010D098.y = y;
    D_0010D098.texture = D_0010BC88;
    D_0010D098.rect = &D_0010BC90[(u16) line];
}

void func_00109478(void) {
    s32 samples;
    s32 rate;
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 centis;
    s32 time;
    s32 i;
    s32 draw;
    if ((D_0010C4E4 != ((void *) 0)) && (D_0010B280[D_0010CB88].id == D_0010CB9A)) {
        D_0010C4E4->vtbl->getTime(D_0010C4E4, &samples, &rate);
        func_00109390(rate, samples, &hours, &minutes, &seconds, &centis);
        time = ((minutes * 6000) + (seconds * 100)) + centis;
        for (i = 0; i < 40; i++) {
            if (D_0010BED8[i].state == (-1)) {
                break;
            }
            draw = 0;
            switch (D_0010BED8[i].state) {
                case 0:
                    if (time >= D_0010BED8[i].start) {
                    D_0010BED8[i].state = 1;
                    D_0010BED8[i].alpha = 0.0f;
                }
                    break;
                case 1:
                    D_0010BED8[i].alpha += D_0010BED8[i].fadeIn;
                    if (1.0f <= D_0010BED8[i].alpha) {
                    D_0010BED8[i].alpha = 1.0f;
                    D_0010BED8[i].state = 2;
                }
                    draw = 1;
                    break;
                case 2:
                    if (time >= D_0010BED8[i].end) {
                    D_0010BED8[i].state = 3;
                }
                    draw = 1;
                    break;
                case 3:
                    D_0010BED8[i].alpha -= D_0010BED8[i].fadeOut;
                    if (D_0010BED8[i].alpha <= 0.0f) {
                    D_0010BED8[i].alpha = 0.0f;
                    D_0010BED8[i].state = 4;
                }
                    draw = 1;
                    break;
                case 4:
                    D_0010BED8[i].state = 5;
                    break;
            }
            if (draw) {
                drawLine(D_0010BED8[i].x, D_0010BED8[i].y, D_0010BED8[i].line);
                (*((void (**)(s32)) 0x100594))(4);
                (*((void (**)(u32, s32)) 0x10097C))(0xFFFFFFFFu, 0x100000);
                D_0010D0C0.a = D_0010BED8[i].alpha;
                D_0010D0C0.r = 1.0f;
                D_0010D0C0.b = 1.0f;
                D_0010D0C0.g = 1.0f;
                (*((void (**)(Color *)) 0x100980))(&D_0010D0C0);
                (*((void (**)(Sprite *, f32, s32, s32)) 0x100614))(&D_0010D098, 0.0f, 0, 0x22);
                (*((void (**)(s32)) 0x100594))(0);
            }
        }
    }
}
