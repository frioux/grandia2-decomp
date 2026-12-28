/* score 10 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u8 pad0[8];
    u32 flags;
    u8 padC[0xC];
    u16 buttons;
    u16 pressed;
    s16 unk1C;
    s16 turn;
} S221EC8Pad;
typedef struct  {
    s32 active;
    f32 level;
} S221DB0;
extern S221EC8Pad *gFieldPad;
extern s32 D_0023B258;
extern u16 D_00236CEA;
extern s32 func_002074E8(void);
extern S221DB0 *func_00221DB0(void);

void func_00221EC8(void) {
    S221DB0 *e;
    s32 temp_new;
    D_0023B258++;
    temp_new = gFieldPad->flags;
    if (((gFieldPad->turn | temp_new) | (gFieldPad->buttons | gFieldPad->pressed)) | gFieldPad->unk1C) {
        if (gFieldPad->turn) {
            D_0023B258 = 0;
        } else {
            D_0023B258 = 0;
        }
    }
    if ((func_002074E8() != 0) && (!(D_00236CEA & 8))) {
        D_0023B258 = 0;
    }
    if (D_0023B258 >= 9000) {
        e = func_00221DB0();
        e->active = 1;
        e->level += 0.01f;
        if (0.7f <= e->level) {
            e->level = 0.7f;
        }
    } else {
        e = func_00221DB0();
        if (e->active == 1) {
            if (e->level == 0.0f) {
                e->active = 0;
            } else {
                e->level -= 0.02f;
                if (e->level <= 0.0f) {
                    e->level = 0.0f;
                }
            }
        }
    }
}
