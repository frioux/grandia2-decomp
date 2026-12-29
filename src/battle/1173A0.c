#include "common.h"
#include "slots.h"
/* On its own: built with the other compiler version. */
#pragma cc 991111-01

typedef struct {
    s32 width;
    s32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Surface001173A0;

extern void UtilFillWords(void *, s32, s32);

void BtlTextClear(void *tex, s32 flags) {
    void *image;
    s32 wide = flags & 0x200;
    Surface001173A0 surface;

    if (wide) {
        image = ((void * (*)(s32)) *(s32 *)memAllocSlot)(0x8000);
        UtilFillWords(image, 0x2000, 0);
    } else {
        image = ((void * (*)(s32)) *(s32 *)memAllocSlot)(0x4000);
        UtilFillWords(image, 0x1000, 0);
    }
    if (wide) {
        surface.width = 0x200;
        surface.unk18 = 0x200;
    } else {
        surface.width = 0x100;
        surface.unk18 = 0x100;
    }
    surface.unk8 = 0;
    surface.height = 0x20;
    surface.unkC = 0;
    surface.unk10 = 0;
    surface.unk14 = 0;
    ((void (*)(void *, void *, s32, Surface001173A0 *)) *(s32 *)njReLoadRectangleTexturePartNumSlot)(tex, image, 0x40000000, &surface);
    ((void (*)(void *)) *(s32 *)memFreeSlot)(image);
    NO_TAIL_CALL();
}
