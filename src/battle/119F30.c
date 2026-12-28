#include "common.h"
#include "slots.h"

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
        if (syRand() * 0.000030517578125f < 0.5f) {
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

typedef struct Unit0011A088 Unit0011A088;

typedef struct {
    u8 pad0[0x1C];
    void (*think)(Unit0011A088 *);
} Class0011A088;

struct Unit0011A088 {
    u8 pad0[0x48];
    s32 alive;              /* +0x48 */
    u8 pad4C[0x80];
    f32 pace;               /* +0xCC */
    u8 padD0[0x50];
    Class0011A088 *type;    /* +0x120 */
    u8 pad124[0x34];
    s32 speed;              /* +0x158 */
    u8 pad15C[0xF8];
};

extern Unit0011A088 btlUnits[];
extern f32 btlAverageSpeed;
extern s32 btlActingUnit;
extern s32 D_00161884;
extern s32 D_00164AC8;
extern s32 D_00165C48;
extern s32 D_00165C50[];
extern s32 D_001661B0[];
extern void func_0011B8B0(void);

/* Sets how fast every unit's turn comes round. */
void func_0011A088(void) {
    Unit0011A088 *unit;
    Unit0011A088 *other;
    s32 i;
    s32 n;
    s32 k;
    s32 j;

    btlAverageSpeed = 0.0f;
    n = 0;
    for (j = 0, other = btlUnits; j < 4; j++, other++) {
        if (other->alive != 0) {
            n++;
            btlAverageSpeed += other->speed;
        }
    }
    btlAverageSpeed /= n;
    btlActingUnit = 12;
    func_0011B8B0();
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->alive != 0) {
            if (unit->type->think != NULL) {
                unit->type->think(unit);
            }
            if (D_00161884 < 0) {
                return;
            }
            unit->pace = unit->speed / btlAverageSpeed;
            unit->pace /= D_00164AC8 * 60.0f + 240.0f;
        }
        D_001661B0[i] = 0;
    }
    for (; i < 12; i++, unit++) {
        if (unit->alive != 0) {
            if (unit->type->think != NULL) {
                unit->type->think(unit);
            }
            if (D_00161884 < 0) {
                return;
            }
            unit->pace = unit->speed / btlAverageSpeed;
            unit->pace /= D_00164AC8 * 60.0f + 240.0f;
        }
    }
    D_00165C48 = -1;
    for (k = 11; k >= 0; k--) {
        D_00165C50[k] = 0;
    }
}
