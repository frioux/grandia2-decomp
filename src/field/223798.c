#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec223830;

typedef struct {
    Vec223830 prev;
    Vec223830 pos;
} S23B184;

typedef struct {
    u8 pad0[0x44];
    f32 x;
    f32 y;
    f32 z;
} S223830Cam;

typedef struct {
    u8 active;
    u8 pad1[7];
} S23B188;

extern void func_00208BF0(void *);
extern S23B184 *D_0023B184;
extern S23B188 *D_0023B188;
extern s32 D_0023B18C;
extern s32 D_0023B190;
extern s32 D_0023B198;
extern s32 D_0023B19C;
extern s32 D_0023B1A0;
extern s32 D_0023B1C8;

void func_00223798(void) {
    if (D_0023B1A0 > 0) {
        func_00208BF0((void *)D_0023B18C);
        func_00208BF0(D_0023B188);
        func_00208BF0(D_0023B184);
        D_0023B18C = 0;
        D_0023B188 = 0;
        D_0023B184 = 0;
        D_0023B190 = 0;
        D_0023B1A0 = 0;
        D_0023B1C8 = 0;
        D_0023B198 = 0;
        D_0023B19C = 0;
    }
}

extern f32 D_0023B1AC;
extern f32 D_0023B1A4;
extern S223830Cam *func_00212DB8(void);
extern f32 func_001F23B0(f32);

void func_00223830(s32 i) {
    S223830Cam *cam = func_00212DB8();
    S23B184 *e;
    Vec223830 *pos;

    D_0023B188[i].active = 1;
    e = &D_0023B184[i];
    pos = &e->pos;
    e->pos.x = cam->x + func_001F23B0(D_0023B1AC);
    pos->y = cam->y + D_0023B1A4;
    pos->z = cam->z + func_001F23B0(D_0023B1AC);
    e->prev.x = e->pos.x;
    e->prev.y = pos->y;
    e->prev.z = pos->z;
}
