/* Matrix stack, debug printing and screen projection. */
#include "ninja.h"

/* the print queue: x, y and the string, for each call of njPrintAdd */
#define NJ_PRINT_QUEUE_SIZE 0x800

extern s32 njPolygonCullingMode;
extern void scePrintf(const char *format, ...);
extern s32 njMatrixStackDepth;
extern s32 njPrintQueueLength;
extern char njPrintQueue[];
extern s32 strlen(const char *);
extern s32 toupper(s32);
extern char njPrintWork[];
extern void vsprintf(char *, const char *, void *);
extern void sprintf(char *, const char *, ...);
extern NJS_SCREEN njScreen;
extern f32 njAspectX, njAspectY;

void njPolygonCulling(s32 mode) {
    njPolygonCullingMode = mode;
}

void njPolygonCullingSize(void) {
    scePrintf(STR_003FC9D0);
}

/* 0, and nothing done, if num would empty the stack */
s32 njPopMatrix(s32 num) {
    if (njMatrixStackDepth == num) {
        return 0;
    }
    njMatrixStackDepth -= num;
    njCurrentMatrix -= num * 16;
    return 1;
}

s32 njPopMatrixEx(void) {
    return njPopMatrix(1);
}

/* queues a string for njPrintFlush: loc is the column (high half) and row */
void njPrintAdd(s32 loc, const char *str) {
    s32 i;
    s32 len = strlen(str);

    njPrintQueue[njPrintQueueLength++] = loc >> 16;
    njPrintQueue[njPrintQueueLength++] = loc - 1;
    for (i = 0; i < len + 1; i++) {
        njPrintQueue[njPrintQueueLength++] = toupper(*str++);
    }
    if (njPrintQueueLength >= NJ_PRINT_QUEUE_SIZE) {
        scePrintf(STR_003FC9E8);
    }
}

void njPrint(s32 loc, const char *fmt, ...) {
    /* EABI va_start: the six registers left after loc and fmt were saved */
    char *args = (char *)__builtin_next_arg(fmt) - (8 - 2) * 8;

    vsprintf(njPrintWork, fmt, args);
    njPrintAdd(loc, njPrintWork);
}

void njPrintB(s32 loc, u32 val, s32 fig) {
    s32 i;
    s32 one = 1; /* this and the two equal arms are what give the disc's loop */

    njPrintWork[fig] = 0;
    i = 0;
    while (fig != 0) {
        if (val & one) {
            njPrintWork[fig - one] = '1';
        } else if (one) {
            njPrintWork[fig - one] = '0';
        } else {
            njPrintWork[fig - one] = '0';
        }
        val >>= one;
        fig--;
        if (++i >= 32) {
            break;
        }
    }
    njPrintAdd(loc, njPrintWork);
}

void njPrintC(s32 loc, const char *str) {
    njPrintAdd(loc, str);
}

void njPrintColor(void) {
}

void njPrintD(s32 loc, s32 val, s32 fig) {
    char format[32];

    sprintf(format, STR_003FCA08, fig);
    sprintf(njPrintWork, format, val);
    njPrintAdd(loc, njPrintWork);
}

void njPrintF(s32 loc, f32 val) {
    sprintf(njPrintWork, STR_003FCA10, val);
    njPrintAdd(loc, njPrintWork);
}

void njPrintH(s32 loc, s32 val, s32 fig) {
    char format[32];

    sprintf(format, STR_003FCA18, fig);
    sprintf(njPrintWork, format, val);
    njPrintAdd(loc, njPrintWork);
}

void njPrintPeripheralInfo(void) {
    scePrintf(STR_003FCA20);
}

void njPrintSize(void) {
}

void njProject(void) {
    scePrintf(STR_003FCA38);
}

void njProject2(void) {
    scePrintf(STR_003FCA48);
}

void njProjectScreen(NJS_MATRIX *m, NJS_POINT3 *p3, NJS_POINT2 *p2) {
    f32 *a;
    NJS_VECTOR t;
    f32 w;

    if (m == 0) {
        m = (NJS_MATRIX *)njCurrentMatrix;
    }
    a = (f32 *)m;
    t.x = a[0] * p3->x + a[4] * p3->y + a[8] * p3->z + a[12];
    t.y = a[1] * p3->x + a[5] * p3->y + a[9] * p3->z + a[13];
    t.z = a[2] * p3->x + a[6] * p3->y + a[10] * p3->z + a[14];
    w = 1.0f / t.z;
    p2->x = njScreen.dist * t.x * w * njAspectX + njScreen.cx;
    p2->y = njScreen.dist * t.y * w * njAspectY + njScreen.cy;
}
