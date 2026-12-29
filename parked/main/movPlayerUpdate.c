/* score 315: the return of the disc status test is laid out out of line. */
#include "common.h"
/* G: 8 */

typedef struct  {
    u8 pad0[0x2C];
    s32 count;
    u8 pad30[0x6C];
    struct  {
        s32 position;
        u8 pad4[0x1C];
    } voices[1];
    u8 padBC[0x24];
    s16 skip;
    s16 stop;
} IopStatus;
typedef struct  {
    u8 pad0[8];
} Info;
extern s32 movPlayStep;
extern s32 movFileSize;
extern Info movFileInfo;
extern s32 movAudioStream;
extern s32 movDataStream;
extern s32 movWithSound;
extern s8 sndMovieStreaming;
extern s32 movAbortRequest;
extern s32 movAudioHeld;
extern s32 movReadLeft;
extern s32 movRemain;
extern s32 movDataSize;
extern IopStatus *sndIopStatus;
extern char movFileName[];
extern u8 movVideoDec[];
extern u8 movReadBuf[];
extern s32 fsDiscStatus(s32);
extern s32 fsFind();
extern s32 fsOpen(char *);
extern s32 fsClose(s32);
extern s32 fsRead(s32, s32);
extern s32 iopCommand(s16, s32, s32, s32);
extern void movInit(void);
extern s32 movReadLoop(u8 *, u8 *);

s32 movPlayerUpdate(void) {
    switch (movPlayStep) {
        case 1:
            movPlayStep++;
            return 2;
        case 2:
            if (fsDiscStatus(0) & 0x21) {
            case 0:
                none:
            return 0;
        }
            movFileSize = fsFind(movFileName, &movFileInfo, 0);
            if (movFileSize < 0) {
            goto none;
        }
            movAudioStream = fsOpen(movFileName);
            if (movAudioStream < 0) {
            goto none;
        }
            movDataStream = fsOpen(movFileName);
            if (movDataStream < 0) {
            fsClose(movAudioStream);
            goto none;
        }
            goto bump;
        case 3:
            if (movWithSound != 0) {
            if (sndIopStatus->skip != 0) {
                movWithSound = -0x40;
            }
            if (sndIopStatus->stop > 0) {
                movWithSound = -0x41;
            }
            if (movWithSound < 0) {
                goto close;
            }
        }
            movPlayStep++;
            return 2;
        case 4:
            if ((movWithSound != 0) && (iopCommand(0x208, 1, 0, 0) == 0)) {
            goto two;
        }
            next:
        movPlayStep++;
            return 2;
        case 5:
            if (fsRead(movAudioStream, movFileSize >> 11) < 0) {
            close:
            fsClose(movAudioStream);
            fsClose(movDataStream);
            return 0;
        }
            sndMovieStreaming = -1;
            if (movWithSound != 0) {
            iopCommand(0x300, movAudioStream, movDataStream, 3);
        } else {
            iopCommand(0x301, movAudioStream, movDataStream, 3);
        }
            bump:
        movPlayStep++;
            return 2;
        case 6:
            if (sndIopStatus->count >= 2) {
            {
                s32 x = sndIopStatus->voices[movDataStream].position;
                movPlayStep++;
                movDataSize = x;
                movAbortRequest = 0;
                movAudioHeld = 0;
                movReadLeft = x;
                movRemain = x;
            }
            movInit();
        }
            two:
        return 2;
        default:
            return movReadLoop(movVideoDec, movReadBuf);
    }
}
