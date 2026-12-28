/* parked (score 120): the float registers of the three times are assigned
 * in another order, and some integer registers */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
} DmaTimes;

extern s32 D_00236470;   /* corner of the screen */
extern u32 D_00236650[]; /* colors, good to bad */
extern u32 D_00239E90;
extern u32 D_00239E94;
extern u32 D_00239E98;
extern DmaTimes D_0023A240;
extern s32 func_00178DD0(void);

/* prints the frame times in milliseconds, colored by how bad they are */
void func_0017E898(void) {
    f32 frame;
    f32 cpu;
    f32 vu;
    f32 gs;
    s32 color;
    s32 x;
    s16 y;
    frame = (((f32) (*((u32 (**)(u32)) 0x1017F8))(D_00239E90)) / 333.33f) + 4.0f;
    cpu = ((f32) (*((u32 (**)(u32)) 0x1017F8))(D_00239E98)) / 333.33f;
    vu = ((f32) (*((u32 (**)(u32)) 0x1017F8))(D_00239E94)) / 333.33f;
    (*((void (**)(DmaTimes *)) 0x1006E8))(&D_0023A240);
    gs = ((f32) (*((u32 (**)(u32)) 0x1017F8))(D_0023A240.unk38)) / 333.33f;
    gs += ((f32) (*((u32 (**)(u32)) 0x1017F8))(D_0023A240.unk34)) / 333.33f;
    if (func_00178DD0() == 1) {
        x = 0x1B;
        y = 0x1C;
    } else {
        x = ((D_00236470 % 3) * 13) + 1;
        y = ((D_00236470 / 3) * 12) + 4;
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))((x << 16) | y, STR_0023CE98, frame);
    do {
        if (cpu > 40.0f) {
            color = 0;
        } else
            if (cpu <= 20.0f) {
            color = 3;
        } else
            if (cpu <= 30.0f) {
            color = 2;
        } else
            if (cpu <= 40.0f) {
            color = 1;
        }
    }
    while (0);
    (*((void (**)(u32)) 0x10081C))(D_00236650[color]);
    (*((void (**)(s32, const char *, ...)) 0x100810))((x << 16) | (y + 1), STR_0023CEB0, cpu);
    do {
        if (vu > 70.0f) {
            color = 0;
        } else
            if (vu <= 40.0f) {
            color = 3;
        } else
            if (vu <= 55.0f) {
            color = 2;
        } else
            if (vu <= 70.0f) {
            color = 1;
        }
    }
    while (0);
    (*((void (**)(u32)) 0x10081C))(D_00236650[color]);
    (*((void (**)(s32, const char *, ...)) 0x100810))((x << 16) | (y + 2), STR_0023CEC8, vu);
    do {
        if (gs > 90.0f) {
            color = 0;
        } else
            if (gs <= 40.0f) {
            color = 3;
        } else
            if (gs <= 60.0f) {
            color = 2;
        } else
            if (gs <= 90.0f) {
            color = 1;
        }
    }
    while (0);
    (*((void (**)(u32)) 0x10081C))(D_00236650[color]);
    (*((void (**)(s32, const char *, ...)) 0x100810))((x << 16) | (y + 3), STR_0023CEE0, gs);
    (*((void (**)(u32)) 0x10081C))(0xFFB0B0B0);
}
