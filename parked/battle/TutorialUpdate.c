/* Parked: score 35 (permuter). */
#include "common.h"

typedef struct  {
    f32 width;
    u8 pad4[0xC];
    f32 open;
} TutorialGauge;
typedef struct  {
    s32 mode;
    s32 timer;
    s32 unk8;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} TutorialMark;
typedef struct  {
    s32 state;
    s32 closing;
    s32 kind;
    u8 padC[0x14];
    s32 frames;
    s32 fade;
    u8 pad28[0xC];
    s32 wait;
    u8 pad38[0x3C];
    u8 box[8];
    TutorialGauge gauge;
    u8 pad90[0x18];
    TutorialMark mark;
} Tutorial;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 pressed;
    s32 unkC;
    s32 repeat;
    s32 released;
} Pad;
typedef struct  {
    u8 pad[0xD8];
    s32 halted;
    u8 padDC[0x254 - 0xDC];
} Unit;
extern Tutorial *D_00170900;
extern Pad D_00161808;
extern Unit D_00161B18[];
extern s32 D_00161884;
extern s32 D_00161890;
extern void TutorialStep(void);
extern void func_00148158(void);

void TutorialUpdate(void) {
    Tutorial *tutorial = D_00170900;
    TutorialMark *mark;
    s32 *new_var3;
    float new_var2;
    Tutorial *new_var;
    s32 i;
    if (tutorial == 0) {
        return;
    }
    if (tutorial->state <= 0) {
        return;
    }
    (*((void (**)(void *)) 0x100A14))(tutorial->box);
    if (tutorial->fade == 2) {
        tutorial->gauge.open += 0.125f;
        if (tutorial->gauge.open >= 1.0f) {
            tutorial->gauge.open = 1.0f;
            tutorial->fade = 3;
        }
        new_var2 = tutorial->gauge.open * 16384.0f;
        tutorial->gauge.width = (*((f32 (**)(s32)) 0x100A44))(new_var2) * 520.0f;
    } else {
        if (tutorial->fade == 1) {
            tutorial->gauge.open -= 0.125f;
            if (tutorial->gauge.open <= 0.0f) {
                tutorial->gauge.open = 0.0f;
                tutorial->fade = 0;
            }
            tutorial->gauge.width = (*((f32 (**)(s32)) 0x100A44))(tutorial->gauge.open * 16384.0f) * 520.0f;
        }
        if (tutorial->wait <= 0) {
            TutorialStep();
        } else {
            tutorial->wait--;
        }
    }
    new_var = tutorial;
    if (new_var->fade >= 2) {
        D_00161808.released = 0;
        D_00161808.repeat = 0;
        D_00161808.pressed = 0;
    }
    if (tutorial->kind == 2) {
        D_00161890 = 1;
    }
    if (tutorial->kind == 1) {
        Unit *unit = D_00161B18;
        for (i = 0; i < 12; i++, unit++) {
            unit->halted = 1;
        }
    }
    if (((tutorial->mark.mode != 0) && ((mark = &tutorial->mark)->timer > 0)) && ((--mark->timer) <= 0)) {
        new_var3 = &mark->mode;
        switch (*new_var3) {
            case 2:
                tutorial->mark.mode = 3;
                break;
            case 1:
                mark->x = 320.0f;
                mark->y = 240.0f;
                tutorial->mark.mode = mark->unk8 = 0;
                mark->height = mark->width = 400.0f;
                break;
        }
    }
    tutorial->frames = 8;
    if (tutorial->closing > 0) {
        D_00161808.released = 0;
        D_00161808.repeat = 0;
        D_00161808.pressed = 0;
        if ((--tutorial->closing) <= 0) {
            (*((void (**)(s32)) 0x102240))(0x7E);
            (*((void (**)(void)) 0x100AB0))();
            (*((void (**)(void)) 0x100AB0))();
            (*((void (**)(void)) 0x100AB0))();
            func_00148158();
            D_00161884 = 1;
            tutorial->state = 0;
        }
    }
}
