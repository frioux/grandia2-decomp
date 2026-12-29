/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void printf(s32 *);
extern s32 D_003FEA90;

s32 sceDmaCallback(void) {
    printf(&D_003FEA90);
    return 0;
}
