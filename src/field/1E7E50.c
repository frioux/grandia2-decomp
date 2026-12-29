#include "common.h"
#include "field_occ.h"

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
extern s32 gCamAngleYaw;
extern f32 gCamEntryYawOffset;

WarpCam *FldCamConfigGet(void);
void *PartyMemberGet(s32);
s32 FieldBattleTransitionTick(void);
void GuestPerchStep(s32);
void GuestAttachStep(s32);
void GuestPerchEnd(void);
void GuestAttachEnd(void);
void FldRainFree(void);
void FieldMapRequest(s32, s32);

void OccMapJumpForward(OccEntry *o) {
    OccWarp *s = (OccWarp *)o->params.raw;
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
            GuestPerchStep(s->frame);
        }
        if (s->showPanel) {
            GuestAttachStep(s->frame);
        }
        s->frame++;
    } else {
        WarpCam *cam = FldCamConfigGet();
        PartyMemberGet(0);
        gCamEntryYawOffset = (double)gCamAngleYaw * 360.0 * (1.0 / 65536.0) - cam->yaw;
        if (gCamEntryYawOffset > 180.0f) {
            gCamEntryYawOffset -= 360.0f;
        } else if (gCamEntryYawOffset < -180.0f) {
            gCamEntryYawOffset += 360.0f;
        }
        o->state = 0;
        o->flags &= ~0x30;
        if (s->showFade) {
            GuestPerchEnd();
        }
        if (s->showPanel) {
            GuestAttachEnd();
        }
        FldRainFree();
        gSaveData[0x668] = s->point;
        FieldMapRequest(s->map, s->entry);
    }
}
