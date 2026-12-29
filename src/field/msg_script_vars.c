/*
 * The script operations on variables, event flags, items and money.
 */
#include "common.h"
#include "field_save.h"

extern u8 *gScriptVars;
extern u8 gEvtScnrCondition; /* result of the script's condition */

void ScriptVarWrite(u8 width, u16 offset, u32 value);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);

u8 *EvtScnrReadU16(u8 *p, u16 *value);
u8 *EvtScnrReadU32(u8 *p, u32 *value);
s32 EvtScnrFlagGet(u16 flag); /* reads one */

void ScriptVarAdd(u8 width, u16 offset, u32 value) {
    switch (width) {
    case 0:
        gScriptVars[offset] += value;
        return;
    case 1:
        gScriptVars[offset] += value >> 8;
        gScriptVars[offset + 1] += value;
        return;
    case 2:
        gScriptVars[offset] += value >> 24;
        gScriptVars[offset + 1] += value >> 16;
        gScriptVars[offset + 2] += value >> 8;
        gScriptVars[offset + 3] += value;
        return;
    }
}

/* A script's variable command: a u16 of operation (top 3 bits) and offset,
 * then an operand of `width`'s size. 0 writes, 1 is ScriptVarAdd, the rest
 * compare and are skipped once the condition is false. */
u8 *EvtScnrOpVar(u8 *p, s8 width) {
    u16 word;
    u16 half;
    u32 value;
    u16 offset;
    u16 op;

    p = EvtScnrReadU16(p, &word);
    op = word >> 13;
    offset = word & 0x1FFF;
    switch (width) {
    case 0:
        value = *p++;
        break;
    case 1:
        p = EvtScnrReadU16(p, &half);
        value = half;
        break;
    case 2:
        p = EvtScnrReadU32(p, &value);
        break;
    }
    switch (op) {
    case 0:
        ScriptVarWrite(width, offset, value);
        break;
    case 1:
        ScriptVarAdd(width, offset, value);
        break;
    default:
        if (gEvtScnrCondition == 1) {
            gEvtScnrCondition = ScriptVarCompare(width, offset, value, op - 2);
        }
        break;
    }
    return p;
}

void EvtScnrFlagSet(u16 flag, s32 value) {
    u32 byte = flag >> 3;
    s32 shift = ~flag & 7;

    gScriptVars[byte] &= ~(1 << shift);
    gScriptVars[byte] |= (value & 1) << shift;
}

/* a flag of the script variables, the first bit of a byte the highest */
s32 EvtScnrFlagGet(u16 flag) {
    return (gScriptVars[flag >> 3] >> (~flag & 7)) & 1;
}

/* Sets one of the save data's own flags, SaveFlagTest's. */
void SaveFlagWrite(s16 flag, s32 value) {
    gSaveData->saveFlags[flag / 8] &= ~(1 << (~flag & 7));
    gSaveData->saveFlags[flag / 8] |= (value & 1) << (~flag & 7);
}

s32 SaveFlagTest(u16 flag) {
    return (gSaveData->saveFlags[flag >> 3] >> (~flag & 7)) & 1;
}

/* Script code 0x0B: clears, sets or tests a game flag. */
u8 *EvtScnrOpFlag(u8 *p) {
    u16 operand;
    s32 flag;
    u32 op;

    p = EvtScnrReadU16(p, &operand);
    op = operand;
    flag = op & 0x1FFF;
    op >>= 13;
    switch (op) {
    case 0:
        EvtScnrFlagSet(flag, 0);
        break;
    case 1:
        EvtScnrFlagSet(flag, 1);
        break;
    case 2: /* condition and not flag */
        if (gEvtScnrCondition == 1) {
            if (EvtScnrFlagGet(flag)) {
                gEvtScnrCondition = 0;
            } else {
                gEvtScnrCondition = 1;
            }
        }
        break;
    case 3: /* condition and flag */
        if (gEvtScnrCondition == 1) {
            if (EvtScnrFlagGet(flag)) {
                gEvtScnrCondition = 1;
            } else {
                gEvtScnrCondition = 0;
            }
        }
        break;
    case 4:
        EvtScnrFlagGet(flag);
        break;
    }
    return p;
}

/* Variable 0x120 = whether the party has item `index`. */
void SaveItemTest(s16 index) {
    if (gSaveData->itemCount[index]) {
        ScriptVarWrite(2, 0x120, 1);
    } else {
        ScriptVarWrite(2, 0x120, 0);
    }
}

void SaveItemAdd(s16 index) {
    s8 *count = gSaveData->itemCount;

    if (count[index] < 99) {
        count[index]++;
    }
}

void SaveItemRemove(s16 index) {
    s8 *count = gSaveData->itemCount;

    if (count[index]) {
        count[index]--;
    }
}

/* Variable 0x120 = the party's gold. */
void SaveGoldToVar(void) {
    ScriptVarWrite(2, 0x120, gSaveData->gold);
}

/* adds to and takes from the party's gold */
void SaveGoldAdd(s32 amount) {
    gSaveData->gold += amount;
}

void SaveGoldSub(s32 amount) {
    gSaveData->gold -= amount;
}

/* Reads a little-endian operand of a script or text code. */
u8 *EvtScnrReadU16(u8 *p, u16 *value) {
    *value = *p++;
    *value += *p++ << 8;
    return p;
}

u8 *EvtScnrReadU32(u8 *p, u32 *value) {
    *value = *p++;
    *value |= *p++ << 8;
    *value |= *p++ << 16;
    *value |= *p++ << 24;
    return p;
}
