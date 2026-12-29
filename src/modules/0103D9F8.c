#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 D_01046044[];

void BtlMod103Move76MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    v10 = *(s32 *)D_01046044;
    if (a1 == 3) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 25) {
        movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
    } else if (a1 == 85) {
        IpPanelSetMode(4, 16, 1);
        IpGaugeSetShown(1);
    } else if (a1 == 97) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 144) {
        M(s32, v10, 0x54)++;
    } else if (a1 == 251) {
        M(s32, v10, 0x54)++;
    }
    switch (a1) {
    case 2:
        SePlayHeld(0x91c, 0);
        break;
    case 41:
        SePlayHeld(0x91d, 0);
        break;
    case 76:
        SePlayHeld(0x91e, 0);
        break;
    case 116:
        SePlayHeld(0x91f, 0);
        break;
    case 151:
        SePlayHeld(0x920, 0);
        break;
    case 191:
        SePlayHeld(0x921, 0);
        break;
    case 226:
        SePlayHeld(0x922, 0);
        break;
    case 0x10a:
        SePlayHeld(0x923, 0);
        break;
    }
}
