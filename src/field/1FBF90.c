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

extern Grid *gFieldTransitionGrid;

f32 OccRandSpread(f32);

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
