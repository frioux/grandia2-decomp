#include "common.h"

s32 njVersion(void) {
    return 0x01610000;
}

extern s32 njPrintQueueLength;
extern s8 njPrintQueue[];
extern s8 njPrintPacket[];
extern void vifAddFlusha(void), vifDirectBegin(void), vifDirectEnd(void);
extern s8 *dbgPrintToPacket(s8 *, s8 *, s32, s32, s32);
extern s8 *dbgPacketEnd(s8 *);
extern void vifDirectAddQwords(s8 *, s32);
extern s32 strlen(s8 *);
extern void scePrintf(const char *);
extern char D_003FD1D0[];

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
