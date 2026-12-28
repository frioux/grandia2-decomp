/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 140 */
#include "common.h"

extern s32 D_003F9F88;
extern u8 D_003F9F98[4];

typedef s32 M2C_UNK;
M2C_UNK func_00297228();

s32 func_00296EC8(void) {
    D_003F9F88 = 0;
    func_00297228((M2C_UNK *) D_003F9F98);
    return 0;
}
