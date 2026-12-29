#include "common.h"
#include "field_pad.h"

typedef struct  {
    s32 active;
    f32 level;
} S221DB0;
extern s32 D_0023B258;
extern u16 D_00236CEA;
extern s32 MsgBlocksPlay(void);
extern S221DB0 *func_00221DB0(void);

void func_00221EC8(void) {
    S221DB0 *e;
    int new_var; /* matching quirk */
    D_0023B258++;
    new_var = gFieldPad->held;
    new_var = gFieldPad->turn | new_var;
    if ((new_var | (gFieldPad->buttons | gFieldPad->buttonsPressed)) | gFieldPad->unk1C) {
        if (gFieldPad->turn) {
            D_0023B258 = 0;
        } else {
            D_0023B258 = 0;
        }
    }
    if ((MsgBlocksPlay() != 0) && (!(D_00236CEA & 8))) {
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
