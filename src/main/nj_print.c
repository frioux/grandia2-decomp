/* Matrix stack, debug printing and screen projection. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
} Pt;

typedef struct {
    f32 scale;
    f32 unk4;
    f32 unk8;
    f32 cx;
    f32 cy;
} S;

extern s32 njPolygonCullingMode;
extern void scePrintf(const char *format, ...);
extern f32 *njCurrentMatrix;
extern s32 njMatrixStackDepth;
extern s32 njPrintQueueLength;
extern char njPrintQueue[];
extern s32 strlen(const char *);
extern s32 toupper(s32);
extern char njPrintWork[];
extern void vsprintf(char *, const char *, void *);
extern void sprintf(char *, char *, ...);
extern S njScreen;
extern f32 njAspectX, njAspectY;

void njPolygonCulling(s32 value) {
    njPolygonCullingMode = value;
}

void njPolygonCullingSize(void) {
    scePrintf(STR_003FC9D0);
}

s32 njPopMatrix(s32 arg0) {
    if (njMatrixStackDepth == arg0) {
        return 0;
    }
    njMatrixStackDepth -= arg0;
    njCurrentMatrix -= arg0 * 16;
    return 1;
}

s32 njPopMatrixEx(void) {
    return njPopMatrix(1);
}

void njPrintAdd(s32 pos, const char *str) {
    s32 i;
    s32 len = strlen(str);

    njPrintQueue[njPrintQueueLength++] = pos >> 16;
    njPrintQueue[njPrintQueueLength++] = pos - 1;
    for (i = 0; i < len + 1; i++) {
        njPrintQueue[njPrintQueueLength++] = toupper(*str++);
    }
    if (njPrintQueueLength >= 0x800) {
        scePrintf(STR_003FC9E8);
    }
}

void njPrint(s32 pos, const char *fmt, ...) {
    /* EABI va_start: the six registers left after pos and fmt were saved */
    char *args = (char *)__builtin_next_arg(fmt) - (8 - 2) * 8;

    vsprintf(njPrintWork, fmt, args);
    njPrintAdd(pos, njPrintWork);
}

void njPrintB(s32 a, u32 v, s32 n) {
    s32 i;
    s32 one = 1; /* this and the two equal arms are what give the disc's loop */

    njPrintWork[n] = 0;
    i = 0;
    while (n != 0) {
        if (v & one) {
            njPrintWork[n - one] = '1';
        } else if (one) {
            njPrintWork[n - one] = '0';
        } else {
            njPrintWork[n - one] = '0';
        }
        v >>= one;
        n--;
        if (++i >= 32) {
            break;
        }
    }
    njPrintAdd(a, njPrintWork);
}

void njPrintC(s32 position, char *text) {
    njPrintAdd(position, text);
}

void njPrintColor(void) {
}

void njPrintD(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA08);
    sprintf(njPrintWork, name, arg1);
    njPrintAdd(arg0, njPrintWork);
}

void njPrintF(s32 position, f32 value) {
    sprintf(njPrintWork, STR_003FCA10, value);
    njPrintAdd(position, njPrintWork);
}

void njPrintH(s32 arg0, s32 arg1) {
    char name[32];

    sprintf(name, STR_003FCA18);
    sprintf(njPrintWork, name, arg1);
    njPrintAdd(arg0, njPrintWork);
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

void njProjectScreen(M *m, Vec *in, Pt *out) {
    Vec t;
    f32 w;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    t.x = m->m[0][0] * in->x + m->m[1][0] * in->y + m->m[2][0] * in->z + m->m[3][0];
    t.y = m->m[0][1] * in->x + m->m[1][1] * in->y + m->m[2][1] * in->z + m->m[3][1];
    t.z = m->m[0][2] * in->x + m->m[1][2] * in->y + m->m[2][2] * in->z + m->m[3][2];
    w = 1.0f / t.z;
    out->x = njScreen.scale * t.x * w * njAspectX + njScreen.cx;
    out->y = njScreen.scale * t.y * w * njAspectY + njScreen.cy;
}
