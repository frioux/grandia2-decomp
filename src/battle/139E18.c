#include "common.h"

typedef struct  {
    s32 index;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[0x24];
    f32 position[3];
    u8 unk8C[0x1C8];
} Actor;
typedef struct  {
    s32 state;
    s32 timer;
    u8 unk8[0x10];
    Actor *actor;
    u8 unk1C[0x14];
    f32 x;
    f32 y;
    u8 unk38[4];
    s32 phase;
    u8 unk40[0x34];
    s32 count;
    s32 closing;
    f32 *focus;
    u8 unk80[0x10];
    f32 points[5][2];
    s32 unkB8;
    u8 unkBC[0xC];
    s32 cursor[4];
} Command;
extern Command *btlTargetMenu;
extern Actor btlUnits[];
extern void SePlay(s32, s32);
extern void BtlCaptionShow(Actor *, s32);
extern void IpPanelSetMode(s32, s32, s32);
extern void BtlUnitInfoOpen(s32, Actor *);
extern void BtlCaptionClose(void);
extern void MenuTacticsOpen(void);
extern void BtlFindOpenSpots(f32 *, s32);
extern void IpGaugeClearActor(void);
extern void BtlSchedActFinish(s32);
extern void CameraStart(s32, s32, Actor *, s32);
extern void BattleFree(void *);

void BtlTargetMenuSetState(u32 state) {
    s32 i;
    s32 j;
    switch (state) {
        case 0x10:
            SePlay(0x10, 0);
            btlTargetMenu->x = 420.0f;
            btlTargetMenu->y = -60.0f;
            BtlCaptionShow(btlTargetMenu->actor, btlTargetMenu->cursor[btlTargetMenu->actor->index]);
            IpPanelSetMode(4, 0x10, 1);
            btlTargetMenu->phase = 2;
            break;
        case 0x22:
        case 0x23: {
            s32 mode = state != 0x23;
            if (btlTargetMenu->state == 0x10) {
                mode |= 0x10;
            }
            BtlUnitInfoOpen(mode, btlTargetMenu->actor);
            IpPanelSetMode(4, 0x12, 1);
            BtlCaptionShow(btlTargetMenu->actor, btlTargetMenu->cursor[btlTargetMenu->actor->index]);
            break;
        }
        case 0x26:
            BtlCaptionClose();
            MenuTacticsOpen();
            break;
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43: {
            Actor *target = &btlUnits[btlTargetMenu->actor->target];
            if (btlTargetMenu->count < 13) {
                BtlCaptionShow(target, btlTargetMenu->cursor[target->index]);
                btlTargetMenu->phase = 3;
            } else {
                BtlCaptionClose();
                btlTargetMenu->phase = 8;
            }
            IpPanelSetMode(4, 0x10, 1);
            btlTargetMenu->focus = target->position;
            btlTargetMenu->timer = 0;
            break;
        }
        case 0x45:
            BtlFindOpenSpots(btlTargetMenu->points[0], 0);
            btlTargetMenu->unkB8 = 2;
            btlTargetMenu->phase = 0;
            for (i = 0; i < 4; i++) {
            for (j = i + 1; j < 5; j++) {
                if (btlTargetMenu->points[i][0] > btlTargetMenu->points[j][0]) {
                    f32 a = btlTargetMenu->points[i][0];
                    f32 b;
                    btlTargetMenu->points[i][0] = btlTargetMenu->points[j][0];
                    btlTargetMenu->points[j][0] = a;
                    b = btlTargetMenu->points[i][1];
                    btlTargetMenu->points[i][1] = btlTargetMenu->points[j][1];
                    btlTargetMenu->points[j][1] = b;
                }
            }
        }
            break;
        case 0:
            BtlCaptionClose();
            IpGaugeClearActor();
            IpPanelSetMode(4, 0x10, 1);
            BtlSchedActFinish(btlTargetMenu->actor->index);
            CameraStart(1, 0x40, btlTargetMenu->actor, 0);
            BattleFree(btlTargetMenu);
            btlTargetMenu = 0;
            return;
    }
    btlTargetMenu->state = state;
    btlTargetMenu->timer = 0;
    if (btlTargetMenu->closing != 0) {
        btlTargetMenu->closing = 4;
    }
}
