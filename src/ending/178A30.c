#include "common.h"
#include "slots.h"

extern s32 gArchiveDirectory;
extern s32 D_0017FA6C;
extern s32 D_0017FA70;
extern s32 D_0017FA74;
extern s32 D_0017FA78;
extern s32 D_0017FA7C;
extern s32 D_0017FA80;
extern s32 D_0017FA84;
extern s32 D_0017FA88;
extern s32 D_0017FA8C;
extern s32 D_0017FA90;
extern s32 gEndingTextureBuffer;
extern u8 endingTexList[];
extern s32 gEndingWorkBuffer;
extern s32 D_00182864;
extern u8 D_00182F00[];

void TextFree(s32);
s32 EndingGdFsChangeDirRetry(u8 *);
void SoundManagerFree(void);
void EndingHeapFree(s32);

void EndingShutdown(void) {
    njSetVSyncFunction(0);
    (*((void (**)(u8 *)) njReleaseTextureSlot))(endingTexList);
    EndingHeapFree(gEndingWorkBuffer);
    EndingHeapFree(gEndingTextureBuffer);
    EndingHeapFree(gArchiveDirectory);
    EndingHeapFree(D_00182864);
    func_00258FB8();
    IpPanelUpdate();
    TextFree(1);
    SoundManagerFree();
    EndingGdFsChangeDirRetry(D_00182F00);
    syMallocStat(&D_0017FA80, &D_0017FA84);
    D_0017FA88 = njCalcTexture(0);
    D_0017FA90 = njCalcTexture(2);
    D_0017FA8C = njCalcTexture(1);
    if (((((D_0017FA80 != D_0017FA6C) || (D_0017FA84 != D_0017FA70)) || (D_0017FA88 != D_0017FA74)) || (D_0017FA90 != D_0017FA7C)) || (D_0017FA8C != D_0017FA78)) {
        for (;;) {
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20003, STR_00182F08, D_0017FA6C, D_0017FA80);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20004, STR_00182F28, D_0017FA70, D_0017FA84);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20005, STR_00182F48, D_0017FA74, D_0017FA88);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20006, STR_00182F68, D_0017FA7C, D_0017FA90);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20007, STR_00182F88, D_0017FA78, D_0017FA8C);
            vmsLcdUpdateBoot();
            njWaitVSync();
        }
    }
}
