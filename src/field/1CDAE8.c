#include "common.h"

typedef struct {
    u8 pad0[0xC];
    f32 height;
} Model1CDAE8;

typedef struct {
    u8 pad0[4];
    u8 state;
    u8 pad5;
    s16 mode;
    u8 pad8[4];
    s16 delay;
    u8 padE[0x16];
    Model1CDAE8 *model;
} Obj1CDAE8;

typedef struct {
    f32 x, y, z;
} Vec1CDAE8;

extern Obj1CDAE8 *func_001CEE38(s32 index);
extern Vec1CDAE8 D_00246CD8[];
extern s32 D_00246D08;
extern void func_00207688(s32 arg0, s32 arg1);

/* start a climb between two points */
void func_001CDAE8(Vec1CDAE8 *ends, f32 angle) {
    Obj1CDAE8 *lead = func_001CEE38(0);
    float new_var;
    Model1CDAE8 *m;
    s32 i;
    s32 step;
    f32 h;
    f32 top;
    double a;
    double b;
    if (lead->mode == 2) {
        return;
    }
    if (ends[0].y > ends[1].y) {
        m = lead->model;
        D_00246CD8[0].x = ends[1].x;
        D_00246CD8[0].y = ends[1].y;
        D_00246CD8[0].z = ends[1].z;
        D_00246CD8[1].x = ends[0].x;
        D_00246CD8[1].y = ends[0].y;
        D_00246CD8[1].z = ends[0].z;
    } else {
        m = lead->model;
        for (i = 0; i < 2; i++) {
            D_00246CD8[i].x = ends[i].x;
            D_00246CD8[i].y = ends[i].y;
            D_00246CD8[i].z = ends[i].z;
        }
    }
    D_00246D08 = (angle * 65536.0) / 360.0;
    h = m->height;
    new_var = D_00246CD8[0].y - h;
    top = D_00246CD8[1].y;
    a = new_var;
    if (a < 0) {
        a = 0 - a;
    }
    b = top - h;
    if (b < 0) {
        b = 0 - b;
    }
    step = 40;
    if (!(a >= b)) {
        step = 30;
    }
    for (i = 0; i < 4; i++) {
        lead = func_001CEE38(i);
        if (lead != 0) {
            lead->delay = i * step;
  do { } while (0);
            lead->mode = 2;
            lead->state = 0;
        }
    }
    func_00207688(0, 1);
}
