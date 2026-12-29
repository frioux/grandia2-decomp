#include "common.h"
/* G: 8 */

typedef struct {
    s16 busy;
    s16 unk2;
    u32 lba;
    s32 size;
    s32 position;
} FsHandle;

extern FsHandle sndStrmSlots[];
extern s32 iopCommand(s32 command, s32 a, s32 b, s32 c);
extern void iopUpdate(void);
extern void iopDelay(void);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);

s32 fsReadSectors(void *destination, s32 lba, s32 sectors) {
    u8 *out = destination;
    s32 done;
    s32 count;

    sndStrmSlots[0].busy = 1;
    do {
    loop:
        if (iopCommand(0x101, 0, lba, sectors) == 0) {
            iopUpdate();
            iopDelay();
            goto loop;
        }
        done = 0;
    } while (0); /* the block has to be a loop's body to be laid out this way */
    while (done < sectors) {
        iopUpdate();
        iopDelay();
        count = fsAvailable(0, 0);
        if (count > 0) {
            if (fsTransfer(0, out, count) < 0) {
                fsClose(0);
                return done;
            }
            out += count << 11;
            done += count;
        }
    }
    fsClose(0);
    iopUpdate();
    iopDelay();
    return done;
}
