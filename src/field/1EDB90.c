#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccTrap {
    s16 damage;
    s16 knock;
    s16 dir;
    s16 size;
    f32 depth;
    s16 mask;
} OccTrap;

typedef struct TrapChr {
    u8 pad0[2];
    s16 id;
    u8 pad4[4];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
} TrapChr;

typedef struct TrapStat {
    u8 pad0[0x1C];
    s16 max;
    s16 hp;
    u8 pad20[0x3E];
    u8 resist;
    u8 pad5F[8];
    u8 status;
    u8 pad68[4];
} TrapStat;

extern TrapStat *D_0023A360;

TrapChr *func_001CEE38(s32);
void func_001C9288(TrapStat *, s32, s32, s32, s32);
void func_001C8998(TrapStat *, s32, s32, s32);
void FldMoveCmdGlobalAdd22(s32, s32);
s32 SndAlloc(s32);
void SndPlay(s32, s32);
void FldObjMoveVelocityDirect(void *, f32 *, s32, f32);

void func_001EDB90(OccEntry *o) {
    OccTrap *s = (OccTrap *)((u8 *)(o) + 0x20);
    s32 hit[4];
    s32 i;
    TrapChr *c;

    for (i = 0; i < 4; i++) {
        hit[i] = 0;
        if ((s->mask >> i) & 1) {
            c = func_001CEE38(i);
            if (c != 0 && !(c->flags & 0x1000)) {
                TrapStat st;
                TrapStat *p;
                f32 rate;
                hit[i] = 1;
                p = (TrapStat *)((u8 *)D_0023A360 + (c->id - 1) * 0x6C);
                (*(void *(**)(void *, void *, s32))0x1019A0)(&st, p, 0x6C);
                func_001C9288(&st, 0, 0, 0, 3);
                func_001C8998(&st, -1, 0, 3);
                if (p->hp > 0) {
                    switch (s->damage) {
                    case 1:
                        rate = 0.05f;
                        hit[i] = 2;
                        break;
                    case 2:
                        rate = 0.1f;
                        hit[i] = 2;
                        break;
                    case 3:
                        rate = 0.15f;
                        hit[i] = 2;
                        break;
                    default:
                        rate = 0.0f;
                        break;
                    }
                    p->hp -= (s32)(st.max * rate);
                    if (p->hp <= 0) {
                        p->hp = 1;
                    }
                }
                if (o->flags & 0x100) {
                    if (!(st.resist & 1)) {
                        p->status |= 1;
                        hit[i] = 2;
                    }
                }
                if (o->flags & 0x200) {
                    if (!(st.resist & 0x20)) {
                        p->status |= 0x20;
                        hit[i] = 2;
                    }
                }
                FldMoveCmdGlobalAdd22(i, 0x3C);
            }
        }
    }
    if (hit[0] == 2 || hit[1] == 2 || hit[2] == 2 || hit[3] == 2) {
        SndPlay(SndAlloc(0x17), 0x17);
    }
    if (s->mask & 1) {
        c = func_001CEE38(0);
        if (c != 0 && !(c->flags & 0x1000)) {
            f32 v[3];
            f32 spd;
            s32 k;
            s32 ang;
            f32 x;
            f32 cs;

            v[0] = 0.0f;
            switch (s->size) {
            case 1:
                v[1] = 23.3f;
                v[2] = -70.0f;
                spd = 10.0f;
                break;
            case 2:
                v[1] = 13.3f;
                v[2] = -35.0f;
                spd = 6.0f;
                break;
            case 0:
            default:
                v[1] = 16.7f;
                v[2] = -50.0f;
                spd = 8.0f;
                break;
            }
            if (o->flags & 0x400) {
                v[2] = -s->depth;
            }
            switch (s->knock) {
            case 1:
                v[1] = 0.0f;
                k = 2;
                break;
            case 2:
                k = 3;
                break;
            case 0:
            default:
                return;
            }
            switch (s->dir) {
            case 0:
                ang = 0x8000 - c->angle;
                break;
            case 1:
                ang = 0;
                break;
            case 2:
                ang = -0x2000;
                break;
            case 3:
                ang = -0x4000;
                break;
            case 4:
                ang = -0x6000;
                break;
            case 5:
                ang = -0x8000;
                break;
            case 6:
                ang = -0xA000;
                break;
            case 7:
                ang = -0xC000;
                break;
            case 8:
                ang = -0xE000;
                break;
            }
            x = -(*(f32 (**)(s32))0x100A44)(ang) * v[2];
            cs = (*(f32 (**)(s32))0x100598)(ang);
            v[0] = x;
            v[2] = cs * v[2];
            ((void (*)(void *, f32 *, f32, s32))FldObjMoveVelocityDirect)(c, v, spd, k);
        }
    }
}
