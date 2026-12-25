#include "common.h"

void func_00254D88(void) {
}

typedef struct {
    s32 unk0;
    s32 handle;
    s32 unk8[0x11];
    s16 open;
    s16 unk4E;
    s32 unk50;
} E;
typedef struct {
    s32 count;
    u8 pad[0x107C];
    E file[1];
} W;
extern W *D_002E6AE0;
extern s32 fsClose(s32);

void func_00254D90(E *f) {
    s32 i;

    for (i = 0; i < D_002E6AE0->count; i++) {
        if (D_002E6AE0->file[i].open != 0 && f == &D_002E6AE0->file[i]) {
            while (fsClose(f->handle) < 0) {
            }
            D_002E6AE0->file[i].open = 0;
            break;
        }
    }
}
