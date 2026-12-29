#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x1E0];
    s32 result;
} Unk00161804;

extern s32 btlStartMode;
extern Unk00161804 *btlHandoff;
extern s32 btlAbortStatus;
extern char D_00166200[];
extern s32 D_16C300;
extern s32 D_16C304;
extern s32 D_0016C308;
extern s32 D_0016C30C;
extern void func_0015FE40(void);
extern void BtlSystemInit(void);
extern s32 BtlMainLoop(void);
extern void BtlFreeMemory(void);

#define SWAP ((s32 (**)(s32))njCalcTextureSlot)

s32 BtlMain(s32 mode, Unk00161804 *arg) {
    s32 width;
    s32 height;
    func_0015FE40();
    ((void (*)(char *)) *(s32 *)scePrintfSlot)(D_00166200);
    btlStartMode = mode;
    btlHandoff = arg;
    if (mode == 1) {
        arg->result = 0;
        ((void (*)(s32 *, s32 *)) *(s32 *)syMallocStatSlot)(&D_16C300, &D_16C304);
        D_0016C308 = njCalcTexture(0);
        D_0016C30C = njCalcTexture(1);
    }
    BtlSystemInit();
    if (btlAbortStatus >= 0) {
        while (BtlMainLoop() >= 0) {
            ((void (*)(void)) *(s32 *)vmsLcdUpdateBootSlot)();
            ((void (*)(void)) *(s32 *)njWaitVSyncSlot)();
        }
    }
    BtlFreeMemory();
    if ((btlStartMode == 1) && (btlHandoff->result < 2)) {
        ((void (*)(s32 *, s32 *)) *(s32 *)syMallocStatSlot)(&width, &height);
        njCalcTexture(0);
        njCalcTexture(1);
        width += 0xFFDFFFE0;
        height += 0xFFDFFFE0;
    }
    return 3;
}
