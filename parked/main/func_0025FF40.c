/* permuter best, score 80 (it may carry permuter constructs). Earlier note:
 score 130: order of the statements and one register; see the variants 
*/
#include "common.h"

extern u64 D_0040FC00[];

void func_0025FF40(u8 r, u8 g, u8 b, u8 a) {
    u8 new_var;
    u64 c = (((((u64) r) | (((u64) g) << 8)) | (((u64) b) << 16)) | (((u64) a) << 24)) | ((((u64) 0xFE00) << 14) << 32);
    new_var = a;
    D_0040FC00[30] = (unsigned long) c;
    if (new_var) {
        D_0040FC00[-128] = c;
        D_0040FC00[30] = c;
    } else {
        D_0040FC00[-128] = c;
    }
}
