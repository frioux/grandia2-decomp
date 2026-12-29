#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Blocks;

extern Blocks gFieldDirWorkAreas;
extern s32 gFieldMemBlock;
extern s32 gFieldMemLeft;
extern s32 gFieldBufferBlock;
extern s32 gCamMatrixStack;
extern s32 gFieldTextureBuffer;
extern s32 gFieldWorkBuffer;
extern s32 gFieldNodeShapeBuffer;

extern s32 FieldHeapAlloc(s32);
extern s32 FrameListsInit(s32);
extern s32 MapWallInit(s32);
extern s32 MapPolyGridMemInit(s32);
extern s32 MapPathInit(s32);
extern void FldTreasureAlloc(void);
extern void FldMoveCmdPoolInit(void);
extern s32 FieldBattleParamsAlloc(void);
extern s32 FieldArenaInit(s32);
extern s32 FieldScratchInit(s32);
extern void FieldReadInit(void);
extern void FieldStaticArenaInit(void);
extern s32 FieldStaticAlloc32(s32);
extern void FieldPartyModelsMemInit(void);
extern s32 FldObjInit(s32);
extern void FldTreasureModelInit(void);
extern s32 PartTexAlloc(s32);
extern s32 FldBgMemInit(s32);

/* lays out the field's memory: each subsystem takes its share of one arena */
void FieldMemLayoutInit(void) {
    s32 next;

    FieldStaticArenaInit();
    next = FieldStaticAlloc32(0x5550);
    gFieldDirWorkAreas.unk0 = next;
    gFieldDirWorkAreas.unk4 = next + 0x2D0;
    gFieldDirWorkAreas.unk8 = next + 0x4790;
    gFieldDirWorkAreas.unkC = next + 0x5290;
    next = FieldHeapAlloc(0x3800);
    gFieldBufferBlock = next;
    gCamMatrixStack = next;
    gFieldTextureBuffer = next + 0x1000;
    gFieldNodeShapeBuffer = next + 0x2000;
    FieldPartyModelsMemInit();
    FldTreasureModelInit();
    FldMoveCmdPoolInit();
    next = FieldHeapAlloc(0x380000);
    gFieldMemBlock = next;
    next = FieldScratchInit(next);
    FieldReadInit();
    next = MapPathInit(next);
    next = FldBgMemInit(next);
    next = MapWallInit(next);
    next = FrameListsInit(next);
    next = MapPolyGridMemInit(next);
    next = FldObjInit(next);
    next = FieldArenaInit(next);
    next = PartTexAlloc(next);
    FldTreasureAlloc();
    FieldBattleParamsAlloc();
    next = (next & 0x1F) ? (next & 0xFFFFFFE0) + 0x20 : next;
    gFieldWorkBuffer = next;
    next += 0x40000;
    gFieldMemLeft = 0x380000 - (next - gFieldMemBlock);
}
