#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s32 id;
    s32 value;
    s32 unk8;
    u8 padC[4];
    Vec3 unk10;
    u8 pad1C[0xB4 - 0x1C];
} Unk16F670;

typedef struct {
    s32 unk0;
    u8 pad4[4];
    f32 unk8;
} Unk16F940;

extern Unk16F670 D_0016F670[];
extern Unk16F940 D_0016F940;

void func_00134098(s32 kind, s32 id, s32 value) {
    s32 i;
    s32 end;
    Unk16F670 *e;

    if (kind == 0xC) {
        D_0016F940.unk0 = value;
        if (value == 1) {
            D_0016F940.unk8 = 0.0f;
        } else if (value > 0 && value < 4) {
            D_0016F940.unk8 = 1.0f;
        }
        return;
    }
    if (kind < 4) {
        e = &D_0016F670[kind];
        i = 3;
    } else {
        e = D_0016F670;
        i = 0;
    }
    for (; i < 4; i++, e++) {
        if (e->id != id) {
            e->id = id;
            e->unk8 = 0;
            *(Vec3 *)((u8 *)e + 0x18) = e->unk10;
        }
        e->value = value;
    }
}
