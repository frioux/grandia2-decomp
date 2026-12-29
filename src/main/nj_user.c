/* User clipping and other calls of the library's caller. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern char D_003FD1A0[];
extern void scePrintf(const char *format, ...);
extern char D_003FD1B8[];
extern f32 njSqrt(f32);
extern s16 njUserClipLeft, njUserClipRight, njUserClipTop, njUserClipBottom;
extern s32 njPrintQueueLength;
extern s8 njPrintQueue[];
extern s8 njPrintPacket[];
extern void vifAddFlusha(void), vifDirectBegin(void), vifDirectEnd(void);
extern s8 *dbgPrintToPacket(s8 *, s8 *, s32, s32, s32);
extern s8 *dbgPacketEnd(s8 *);
extern void vifDirectAddQwords(s8 *, s32);
extern s32 strlen(s8 *);
extern char D_003FD1D0[];
extern void gdFsExecServer();
extern void pdExecServer();
extern void gsSwapBuffers();
extern void thDrawFrame();
extern char D_003FD1F8[];
extern s32 thPolygonSortEnabled;
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);
extern void njCnkStartMotion(s32, f32);
extern void thCnkDrawMotionTree(s32, s32);

void njUnitRotPortion(void) {
    scePrintf(D_003FD1A0);
}

void njUnitTransPortion(void) {
    scePrintf(D_003FD1B8);
}

f32 njUnitVector(Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 length = njSqrt(x * x + y * y + z * z);
    f32 scale = 1.0f / length;

    v->x = x * scale;
    v->y = y * scale;
    v->z = z * scale;
    return length;
}

void njUserClipping(s32 on, f32 *r) {
    if (on == 0) {
        njUserClipLeft = 0;
        njUserClipTop = 0;
        njUserClipRight = 0x280;
        njUserClipBottom = 0x1E0;
    } else {
        njUserClipLeft = r[0] * 32.0f;
        njUserClipTop = r[1] * 32.0f;
        njUserClipRight = r[2] * 32.0f + 31.0f;
        njUserClipBottom = r[3] * 32.0f + 31.0f;
    }
}

s32 njVersion(void) {
    return 0x01610000;
}

void njPrintFlush(void) {
    s32 i;
    s8 *end = njPrintPacket;
    s32 n;

    i = 0;
    if (njPrintQueueLength != 0) {
        vifAddFlusha();
        vifDirectBegin();
        while (i < njPrintQueueLength) {
            s32 x = njPrintQueue[i++];
            s32 y = njPrintQueue[i++];
            s8 *s = &njPrintQueue[i++];

            end = dbgPrintToPacket(njPrintPacket, s, x, y, 7);
            vifDirectAddQwords(njPrintPacket, (end - njPrintPacket) >> 4);
            i += strlen(s);
        }
        end = dbgPacketEnd(njPrintPacket);
        n = (end - njPrintPacket) >> 4;
        if (n >= 0x100) {
            scePrintf(D_003FD1D0);
        }
        vifDirectAddQwords(njPrintPacket, n);
        vifDirectEnd();
    }
}

void njWaitVSync(void) {
    pdExecServer();
    gdFsExecServer();
    thDrawFrame();
    gsSwapBuffers();
    njPrintQueueLength = 0;
}

void njYawCameraInterest(void) {
    scePrintf(D_003FD1F8);
}

void thSetPolygonSortEnabled(s32 value) {
    thPolygonSortEnabled = value;
}

void njCnkGaMultiDrawModel(s32 arg0) {
    thCnkLightSet(0x18);
    thCnkDrawModel(arg0, 0);
}

void njCnkGaMultiDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(24);
    thCnkDrawMotionTree(a, 0);
}
