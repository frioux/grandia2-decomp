#include "common.h"
/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;
extern void func_00285E30(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void func_00286158(Image *, u8 *);
extern void func_00285B18(s32, s32);
extern Image D_01141510;
extern Image D_01141570;
extern u8 D_003F9680[];
extern u8 D_003F9C80[];
extern s32 D_004018FC;
extern s32 D_00401900;

void func_00290110(void) {
    func_00285E30(&D_01141510, D_004018FC, 2, 0x14, 0, 0, 0x80, 0x18);
    FlushCache(0);
    func_00286158(&D_01141510, D_003F9680);
    func_00285B18(0, 0);
    func_00285E30(&D_01141570, D_00401900, 1, 2, 0, 0, 0x10, 0x10);
    FlushCache(0);
    func_00286158(&D_01141570, D_003F9C80);
    func_00285B18(0, 0);
}
