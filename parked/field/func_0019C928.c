#pragma nosched
#include "common.h"

/* PARKED at score 20: the disc sets a0 of func_00207BD8 in the delay slot
 * (here a2). */

typedef struct {
    s32 unk0;
    s32 sound;
    s16 *source;
    s32 unkC;
} Request;

extern s32 D_0023A34C;
extern char D_0023FFB0[];

s32 func_00207D00(char *name, s32 arg);
s32 func_00207BD8(s32 file, s32 sectors, void *buffer);
void *func_00208B40(s32 size);
void func_00208BF0(void *buffer);

void func_0019C928(void) {
    Request r;
    s32 position;
    s32 sectors;
    s32 file = func_00207D00(D_0023FFB0, D_0023A34C);
    s16 *buffer;

    (*(void (**)(s32, s32 *))0x100354)(file, &position);
    (*(s32 (**)(s32, s32 *))0x100350)(file, &sectors);
    buffer = func_00208B40(sectors << 11);
    func_00207BD8(file, sectors, buffer);
    (*(void (**)(s32))0x100308)(file);
    {
        s32 sound = *buffer;
        r.source = buffer;
        r.unk0 = 0;
        do {
        } while (0);
        r.sound = sound;
        r.unkC = 0;
    }
    do {
        (*(void (**)(Request *))0x102248)(&r);
    } while (0);
    (*(void (**)(void))0x102250)();
    func_00208BF0(buffer);
}
