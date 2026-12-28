#include "common.h"

typedef struct {
    u8 active;
    u8 pad1[3];
    s32 handle;
    u8 pad8[8];
} Slot1D3E98;

typedef struct {
    u8 pad0[0x18];
    Slot1D3E98 slot[4];
} Slots1D3E98;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    s32 model;
    u8 pad10[0x3C];
    Slots1D3E98 *slots;
    u8 pad50[0x60];
    f32 alpha;
    s32 mode;
    u8 padB8[4];
} Obj1D3E98;

typedef struct {
    s32 count;
    Obj1D3E98 *objs;
} List1D3E98;

extern List1D3E98 *D_00246D88;
extern u8 D_0023980C;
extern u8 D_0023AF11;
extern s32 ScriptFlagsGet(s32 a, s32 b);
extern void func_00217190(s32 model);
extern void func_0021BA88(s32 model, u32 flag, f32 alpha);

/* draw the objects' models, blinking every other frame */
void func_001D3E98(void) {
    s32 frame;
    s32 i;
    s32 n;
    s32 j;
    Obj1D3E98 *objs;

    if (!(D_0023980C & 2)) {
        return;
    }
    frame = ScriptFlagsGet(0x18, 0xC0) >> 6;
    n = D_00246D88->count;
    objs = D_00246D88->objs;
    for (i = 0; i < n; i++) {
        Obj1D3E98 *o = &objs[i];

        if (!(o->flags & 0x1000)) {
            continue;
        }
        if (!(o->flags & 1)) {
            continue;
        }
        if (o->flags & 0x10 ? frame & 2 : frame & 1) {
            continue;
        }
        if (!(o->flags & 0x10)) {
            if (o->model == 0) {
                continue;
            }
            func_00217190(o->model);
            if (o->flags & 8) {
                (*(void (**)(s32))0x100594)(0x2400);
                func_0021BA88(o->model, o->mode < 1U, o->alpha);
                (*(void (**)(s32))0x100594)(0);
            }
        } else if (o->slots != 0) {
            for (j = 0; j < 4; j++) {
                if (o->slots->slot[j].active != 0) {
                    s32 model = o->slots->slot[j].handle;

                    if (model != 0) {
                        func_00217190(model);
                        if (o->flags & 8) {
                            (*(void (**)(s32))0x100594)(0x2400);
                            func_0021BA88(model, o->mode < 1U, o->alpha);
                            (*(void (**)(s32))0x100594)(0);
                        }
                    }
                }
            }
        }
    }
    D_0023AF11 = 0;
}
