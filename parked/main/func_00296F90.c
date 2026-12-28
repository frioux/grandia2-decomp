/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 245 */
#include "common.h"

extern s32 D_003F9F88;
extern u8 D_003F9F98[4];

typedef s32 M2C_UNK;
M2C_UNK func_00297228(M2C_UNK *, M2C_UNK, M2C_UNK);
s32 func_00296F90(void) {
    D_003F9F88 = 0;
    func_00297228((M2C_UNK *)D_003F9F98, 0, 4);
    return 0;
}
