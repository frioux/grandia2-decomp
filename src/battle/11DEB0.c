#include "common.h"

typedef struct {
    s32 id;
    u8 pad4[0x54];
    s32 target;             /* +0x58 */
    u8 pad5C[4];
    u32 flags;              /* +0x60 */
    u8 pad64[0x1C];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C8];
} Unit0011DEB0;

typedef struct {
    u8 pad0[0x58];
    s32 target;             /* +0x58 */
    u8 pad5C[0x24];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;             /* +0xA8 */
} Move0011DEB0;

extern Unit0011DEB0 D_00161B18[];
extern s32 D_00165648;
extern s32 D_00164ECC;
extern u32 D_00164EC8;
extern void func_0011CE28(Move0011DEB0 *, Unit0011DEB0 *, s32);
extern void func_0011E0F0(Unit0011DEB0 *, s32);

/* Applies a move to every unit in the fight, each struck from its own side. */
void func_0011DEB0(Move0011DEB0 *move, s32 value) {
    Unit0011DEB0 *unit = D_00161B18;
    u32 bit;
    f32 x;
    f32 z;
    s32 target;

    if (D_00165648 == 12) {
        D_00164ECC = 0;
    }
    switch (D_00164ECC) {
    case 3:
    case 6:
    case 15:
        x = z = 0.0f;
        target = move->target;
        break;
    case 7:
    case 10:
    case 12:
        x = move->x;
        z = move->z;
        target = move->target;
        break;
    default:
        target = move->target;
        x = D_00161B18[target].x;
        z = D_00161B18[target].z;
        break;
    }
    for (bit = 1; bit < 0x1000; bit <<= 1, unit++) {
        if (D_00164EC8 & bit) {
            if (unit->id == target) {
                if (x == 0.0f && z == 0.0f) {
                    func_0011CE28(move, unit, (s32)((*(f32 (**)(f32, f32))0x10190C)(-unit->x, -unit->z) * 65536.0 / 6.283184));
                } else {
                    func_0011CE28(move, unit, move->facing + 0x8000);
                }
            } else {
                func_0011CE28(move, unit, (s32)((*(f32 (**)(f32, f32))0x10190C)(x - unit->x, z - unit->z) * 65536.0 / 6.283184));
            }
            if (value != 0 && !(unit->flags & 4)) {
                func_0011E0F0(unit, value);
            }
            target = move->target;
        }
    }
}
