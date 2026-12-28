/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 315 */
#pragma nosched
#include "common.h"

void SetVSyncFlag(volatile s32 *, volatile s64 *);

s64 _sceWaitVSyncCsr(void) {
    volatile s32 flag;
    volatile s64 value;

    flag = 0;
    SetVSyncFlag(&flag, &value);
    *(volatile u32 *)0x1000F000 = 4;
    while (!(*(volatile u32 *)0x1000F000 & 4) && flag == 0) {
    }
    *(volatile u32 *)0x1000F000 = 4;
    return value;
}
