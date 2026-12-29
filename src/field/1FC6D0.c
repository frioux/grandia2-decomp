#include "common.h"

/* a 256 wide image of 16-bit pixels, and the channels of the last read */
extern u16 *D_00247210;
extern s32 D_00247218;
extern s32 D_0024721C;
extern s32 D_00247220;

void FieldImageReadPixel(u8 x, u8 y) {
    u16 pixel = D_00247210[x + (y << 8)];

    D_00247218 = pixel & 0xF800;
    D_0024721C = pixel & 0x7C0;
    D_00247220 = pixel & 0x1F;
}

void FieldImageAddPixel(u8 x, u8 y) {
    u16 pixel = D_00247210[x + (y << 8)];

    D_00247218 += pixel & 0xF800;
    D_0024721C += pixel & 0x7C0;
    D_00247220 += pixel & 0x1F;
}
