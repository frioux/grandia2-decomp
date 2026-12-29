#include "common.h"

extern void BtlResultsStore();
extern void SoundShutdownPrepare();
extern void func_001158B8();
extern void FxHitRelease();
extern void func_00124B20();
extern void func_00125080();
extern void EnvStageRelease();
extern void func_0012C238();
extern void BtlDropModelsRelease();
extern void BtlTargetMenuRelease();
extern void BtlMenuExit();
extern void BtlModelsRelease();
extern void TutorialRelease();
extern void UnitEffectAssetsRelease();
extern u8 D_0016548F;

void BtlExit(void) {
    if (!(D_0016548F & 1)) {
        BtlResultsStore();
    }
    BtlModelsRelease();
    BtlMenuExit();
    EnvStageRelease();
    func_001158B8();
    func_00124B20();
    func_00125080();
    BtlTargetMenuRelease();
    FxHitRelease();
    func_0012C238();
    UnitEffectAssetsRelease();
    BtlDropModelsRelease();
    TutorialRelease();
    SoundShutdownPrepare();
}
