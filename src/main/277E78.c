#include "common.h"

extern u8 D_00F75E80[], D_003F3680[], D_003F3698[], D_003F3750[];
extern s32 D_0040183C, D_00401840;
extern void readBufDelete(void *), voBufDelete(void *), videoDecDelete(void *), func_0027C1B8(void *);
extern void TerminateThread(s32), DeleteThread(s32);
/* G: 8 */

void movTerm(void) {
    readBufDelete(D_00F75E80);
    voBufDelete(D_003F3680);
    TerminateThread(D_0040183C);
    DeleteThread(D_0040183C);
    TerminateThread(D_00401840);
    DeleteThread(D_00401840);
    videoDecDelete(D_003F3698);
    func_0027C1B8(D_003F3750);
}
