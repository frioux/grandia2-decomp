#include "common.h"

extern s32 D_001657B0;
extern s32 D_001655D0;
extern s32 gSpecialBattle;
extern s32 PackEntry(void *, s32);
extern void *func_0010F748(s32 *);
extern void func_0014CBC8(void *);
extern void BattleFree(void *);

/* Loads the music of the battle from the pack: the one asked for, one of the
 * ordinary pairs for the place, or the special battle's own. */
void func_00119F30(void *pack) {
    s32 entry;
    s32 id;
    void *data;

    if (D_001657B0 > 0) {
        id = D_001657B0;
    } else if (gSpecialBattle == 0) {
        switch (D_001655D0) {
        case 1:
            id = 0x2D;
            break;
        case 2:
            id = 0x2F;
            break;
        default:
            id = 0x2B;
            break;
        }
        if ((*(s32 (**)(void))0x101970)() * 0.000030517578125f < 0.5f) {
            id++;
        }
    } else {
        switch (gSpecialBattle) {
        case 12:
            id = 0x31;
            break;
        case 13:
            id = 0x32;
            break;
        case 1:
            id = 0x33;
            break;
        case 2:
        case 8:
            id = 0x34;
            break;
        case 3:
        case 6:
            id = 0x35;
            break;
        case 5:
            id = 0x36;
            break;
        case 7:
            id = 0x37;
            break;
        case 4:
        case 9:
            id = 0x38;
            break;
        default:
            id = 0x2B;
            break;
        }
    }
    entry = PackEntry(pack, id);
    data = func_0010F748(&entry);
    func_0014CBC8(data);
    BattleFree(data);
}
