/* score 1834 - same size, register allocation and instruction order differ */
#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[8];
    s32 unk10;
    f32 unk14;
} S249860;

typedef struct {
    u8 pad0[0x24];
    void *obj;
} S249868;

typedef struct {
    u8 pad0[0xC];
    void *obj;
} S24986C;

extern S249860 *D_00249860;
extern S249860 *D_00249864;
extern S249868 *D_00249868;
extern S24986C *D_0024986C;
extern f32 D_00249814;
extern f32 D_00249818;
extern s16 D_00249826;
extern s16 D_00249828;
extern s16 D_0024981C;
extern s16 D_0024981E;
extern s16 D_00249820;
extern s16 D_00249822;
extern s16 D_0023B384;
extern s16 D_0023B386;
extern s16 D_0023B388;
extern s16 D_0023B38A;
extern s16 D_0023B38C;
extern s16 D_0023B394;
extern s32 D_0023B390;
extern void ChrObjSetMotionFrameMiniGame(void *, f32);
extern s32 SndAlloc(s32);

void func_0022D960(void) {
    D_00249814 = 0.0f;
    D_00249818 = 6.0f;
    D_00249860->unk0 = 65535.0f;
    D_00249860->unk14 = 0.0f;
    D_00249860->unk4 = 0.0f;
    D_00249860->unk10 = 0;
    D_0023B384 = 0;
    D_0023B386 = 0;
    D_0023B388 = 0;
    D_0023B38A = 0;
    D_0023B38C = 0;
    D_00249826 = 0;
    D_00249828 = 0;
    D_0023B394 = 0;
    D_0024981C = 0;
    D_0024981E = 0;
    D_00249820 = 0;
    D_00249822 = 0;
    ChrObjSetMotionFrameMiniGame(D_00249868->obj, D_00249814);
    D_00249864->unk0 = 65535.0f;
    D_00249864->unk14 = D_00249814;
    D_00249864->unk4 = D_00249814;
    D_00249864->unk10 = 0;
    ChrObjSetMotionFrameMiniGame(D_0024986C->obj, D_00249814);
    D_0023B390 = SndAlloc(0x6C2);
}
