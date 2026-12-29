/* score 430: where the address of the second buffer is formed around the loop. */
#include "common.h"

extern s32 njPrintQueueLength;
extern s8 njPrintQueue[];
extern s8 D_0040C250[];
extern void vifAddFlusha(void), vifDirectBegin(void), vifDirectEnd(void);
extern s8 *dbgPrintToPacket(s8 *, s8 *, s32, s32, s32);
extern s8 *dbgPacketEnd(s8 *);
extern void vifDirectAddQwords(s8 *, s32);
extern s32 strlen(s8 *);
extern void scePrintf(const char *);
extern char D_003FD1D0[];

void njPrintFlush(void) {
    s32 i;
    s8 *end;
    s32 n;

    i = 0;
    if (njPrintQueueLength != 0) {
        vifAddFlusha();
        vifDirectBegin();
        while (i < njPrintQueueLength) {
            s32 x = njPrintQueue[i++];
            s32 y = njPrintQueue[i++];
            s8 *s = &njPrintQueue[i++];

            end = dbgPrintToPacket(D_0040C250, s, x, y, 7);
            vifDirectAddQwords(D_0040C250, (end - D_0040C250) >> 4);
            i += strlen(s);
        }
        end = dbgPacketEnd(D_0040C250);
        n = (end - D_0040C250) >> 4;
        if (n >= 0x100) {
            scePrintf(D_003FD1D0);
        }
        vifDirectAddQwords(D_0040C250, n);
        vifDirectEnd();
    }
}

