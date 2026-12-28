#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 state;
    u8 flags;
    u8 pad6[2];
    s32 unk8;
    f32 scale;
    u8 pad10[4];
    s32 unk14[2];
    s32 buffers[4];
    s32 unk2C[3];
} S21F540;

extern s32 *D_0024950C;
extern void *D_00249508;
extern S21F540 *func_0021F700(s32);
extern void FieldHeapFree(void *);

void func_0021F540(void) {
    S21F540 *bg;
    s32 count;
    s32 i;
    s32 j;

    count = *D_0024950C;
    for (i = 0; i < count; i++) {
        bg = func_0021F700(i);
        if (bg->flags & 1) {
            for (j = 0; j < 4; j++) {
                if (bg->buffers[j] != 0) {
                    (*(void (**)(s32))njReleaseTextureNumGSlot)(bg->buffers[j]);
                }
            }
        }
        bg->flags = 2;
        bg->scale = 1.0f;
        bg->state = 0;
        bg->unk8 = 0;
        bg->id = 0;
        for (j = 1; j >= 0; j--) {
            bg->unk14[j] = 0;
        }
        for (j = 2; j >= 0; j--) {
            bg->buffers[j] = 0;
        }
        for (j = 2; j >= 0; j--) {
            bg->unk2C[j] = 0;
        }
    }
    {
        void *block = D_00249508;

        *D_0024950C = 0;
        if (block != 0) {
            FieldHeapFree(block);
            D_00249508 = 0;
        }
    }
}
