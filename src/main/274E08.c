#include "fs.h"
/* G: 8 */

extern IopStatus *sndIopStatus;
extern s16 sndIopWaitSeq;
extern u8 *sndIopCmdBufPtr; /* the command queue */
extern s8 sndIopStringCmdPending; /* the queued batch holds a file name */

extern s32 iopDmaDone(void);
extern s32 iopSendCommands(void);
extern s32 iopStatusReady(void);
extern s32 iopFetchStatus(void);
extern s32 iopCommand(s16 command, s32 a, void *b, s32 c);

void func_00274E08(void) {
}

/* sends what is queued and asks for the IOP's status; called every frame and
   from every wait loop */
void iopUpdate(void) {
    s32 elapsed;

    elapsed = sndIopStatus->count - sndIopWaitSeq;
    if (iopDmaDone() != 0) {
        iopSendCommands();
    }
    if (iopStatusReady() != 0) {
        iopFetchStatus();
    }
    elapsed &= 0xFFFF;
    if (elapsed < 0x2000) {
        sndIopWaitSeq = 0;
    }
}

/* command 0x80: a file name, which travels after the commands themselves */
s32 iopSendName(char *name) {
    u8 *d;
    s32 length = 0;

    d = sndIopCmdBufPtr + 0x180;
    if (sndIopStringCmdPending != 0) {
        return -1;
    }
    /* entering the loop at its test is what matches */
    goto test;
    do {
        *d++ = *name++;
        if (++length >= 0x7F) {
            break;
        }
    test:;
    } while (*name != 0);
    *d = 0;
    if (iopCommand(0x80, 0x180, d, length) == 0) {
        return -2;
    }
    sndIopStringCmdPending = 1;
    return 0;
}
