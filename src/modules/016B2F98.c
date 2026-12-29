#include "common.h"

/* one of the two sets of twelve quads the effect draws */
typedef struct {
    u8 unk00[0x70];
    s32 active;
    u8 unk74[0x10];
    s32 texture;
    u8 unk88[0x20];
} Quad; /* size 0xA8 */

typedef struct {
    u8 unk00[0x14];
    u8 unk14[0x50];
    u8 textures[12][8];
    u8 unkC4[0x34];
    Quad quads[2][12];
    Quad front;
} EffectWork;

typedef struct {
    u8 unk00[0x14];
    EffectWork *work;
} Effect;

void func_016B2F98(Effect *effect) {
    EffectWork *work;
    Quad *quad;
    Quad *end;
    s32 i;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 color[4];

    work = effect->work;
    (*(void (**)(void *))0x100A14)(work->unk14);
    (*(void (**)(s32))0x100A24)(0);
    (*(void (**)(Quad *, s32, s32))0x100630)(&work->front, 4, 1);
    for (i = 0; i < 2; i++) {
        switch (i) {
        case 0:
            quad = &work->quads[0][0];
            end = &work->quads[1][0];
            goto loop;
        case 1:
            quad = &work->quads[1][0];
            end = &work->front;
            goto loop;
        loop: /* matching quirk: the loop over the quads is inside the switch */
        default:
            if (quad->active) {
                (*(void (**)(void *))0x100A14)(work->textures[quad->texture]);
                (*(void (**)(s32))0x100A24)(0);
                (*(void (**)(Quad *, s32, s32))0x100630)(quad, 4, 1);
            }
            quad++;
            if (quad >= end) {
                break;
            }
            goto loop;
        }
    }
    (*(void (**)(s32, s32))0x100588)(0, 8);
    (*(void (**)(s32, s32))0x100588)(1, 6);
    color[0] = color[1] = color[2] = color[3] = 1.0f;
    (*(void (**)(f32 *))0x100980)(color);
    (*(void (**)(s32))0x1080E8)(0);
}
