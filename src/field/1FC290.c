#include "common.h"
#include "slots.h"

typedef struct Point {
    f32 x;
    f32 y;
} Point;

typedef struct Grid {
    Point at[15][20];
    Point from[15][20];
    Point speed[15][20];
} Grid;

typedef struct Vertex {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;

extern Grid *gFieldTransitionGrid;
extern Vertex *gFieldWorkBuffer;
extern u8 gFieldTransitionTexList[];
extern s32 gFieldImagePixels;
extern u8 D_00239460[];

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
    (*(void (**)(s32, s32, s32, u8 *))func_0025B508Slot)(0x2010, gFieldImagePixels, 0x40000000, D_00239460);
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
