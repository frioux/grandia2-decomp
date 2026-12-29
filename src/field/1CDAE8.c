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

extern Obj1CDAE8 *PartyMemberGet(s32 index);
extern Vec1CDAE8 chrLadderWork[];
extern s32 gChrLadderAngle;
extern void FldInputLockSet(s32 arg0, s32 arg1);

/* start a climb between two points */
void ChrLadderStart(Vec1CDAE8 *ends, f32 angle) {
    Obj1CDAE8 *lead = PartyMemberGet(0);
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
        chrLadderWork[0].x = ends[1].x;
        chrLadderWork[0].y = ends[1].y;
        chrLadderWork[0].z = ends[1].z;
        chrLadderWork[1].x = ends[0].x;
        chrLadderWork[1].y = ends[0].y;
        chrLadderWork[1].z = ends[0].z;
    } else {
        m = lead->model;
        for (i = 0; i < 2; i++) {
            chrLadderWork[i].x = ends[i].x;
            chrLadderWork[i].y = ends[i].y;
            chrLadderWork[i].z = ends[i].z;
        }
    }
    gChrLadderAngle = (angle * 65536.0) / 360.0;
    h = m->height;
    new_var = chrLadderWork[0].y - h;
    top = chrLadderWork[1].y;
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
        lead = PartyMemberGet(i);
        if (lead != 0) {
            lead->delay = i * step;
  do { } while (0);
            lead->mode = 2;
            lead->state = 0;
        }
    }
    FldInputLockSet(0, 1);
}
