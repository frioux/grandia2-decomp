/* score 320. Same stores and order of effect, the disc materialises the
 * argument in v0 and uses other registers for the four addresses. */
#include "common.h"

extern volatile u32 gMapPolyGrid;
extern u32 gMapPolyGridPoolBase;
extern u32 gMapPolyGridPoolTop;
extern u32 gMapPolyGridPoolEnd;

void func_001DBF30(u32 buf) {
    gMapPolyGridPoolTop = (gMapPolyGridPoolBase = (gMapPolyGrid = buf) + 0x5C00);
    do {
    }
    while (0);
    gMapPolyGridPoolEnd = gMapPolyGridPoolTop + 0x40000;
}
