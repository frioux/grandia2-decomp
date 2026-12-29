/* User clipping and other calls of the library's caller. */
#include "ninja.h"

extern void scePrintf(const char *format, ...);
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
extern void gdFsExecServer();
extern void pdExecServer();
extern void gsSwapBuffers();
extern void thDrawFrame();
extern s32 thPolygonSortEnabled;
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(void *model, s32 flags);
extern void njCnkStartMotion(void *motion, f32 frame);
extern void thCnkDrawMotionTree(NJS_OBJECT *object, void *shape);

void njUnitRotPortion(void) {
    scePrintf(STR_003FD1A0);
}

void njUnitTransPortion(void) {
    scePrintf(STR_003FD1B8);
}

f32 njUnitVector(NJS_VECTOR *v) {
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

/* the screen, or the rectangle from p[0] to p[1] in tiles of 32 */
void njUserClipping(s32 flag, NJS_POINT2 *p) {
    if (flag == 0) {
        njUserClipLeft = 0;
        njUserClipTop = 0;
        njUserClipRight = 640;
        njUserClipBottom = 480;
    } else {
        njUserClipLeft = p[0].x * 32.0f;
        njUserClipTop = p[0].y * 32.0f;
        njUserClipRight = p[1].x * 32.0f + 31.0f;
        njUserClipBottom = p[1].y * 32.0f + 31.0f;
    }
}

s32 njVersion(void) {
    return 0x01610000;
}

/* draws the queue: for each string, x, y and the characters */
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
            scePrintf(STR_003FD1D0);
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
    scePrintf(STR_003FD1F8);
}

void thSetPolygonSortEnabled(s32 value) {
    thPolygonSortEnabled = value;
}

void njCnkGaMultiDrawModel(void *model) {
    thCnkLightSet(0x18);
    thCnkDrawModel(model, 0);
}

void njCnkGaMultiDrawObject(NJS_OBJECT *object) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(24);
    thCnkDrawMotionTree(object, 0);
}
