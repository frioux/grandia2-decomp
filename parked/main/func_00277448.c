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
extern s32 D_00401838;
extern s32 D_00401848;
extern Info D_00401850;
extern s32 D_00401858;
extern s32 D_0040185C;
extern s32 D_00401824;
extern s8 sndMovieStreaming;
extern s32 D_0040186C;
extern s32 D_00401828;
extern s32 D_00401A04;
extern s32 D_00401A08;
extern s32 D_00401A2C;
extern IopStatus *sndIopStatus;
extern char D_011406C0[];
extern u8 movVideoDec[];
extern u8 D_00F75E80[];
extern s32 fsDiscStatus(s32);
extern s32 fsFind();
extern s32 fsOpen(char *);
extern s32 fsClose(s32);
extern s32 fsRead(s32, s32);
extern s32 iopCommand(s16, s32, s32, s32);
extern void movInit(void);
extern s32 func_00277798(u8 *, u8 *);

s32 func_00277448(void) {
    switch (D_00401838) {
        case 1:
            D_00401838++;
            return 2;
        case 2:
            if (fsDiscStatus(0) & 0x21) {
            case 0:
                none:
            return 0;
        }
            D_00401848 = fsFind(D_011406C0, &D_00401850, 0);
            if (D_00401848 < 0) {
            goto none;
        }
            D_00401858 = fsOpen(D_011406C0);
            if (D_00401858 < 0) {
            goto none;
        }
            D_0040185C = fsOpen(D_011406C0);
            if (D_0040185C < 0) {
            fsClose(D_00401858);
            goto none;
        }
            goto bump;
        case 3:
            if (D_00401824 != 0) {
            if (sndIopStatus->skip != 0) {
                D_00401824 = -0x40;
            }
            if (sndIopStatus->stop > 0) {
                D_00401824 = -0x41;
            }
            if (D_00401824 < 0) {
                goto close;
            }
        }
            D_00401838++;
            return 2;
        case 4:
            if ((D_00401824 != 0) && (iopCommand(0x208, 1, 0, 0) == 0)) {
            goto two;
        }
            next:
        D_00401838++;
            return 2;
        case 5:
            if (fsRead(D_00401858, D_00401848 >> 11) < 0) {
            close:
            fsClose(D_00401858);
            fsClose(D_0040185C);
            return 0;
        }
            sndMovieStreaming = -1;
            if (D_00401824 != 0) {
            iopCommand(0x300, D_00401858, D_0040185C, 3);
        } else {
            iopCommand(0x301, D_00401858, D_0040185C, 3);
        }
            bump:
        D_00401838++;
            return 2;
        case 6:
            if (sndIopStatus->count >= 2) {
            {
                s32 x = sndIopStatus->voices[D_0040185C].position;
                D_00401838++;
                D_00401A2C = x;
                D_0040186C = 0;
                D_00401828 = 0;
                D_00401A04 = x;
                D_00401A08 = x;
            }
            movInit();
        }
            two:
        return 2;
        default:
            return func_00277798(movVideoDec, D_00F75E80);
    }
}
