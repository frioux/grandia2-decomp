#include "common.h"
/* G: 8 */

extern s32 D_00401A1C;
extern s32 D_00401A04;
extern s32 D_00401824;
extern s32 D_00401828;
extern s32 D_0040182C;
extern s32 D_00401858;
extern s32 D_0040185C;
extern s8 sndMovieStreaming;
extern u8 D_003F3750[];
extern void movTerm(void);
extern s32 sceGsSyncPath(s32, s32);
extern void iopUpdate(void);
extern void func_00279E00(void);
extern void FlushCache(s32);
extern s32 iopCommand(s16, s32, s32, s32);
extern s32 fsClose(s32);
extern void func_0027C160(u8 *);
extern s32 fsDiscStatus(s32);
extern void sdPause(s32);

s32 movStop(void) {
    s32 i;

    if (D_00401A1C != -1) {
        if (D_0040182C != 0) {
            movTerm();
        }
        while (sceGsSyncPath(1, 0) != 0) {
        }
        iopUpdate();
        func_00279E00();
        FlushCache(0);
        iopCommand(0x310, 0, 0, 3);
        fsClose(D_00401858);
        fsClose(D_0040185C);
        if (D_00401824 != 0) {
            func_0027C160(D_003F3750);
        }
        do {
            while (sceGsSyncPath(1, 0) != 0) {
            }
            iopUpdate();
            func_00279E00();
        } while ((fsDiscStatus(0) & 0x21) != 0);
        if (D_00401828 != 0) {
            if (D_00401824 != 0) {
                sdPause(0);
            }
            D_00401828 = 0;
        }
        sndMovieStreaming = 0;
        while (sceGsSyncPath(1, 0) != 0) {
        }
        if (D_00401A04 > 0) {
            for (i = 599; i >= 0; i--) {
                iopUpdate();
                func_00279E00();
            }
        }
        return 0;
    }
    return 0;
}
