#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccWarp {
    s16 map;
    s16 entry;
    s16 battle;
    u8 pad6[4];
    u8 point;
    u8 padB[9];
    s8 showPanel;
    s8 showFade;
    s16 wait;
    s16 frame;
} OccWarp;

typedef struct WarpCam {
    u8 pad0[0xC];
    f32 yaw;
} WarpCam;

extern u8 *gSaveData;
extern s32 D_00239E10;
extern f32 D_0023AF0C;

WarpCam *FldCamConfigGet(void);
void *PartyMemberGet(s32);
s32 FieldBattleTransitionTick(void);
void func_00227DD8(s32);
void func_00228008(s32);
void func_00227FE0(void);
void func_00228030(void);
void FldRainFree(void);
void FieldMapRequest(s32, s32);

void OccMapJumpForward(OccEntry *o) {
    OccWarp *s = (OccWarp *)((u8 *)(o) + 0x20);
    if (--s->wait > 0) {
        switch ((o->flags & 0x100) ? s->battle : 1) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            if (FieldBattleTransitionTick() == 0) {
                s->wait = 2;
                o->timer = 2;
            }
            break;
        }
        if (s->showFade) {
            func_00227DD8(s->frame);
        }
        if (s->showPanel) {
            func_00228008(s->frame);
        }
        s->frame++;
    } else {
        WarpCam *cam = FldCamConfigGet();
        PartyMemberGet(0);
        D_0023AF0C = (double)D_00239E10 * 360.0 * (1.0 / 65536.0) - cam->yaw;
        if (D_0023AF0C > 180.0f) {
            D_0023AF0C -= 360.0f;
        } else if (D_0023AF0C < -180.0f) {
            D_0023AF0C += 360.0f;
        }
        o->state = 0;
        o->flags &= ~0x30;
        if (s->showFade) {
            func_00227FE0();
        }
        if (s->showPanel) {
            func_00228030();
        }
        FldRainFree();
        gSaveData[0x668] = s->point;
        FieldMapRequest(s->map, s->entry);
    }
}
