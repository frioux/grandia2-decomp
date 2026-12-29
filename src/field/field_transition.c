/* The screen transition into a battle: a grid cut from the picture. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    Point at[15][20];
    Point from[15][20];
    Point speed[15][20];
} Grid;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;

extern Grid *gFieldTransitionGrid;
f32 OccRandSpread(f32);
extern Vertex *gFieldWorkBuffer;
extern u8 gFieldTransitionTexList[];
/* a 256 wide image of 16-bit pixels, and the channels of the last read */
extern u16 *gFieldImagePixels;
extern u8 gFieldTransitionTexInfo[];
extern s32 gFieldImageRed;
extern s32 gFieldImageGreen;
extern s32 gFieldImageBlue;

/* Starts the grid of points that the screen is broken into, one of four ways. */
void FieldTransitionGridInit(s32 mode) {
    s32 i, j;

    for (i = 0; i < 15; i++) {
        for (j = 0; j < 20; j++) {
            gFieldTransitionGrid->at[i][j].x = 0;
            gFieldTransitionGrid->at[i][j].y = 0;
        }
    }
    switch (mode) {
    case 0:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->from[i][j].x = 0;
                gFieldTransitionGrid->from[i][j].y = 0;
                gFieldTransitionGrid->speed[i][j].x = 0;
                gFieldTransitionGrid->speed[i][j].y = 0;
            }
        }
        break;
    case 1:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->speed[i][j].x = OccRandSpread(5.0f) * 2.0f;
                gFieldTransitionGrid->speed[i][j].y = OccRandSpread(5.0f) * 2.0f;
                gFieldTransitionGrid->from[i][j].x = gFieldTransitionGrid->speed[i][j].x;
                gFieldTransitionGrid->from[i][j].y = gFieldTransitionGrid->speed[i][j].y;
            }
        }
        break;
    case 2:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->speed[i][j].x = OccRandSpread(5.0f);
                gFieldTransitionGrid->speed[i][j].y = OccRandSpread(5.0f) - 3.0f;
                gFieldTransitionGrid->from[i][j].x = gFieldTransitionGrid->speed[i][j].x;
                gFieldTransitionGrid->from[i][j].y = gFieldTransitionGrid->speed[i][j].y;
            }
        }
        break;
    case 3:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->from[i][j].x = OccRandSpread(6.0f);
                gFieldTransitionGrid->from[i][j].y = OccRandSpread(6.0f);
                gFieldTransitionGrid->speed[i][j].x = OccRandSpread(4.0f);
                gFieldTransitionGrid->speed[i][j].y = OccRandSpread(4.0f);
            }
        }
        break;
    }
}

/* Moves and draws the grid of points that the screen is broken into. */
void FieldTransitionGridDraw(s32 mode) {
    Vertex q[4];
    Vertex *full;
    s32 i, j;

    switch (mode) {
    case 0:
        break;
    case 1:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->at[i][j].x += gFieldTransitionGrid->from[i][j].x;
                gFieldTransitionGrid->at[i][j].y += gFieldTransitionGrid->from[i][j].y;
            }
        }
        break;
    case 2:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->at[i][j].x += gFieldTransitionGrid->from[i][j].x;
                gFieldTransitionGrid->at[i][j].y += gFieldTransitionGrid->from[i][j].y;
                gFieldTransitionGrid->from[i][j].x += gFieldTransitionGrid->speed[i][j].x;
                gFieldTransitionGrid->from[i][j].y += gFieldTransitionGrid->speed[i][j].y;
                gFieldTransitionGrid->speed[i][j].y += 0.8f;
            }
        }
        break;
    case 3:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                gFieldTransitionGrid->at[i][j].x += gFieldTransitionGrid->from[i][j].x;
                gFieldTransitionGrid->at[i][j].y += gFieldTransitionGrid->from[i][j].y;
                gFieldTransitionGrid->from[i][j].x += gFieldTransitionGrid->speed[i][j].x;
                gFieldTransitionGrid->from[i][j].y += gFieldTransitionGrid->speed[i][j].y;
            }
        }
        break;
    }
    (*(void (**)(u8 *))njSetTextureSlot)(gFieldTransitionTexList);
    (*(void (**)(s32, u16 *, s32, u8 *))func_0025B508Slot)(0x2010, gFieldImagePixels, 0x40000000, gFieldTransitionTexInfo);
    if (mode == 0) {
        full = gFieldWorkBuffer;
        full[0].x = 0;
        full[0].y = 0;
        full[0].z = 0.5f;
        full[0].u = 0;
        full[0].v = 0;
        full[0].color = 0xFFFFFFFF;
        full[1].x = 0;
        full[1].y = 480.0f;
        full[1].z = 0.5f;
        full[1].u = 0;
        full[1].v = 1.0f;
        full[1].color = 0xFFFFFFFF;
        full[2].x = 640.0f;
        full[2].y = 0;
        full[2].z = 0.5f;
        full[2].u = 1.0f;
        full[2].v = 0;
        full[2].color = 0xFFFFFFFF;
        full[3].x = 640.0f;
        full[3].y = 480.0f;
        full[3].z = 0.5f;
        full[3].u = 1.0f;
        full[3].v = 1.0f;
        full[3].color = 0xFFFFFFFF;
    } else {
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                f32 u0 = j * 0.05f;
                f32 v0 = i * (1.0f / 15.0f);
                f32 u1 = (j + 1) * 0.05f;
                f32 v1 = (i + 1) * (1.0f / 15.0f);
                q[0].x = (f32)(j * 32) + gFieldTransitionGrid->at[i][j].x;
                q[0].y = (f32)(i * 32) + gFieldTransitionGrid->at[i][j].y;
                q[0].z = 0.5f;
                q[0].u = u0;
                q[0].v = v0;
                q[0].color = 0xFFFFFFFF;
                q[1].x = (f32)(j * 32) + gFieldTransitionGrid->at[i][j].x;
                q[1].y = (f32)(i * 32) + 32.0f + gFieldTransitionGrid->at[i][j].y;
                q[1].z = 0.5f;
                q[1].u = u0;
                q[1].v = v1;
                q[1].color = 0xFFFFFFFF;
                q[2].x = (f32)(j * 32) + 32.0f + gFieldTransitionGrid->at[i][j].x;
                q[2].y = (f32)(i * 32) + gFieldTransitionGrid->at[i][j].y;
                q[2].z = 0.5f;
                q[2].u = u1;
                q[2].v = v0;
                q[2].color = 0xFFFFFFFF;
                q[3].x = (f32)(j * 32) + 32.0f + gFieldTransitionGrid->at[i][j].x;
                q[3].y = (f32)(i * 32) + 32.0f + gFieldTransitionGrid->at[i][j].y;
                q[3].z = 0.5f;
                q[3].u = u1;
                q[3].v = v1;
                q[3].color = 0xFFFFFFFF;
            }
        }
    }
}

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

u16 FieldImagePixel(s32 arg0, s32 arg1) {
    s16 *temp_new;
    temp_new = (u8 *) ((((arg0 & 0xFF) + ((arg1 & 0xFF) << 8)) * 2) + (s32)gFieldImagePixels);
    return *temp_new;
}
