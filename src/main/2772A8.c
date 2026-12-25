#include "common.h"

extern void func_00279DE0(s32 *);
extern s32 D_003F3680[];
extern volatile s32 D_0040180C;
extern volatile s32 D_00401804;
extern volatile s32 D_00401808;
extern volatile s32 D_00401818;
/* G: 8 */

s32 func_002772A8(void) {
    if (D_0040180C != 0) {
        func_00279DE0(&D_003F3680[0]);
        D_0040180C = 0;
    }
    return 0;
}

s32 func_002772D8(void) {
    return D_0040180C;
}

void func_002772E8(void) {
    D_00401804 = 1;
    D_00401808 = 0;
    D_00401818 = 0;
}
