/* Parked: score 788. Two saved registers are swapped and the corner stores are in another order. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00114880;
typedef struct  {
    u8 pad0[0xC];
    u32 width;
    u32 height;
    u8 pad14[0x14];
} Image00114880;
typedef struct  {
    s32 unk0;
    s32 unk4;
    u8 pad8[8];
    s32 unk10;
    s32 unk14;
    Image00114880 image;
    u16 loaded;
    u16 pad42;
} Texture00114880;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Corner00114880;
extern Pad00114880 btlPads[];
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern char D_00167398[];
extern char D_001673A0[];
extern char D_001673B0[];
extern char D_001673C0[];
extern char D_001673D0[];
extern char D_001673E0[];
extern char D_001673F0[];
extern char D_00167400[];

void func_00114880(void) {
    Corner00114880 corner[4];
    Texture00114880 *texture;
    Image00114880 *image;
    if (btlPads[1].pressed & 0x30) {
        btlDebugCursor ^= 1;
    }
    if (btlPads[1].pressed & 0x40) {
        if (btlPads[1].held & 4) {
            btlDebugUnit -= 10;
        } else {
            btlDebugUnit -= 1;
        }
        if (btlDebugUnit < 0) {
            btlDebugUnit = (*(*((u32 **) 0x1020C0))) - 1;
        }
    } else
        if (btlPads[1].pressed & 0x80) {
        if (btlPads[1].held & 4) {
            btlDebugUnit += 10;
        } else {
            btlDebugUnit += 1;
        }
        if (btlDebugUnit >= (*(*((u32 **) 0x1020C0)))) {
            btlDebugUnit = 0;
        }
    }
    texture = *(*((Texture00114880 ***) 0x1020BC)); texture += btlDebugUnit;
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_00167398);
    image = &texture->image;
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_001673A0, btlDebugUnit, *(*((u32 **) 0x1020C0)));
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, D_001673B0, texture->unk0);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, D_001673C0, texture->unk4);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, D_001673D0, texture->unk10);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000D, D_001673E0, image->width);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000E, D_001673F0, image->height);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000F, D_00167400, texture->loaded);
    if (texture->loaded == 0) {
        return;
    }
    corner[0].color = corner[1].color = corner[2].color = corner[3].color = 0xFFFFFFFF;
    corner[0].z = corner[1].z = corner[2].z = corner[3].z = 1.1f;
    corner[0].u = 0.0f; corner[0].v = 0.0f; corner[1].u = 0.0f; corner[1].v = 1.0f; corner[2].u = 1.0f; corner[2].v = 0.0f; corner[3].u = 1.0f; corner[3].v = 1.0f;
    if (btlDebugCursor == 0) {
//{
//P
corner[0].x = 352.0f;
corner[1].x = 352.0f;
corner[0].y = 192.0f;
//E
corner[1].y = (((f32) image->height) * (256.0f / ((f32) image->width))) + 192.0f;
//|
corner[1].x = corner[0].x = 352.0f; corner[0].y = 192.0f; corner[1].y = (((f32) image->height) * (256.0f / ((f32) image->width))) + 192.0f;
//|
corner[0].y = 192.0f; corner[1].x = corner[0].x = 352.0f; corner[1].y = (((f32) image->height) * (256.0f / ((f32) image->width))) + 192.0f;
//}
//P
corner[2].x = 608.0f; 
corner[2].y = 192.0f;
corner[3].x = 608.0f;
//E
corner[3].y = (((f32) image->height) * (256.0f / ((f32) image->width))) + 192.0f;
    } else {
        corner[0].x = 608.0f - ((f32) image->width);
        corner[0].y = 448.0f - ((f32) image->height);
        corner[1].x = 608.0f - ((f32) image->width);
        corner[1].y = 448.0f;
        corner[2].x = 608.0f;
        corner[2].y = 448.0f - ((f32) image->height);
        corner[3].x = 608.0f;
        corner[3].y = 448.0f;
    }
    ((void (*)(Corner00114880 *, s32, s32, s32)) *(s32 *)njDrawTextureSlot)(corner, 4, texture->unk0, 1);
}
