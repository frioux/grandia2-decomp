#include "common.h"

typedef struct Point {
    f32 x;
    f32 y;
} Point;

typedef struct Grid {
    Point at[15][20];
    Point from[15][20];
    Point speed[15][20];
} Grid;

extern Grid *D_0023948C;

f32 OccRandSpread(f32);

/* Starts the grid of points that the screen is broken into, one of four ways. */
void func_001FBF90(s32 mode) {
    s32 i, j;

    for (i = 0; i < 15; i++) {
        for (j = 0; j < 20; j++) {
            D_0023948C->at[i][j].x = 0;
            D_0023948C->at[i][j].y = 0;
        }
    }
    switch (mode) {
    case 0:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                D_0023948C->from[i][j].x = 0;
                D_0023948C->from[i][j].y = 0;
                D_0023948C->speed[i][j].x = 0;
                D_0023948C->speed[i][j].y = 0;
            }
        }
        break;
    case 1:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                D_0023948C->speed[i][j].x = OccRandSpread(5.0f) * 2.0f;
                D_0023948C->speed[i][j].y = OccRandSpread(5.0f) * 2.0f;
                D_0023948C->from[i][j].x = D_0023948C->speed[i][j].x;
                D_0023948C->from[i][j].y = D_0023948C->speed[i][j].y;
            }
        }
        break;
    case 2:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                D_0023948C->speed[i][j].x = OccRandSpread(5.0f);
                D_0023948C->speed[i][j].y = OccRandSpread(5.0f) - 3.0f;
                D_0023948C->from[i][j].x = D_0023948C->speed[i][j].x;
                D_0023948C->from[i][j].y = D_0023948C->speed[i][j].y;
            }
        }
        break;
    case 3:
        for (i = 0; i < 15; i++) {
            for (j = 0; j < 20; j++) {
                D_0023948C->from[i][j].x = OccRandSpread(6.0f);
                D_0023948C->from[i][j].y = OccRandSpread(6.0f);
                D_0023948C->speed[i][j].x = OccRandSpread(4.0f);
                D_0023948C->speed[i][j].y = OccRandSpread(4.0f);
            }
        }
        break;
    }
}
