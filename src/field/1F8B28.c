#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Blocks;

extern Blocks D_00239400;
extern s32 D_00239410;
extern s32 D_00239414;
extern s32 D_00239418;
extern s32 D_0023941C;
extern s32 D_00239420;
extern s32 gFieldWorkBuffer;
extern s32 D_0023AF68;

extern s32 FieldHeapAlloc(s32);
extern s32 FrameListsInit(s32);
extern s32 MapWallInit(s32);
extern s32 func_001DBF30(s32);
extern s32 MapPathInit(s32);
extern void FldTreasureAlloc(void);
extern void FldMoveCmdPoolInit(void);
extern s32 FieldBattleParamsAlloc(void);
extern s32 FieldArenaInit(s32);
extern s32 FieldScratchInit(s32);
extern void FieldReadInit(void);
extern void func_00208A78(void);
extern s32 FieldStaticAlloc32(s32);
extern void func_0020B870(void);
extern s32 FldObjInit(s32);
extern void func_0020E700(void);
extern s32 PartTexAlloc(s32);
extern s32 func_0021F500(s32);

/* lays out the field's memory: each subsystem takes its share of one arena */
void func_001F8B28(void) {
    s32 next;

    func_00208A78();
    next = FieldStaticAlloc32(0x5550);
    D_00239400.unk0 = next;
    D_00239400.unk4 = next + 0x2D0;
    D_00239400.unk8 = next + 0x4790;
    D_00239400.unkC = next + 0x5290;
    next = FieldHeapAlloc(0x3800);
    D_00239418 = next;
    D_0023941C = next;
    D_00239420 = next + 0x1000;
    D_0023AF68 = next + 0x2000;
    func_0020B870();
    func_0020E700();
    FldMoveCmdPoolInit();
    next = FieldHeapAlloc(0x380000);
    D_00239410 = next;
    next = FieldScratchInit(next);
    FieldReadInit();
    next = MapPathInit(next);
    next = func_0021F500(next);
    next = MapWallInit(next);
    next = FrameListsInit(next);
    next = func_001DBF30(next);
    next = FldObjInit(next);
    next = FieldArenaInit(next);
    next = PartTexAlloc(next);
    FldTreasureAlloc();
    FieldBattleParamsAlloc();
    next = (next & 0x1F) ? (next & 0xFFFFFFE0) + 0x20 : next;
    gFieldWorkBuffer = next;
    next += 0x40000;
    D_00239414 = 0x380000 - (next - D_00239410);
}
