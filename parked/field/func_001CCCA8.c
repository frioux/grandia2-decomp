/* Score 120: right length; registers, operands or order differ. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CCCA8;

typedef struct {
    u8 pad0[6];
    s16 unk6;
    u16 flags;
    u8 padA[4];
    s16 step;
    f32 speed;
    u8 pad14[0x10];
    Model1CCCA8 *model;
    s32 unk28;
} Obj1CCCA8;

extern s32 D_00239888;
extern s32 D_0023988C;
extern s32 D_00238A70;
extern s32 SndAlloc(s32 sound);
extern void SndPlayAt(s32 handle, s32 sound, f32 *pos);

/* the sound of a footstep */
void func_001CCCA8(Obj1CCCA8 *o) {
    int new_var;
    s32 limit;
    s8 step;
    f32 speed;
    if (!(o->flags & 1)) {
        return;
    }
    if (o->model) {
        speed = o->speed;
    } else {
        speed = o->speed;
    }
    if (!(speed < 0.1f)) {
        limit = 0xC;
        if (speed < 11.99f) {
            limit = 0x10;
        }
        new_var = o->unk6 == 2;
        if (new_var) {
            limit = 0xC;
        }
        if (limit < step) {
            s32 sound;
            s32 handle;
            if (o->unk28 == 0) {
                return;
            }
            if (D_00239888 == 0) {
                sound = D_00238A70;
            } else {
                sound = D_0023988C + 0x3E8;
            }
            handle = SndAlloc(sound);
            if (handle >= 0) {
                SndPlayAt(handle, sound, o->model->pos);
            }
            step = 0;
        }
        step++;
        o->step = step;
    }
}
