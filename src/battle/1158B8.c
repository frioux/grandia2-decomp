#include "common.h"
#include "slots.h"

void func_001158B8(void) {
}

typedef struct  {
    u8 data[0x30];
} Image001158C0;
typedef struct  {
    Image001158C0 *image;
    s32 unk4;
} Texture001158C0;
extern u8 D_16CBD8[];
extern Texture001158C0 D_16CBE8;
extern s32 D_0016CBD0;
extern s32 *D_0016CBD4;
extern s32 *func_0010F410(s32);

void func_001158C0(s32 mode) {
    Image001158C0 image;
    s32 *buffer;
    buffer = ((s32 *(*)(s32)) *(s32 *)memAllocSlot)(0x100000);
    *buffer = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)njSetTextureInfoSlot)(&image, buffer, 0x901, 0x400, 0x200);
    ((s32 (*)(void *, void *, s32, s32)) *(s32 *)njSetTextureNameSlot)(D_16CBD8, &image, 0xFF, 0x40800000);
    D_16CBE8.image = (Image001158C0 *) D_16CBD8;
    D_16CBE8.unk4 = 1;
    ((s32 (*)(Texture001158C0 *)) *(s32 *)njLoadTextureSlot)(&D_16CBE8);
    ((void (*)(s32 *)) *(s32 *)memFreeSlot)(buffer);
    D_0016CBD0 = mode;
    if (mode == 1) {
        D_0016CBD4 = func_0010F410(8);
        *D_0016CBD4 = 0;
    }
}
