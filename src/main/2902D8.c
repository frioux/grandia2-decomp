#include "common.h"

extern s32 D_004018FC;
extern s32 D_00401900;
extern void func_00290110(void);
/* G: 8 */

void func_002902D8(s32 a, s32 b) {
    D_004018FC = a;
    D_00401900 = b;
    func_00290110();
}
