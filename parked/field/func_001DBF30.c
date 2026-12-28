/* score 320. Same stores and order of effect, the disc materialises the
 * argument in v0 and uses other registers for the four addresses. */
#include "common.h"

extern volatile u32 D_00238ED8;
extern u32 D_00238EDC;
extern u32 D_00238EE4;
extern u32 D_00238EE0;

void func_001DBF30(u32 buf) {
    D_00238EE4 = (D_00238EDC = (D_00238ED8 = buf) + 0x5C00);
    do {
    }
    while (0);
    D_00238EE0 = D_00238EE4 + 0x40000;
}
