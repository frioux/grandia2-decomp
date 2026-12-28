#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x254 - 0x4C];
} Unit;

typedef struct {
    s32 unk0;
    s32 first;
    s32 second;
} Choice;

extern Unit D_00161B18[];

void func_0015A338(Choice *choice, s32 i, s32 end, s32 flags) {
    Unit *unit = &D_00161B18[i];
    s32 ascending = flags < 0x100;
    f32 best[2];
    s32 offset;

    do {
        best[0] = best[1] = !ascending ? 99999.0f : -99999.0f;
        switch (flags & 0xFF) {
        case 1:
            offset = 0x2C;
            break;
        case 2:
            offset = 0x30;
            break;
        case 3:
            offset = 0x34;
            break;
        case 4:
            offset = 0x38;
            break;
        case 5:
            offset = 0x28;
            break;
        case 6:
            offset = 0x18;
            break;
        default:
            offset = 0x10;
            break;
        }
    } while (0);
    for (; i < end; i++, unit++) {
        if (unit->state >= 0x40) {
            f32 value = *(s32 *)((u8 *)unit + 0x124 + offset);

            value += SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 0.5f;
            if (!ascending ? value < best[0] : best[0] < value) {
                best[1] = best[0];
                best[0] = value;
                choice->second = choice->first;
                choice->first = i;
            } else if (!ascending ? value < best[1] : best[1] < value) {
                best[1] = value;
                choice->second = i;
            }
        }
    }
}
