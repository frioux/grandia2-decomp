/* Score 1964: 3 instructions shorter than the disc. */
#include "common.h"

typedef struct {
    u8 id;
    u8 kind;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u16 unk8;
} Use1C8360;

typedef struct {
    u8 id;
    s8 kind;
    u16 unk2;
    u8 pad4[0x12];
    s8 unk16;
    u8 pad17[5];
    s8 rate;
    u8 unk1D;
} Effect1C8360;

typedef struct {
    u8 pad0[0x48];
    s32 effect;
    u8 pad4C[4];
} Item1C8360;

typedef struct {
    u8 pad0[0x67];
    u8 status;
    u8 pad68[4];
} Member1C8360;

typedef struct {
    u8 pad0[0x24];
    s8 count[0x654];
} Pack1C8360;

extern Pack1C8360 *D_0023A358;
extern Item1C8360 *D_0023A368;
extern Member1C8360 *D_0023A360;
extern s32 func_001C7F50(Use1C8360 *use, s32 member);
extern void func_001C6DE8(Use1C8360 *use, s32 member);

/* use an item of the pack on a member */
s32 func_001C8360(s16 id, s32 member) {
    Use1C8360 use;
    s32 unused[4];
    Pack1C8360 *pack = D_0023A358;
    Item1C8360 *item = &D_0023A368[id];
    Member1C8360 *m = &D_0023A360[member];
    s8 *count = pack->count;
    Effect1C8360 *effect;
    s32 rate;

    if (count[id] != 0 && item->effect != -1) {
        effect = (Effect1C8360 *)((u8 *)D_0023A368 + item->effect);
        if (effect->kind == 1 && (m->status & 0x80)) {
            if (!(effect->unk16 & 0x80)) {
                return -1;
            }
        }
        use.id = effect->id;
        use.kind = effect->kind;
        use.unk4 = 0;
        use.unk2 = effect->unk2;
        use.unk6 = effect->unk16;
        use.unk8 = 0;
        use.unk7 = effect->unk1D;
        if (func_001C7F50(&use, member) != 0) {
            func_001C6DE8(&use, member);
            rate = effect->rate;
            if (rate == 0) {
                return 1;
            }
            if (rate != 100) {
                if (rate > (*(s32 (**)(void))0x101970)() * 0.000030517578f * 100.0f) {
                    return 1;
                }
            }
            count[id]--;
            return count[id];
        }
    }
    return -1;
}
