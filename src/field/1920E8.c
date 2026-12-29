#include "common.h"
#include "field_msg.h"

extern u8 *gScriptVars;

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

extern u8 gEvtScnrCondition; /* result of the script's condition */

u8 *EvtScnrReadU16(u8 *p, u16 *value);
u8 *EvtScnrReadU32(u8 *p, u32 *value);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);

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
