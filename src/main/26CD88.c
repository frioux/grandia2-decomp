#include "common.h"

typedef struct {
    f32 v[7];
} E;
extern s32 thScreenPacketCount;
extern E thScreenPackets[];
extern f32 njAspectX;
extern f32 njAspectY;
extern f32 njCameraScreenX;
extern f32 njCameraScreenY;
extern f32 njScreen[];
extern char D_003FE020[];
extern void scePrintf(const char *);

E *__th_get_pkt_screen_idx(void) {
    E *e = thScreenPackets;
    s32 i;
    E **slot; /* the odd return is needed to match */
    for (i = 0; i < thScreenPacketCount; i++, e++) {
        if (e->v[0] == njAspectX && e->v[1] == njAspectY && e->v[2] == njCameraScreenX && e->v[3] == njCameraScreenY
            && e->v[4] == njScreen[0] && e->v[5] == njScreen[3] && e->v[6] == njScreen[4]) {
            return e;
        }
    }
    if (thScreenPacketCount + 1 >= 0xA) {
        scePrintf(D_003FE020);
        for (;;) {
        }
    }
    i = thScreenPacketCount++;
    e = &thScreenPackets[i];
    e->v[0] = njAspectX;
    e->v[1] = njAspectY;
    e->v[2] = njCameraScreenX;
    e->v[3] = njCameraScreenY;
    e->v[4] = njScreen[0];
    e->v[5] = njScreen[3];
    e->v[6] = njScreen[4];
    return *(slot = &e);
}
