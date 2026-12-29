#include "common.h"

/* a 256 wide image of 16-bit pixels, and the channels of the last read */
extern u16 *gFieldImagePixels;
extern s32 gFieldImageRed;
extern s32 gFieldImageGreen;
extern s32 gFieldImageBlue;

void FieldImageReadPixel(u8 x, u8 y) {
    u16 pixel = gFieldImagePixels[x + (y << 8)];

    gFieldImageRed = pixel & 0xF800;
    gFieldImageGreen = pixel & 0x7C0;
    gFieldImageBlue = pixel & 0x1F;
}

void FieldImageAddPixel(u8 x, u8 y) {
    u16 pixel = gFieldImagePixels[x + (y << 8)];

    gFieldImageRed += pixel & 0xF800;
    gFieldImageGreen += pixel & 0x7C0;
    gFieldImageBlue += pixel & 0x1F;
}
