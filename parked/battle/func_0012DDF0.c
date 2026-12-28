/* Parked: score 25. One register in the check of the last group differs. */
#include "common.h"

typedef struct {
    s32 state;
    f32 level;
    f32 value;
    f32 unkC;
} Fade0012DDF0;

typedef struct {
    s32 id;
    u8 pad4[0x1BC];
    u32 status;             /* +0x1C0 */
} Unit0012DDF0;

extern Fade0012DDF0 D_0016EAA8[][8];
extern Fade0012DDF0 D_0016EAC8[][8];
extern Fade0012DDF0 D_0016EAE8[][8];
extern void func_0012DC88(Fade0012DDF0 *, s32);
extern void func_0012DCD0(Fade0012DDF0 *, f32);

/* Shows and stacks the icons of what ails a unit. */
void func_0012DDF0(Unit0012DDF0 *unit) {
    u32 status = unit->status;
    f32 y = 0.0f;

    func_0012DC88(&D_0016EAA8[unit->id][0], status & 1);
    func_0012DC88(&D_0016EAA8[unit->id][1], status & 0x10);
    func_0012DC88(&D_0016EAA8[unit->id][2], status & 2);
    func_0012DC88(&D_0016EAA8[unit->id][3], status & 4);
    func_0012DC88(&D_0016EAA8[unit->id][4], status & 8);
    func_0012DC88(&D_0016EAA8[unit->id][5], status & 0x20);
    func_0012DC88(&D_0016EAA8[unit->id][6], status & 0x40);
    func_0012DCD0(&D_0016EAA8[unit->id][0], y);
    func_0012DCD0(&D_0016EAA8[unit->id][1], y);
    if (D_0016EAA8[unit->id][0].state > 0 || D_0016EAA8[unit->id][1].state > 0) {
        y = 40.0f;
    }
    func_0012DCD0(&D_0016EAA8[unit->id][2], y);
    func_0012DCD0(&D_0016EAA8[unit->id][3], y);
    if (D_0016EAA8[unit->id][2].state > 0 || D_0016EAA8[unit->id][3].state > 0) {
        y += 40.0f;
    }
//{
    func_0012DCD0(&D_0016EAA8[unit->id][4], y);
//|
    func_0012DCD0(D_0016EAA8[unit->id] + 4, y);
//}
//{
    if (D_0016EAA8[unit->id][4].state > 0) {
        y += 40.0f;
    }
//|
    if (D_0016EAA8[unit->id][4].state > 0) {
        y += 40.0f;
    }
//}
//{
    func_0012DCD0(&D_0016EAA8[unit->id][5], y);
    if (D_0016EAA8[unit->id][5].state > 0) {
        y += 40.0f;
    }
    func_0012DCD0(&D_0016EAA8[unit->id][6], y);
//|
    {
        Fade0012DDF0 *fade = &D_0016EAA8[unit->id][5];

        func_0012DCD0(fade, y);
    }
    if (D_0016EAA8[unit->id][5].state > 0) {
        y += 40.0f;
    }
    func_0012DCD0(&D_0016EAA8[unit->id][6], y);
//|
    func_0012DCD0(D_0016EAA8[unit->id] + 4 + 1, y);
    if (D_0016EAA8[unit->id][5].state > 0) {
        y += 40.0f;
    }
    func_0012DCD0(D_0016EAA8[unit->id] + 4 + 2, y);
//|
    func_0012DCD0(&D_0016EAA8[unit->id][5], y);
    if (D_0016EAA8[unit->id][5].state >= 1) {
        y = y + 40.0f;
    }
    func_0012DCD0(&D_0016EAA8[unit->id][6], y);
//}
    NO_TAIL_CALL();
}
