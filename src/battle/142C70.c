#include "common.h"
#include "battle.h"

extern s32 *D_001703F8;

s32 func_00142C70(void) {
    return D_001703F8 == 0;
}

typedef struct {
    void *texture;
    s32 count;
} TexList;

extern void *gMessage;
extern u8 D_00170408[];
extern TexList D_00170418;

void MessageInit(void) {
    u8 param[0x30];
    s32 *image;
    TexList *list;
    gMessage = 0;
    image = ((s32 *(*)(s32)) *(s32 *)0x1017A8)(0x4000);
    *image = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)0x100A18)(param, image, 0x8902, 0x100, 0x20);
    list = &D_00170418;
    list->count = 1;
    list->texture = D_00170408;
    ((void (*)(void *, void *, s32, s32)) *(s32 *)0x100A20)(list->texture, param, 0xFD, 0x40800000);
    ((void (*)(void *)) *(s32 *)0x10077C)(list);
    ((void (*)(s32 *)) *(s32 *)0x101798)(image);
}
