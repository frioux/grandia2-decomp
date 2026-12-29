/* The field's characters and enemies. */
#ifndef FIELD_CHR_H
#define FIELD_CHR_H

#include "common.h"

typedef struct ChrFaceAnim {
    u8 face;
    u8 mode;
    u16 blinkStep;
    u16 blinkTimer;
    u16 stepTimer;
    s32 *faces;
} ChrFaceAnim;

typedef struct ChrMotTable {
    s32 count;
    s32 slots[63];
} ChrMotTable;

typedef struct FldCharDef {
    s32 kind;
    u16 seInterval;
    s16 seIntervalRand;
    s16 se;
    s16 alertSe;
    u8 cost;
    u8 padD[7];
    u8 unk14;
    u8 unk15;
    u8 pad16[2];
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} FldCharDef;

typedef struct FldEncSlot {
    u16 defNo;
    u16 kind;
    u8 count;
    u8 level;
} FldEncSlot;

typedef struct FldEncGroup {
    u8 cost;
    u8 count;
    FldEncSlot slots[4];
} FldEncGroup;

typedef struct ChrEnemyWork {
    FldEncGroup *group;
    FldCharDef *charDef;
    s16 unk8;
    s16 range;
    s16 fov;
    s16 unkE;
    s16 flagId;
    s16 seTimer;
    u8 pad14[8];
    u16 flags;
    u8 pad1E[0x22];
} ChrEnemyWork;

typedef struct FldHpGauge {
    u8 flag;
    u8 pad1[3];
    f32 animT;
    s32 shown;
    s32 cur;
    s32 max;
} FldHpGauge;

typedef struct ChrLook {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} ChrLook;

typedef struct FldPath {
    s16 id;
    s16 nodeStart;
    s16 nodeCount;
    s16 eventStart;
    s16 eventCount;
    u8 padA[2];
} FldPath;

#endif
