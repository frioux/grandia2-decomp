#include "common.h"
#include "field_msg.h"

extern s32 gScriptVars;

void func_001920E8(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_a0;
    s32 temp_t0;
    u8 *temp_a0_3;
    u8 *temp_v1;
    u8 *temp_v1_2;
    void *temp_a0_2;
    void *temp_a0_4;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_a0 = arg0 & 0xFF;
    temp_t0 = arg1 & 0xFFFF;
    switch (temp_a0) {                              
    case 0:
        temp_v1 = gScriptVars + temp_t0;
        *temp_v1 += arg2;
        return;
    case 1:
        temp_v1_2 = gScriptVars + temp_t0;
        *temp_v1_2 += arg2 >> 8;
        temp_a0_2 = temp_t0 + gScriptVars;
        *(u8 *)((u8 *)(temp_a0_2) + 1) = (u8) (*(u8 *)((u8 *)(temp_a0_2) + 1) + arg2);
        return;
    case 2:
        temp_a0_3 = gScriptVars + temp_t0;
        *temp_a0_3 += arg2 >> 0x18;
        temp_v1_3 = temp_t0 + gScriptVars;
        *(u8 *)((u8 *)(temp_v1_3) + 1) = (u8) (*(u8 *)((u8 *)(temp_v1_3) + 1) + (arg2 >> 0x10));
        temp_a0_4 = temp_t0 + gScriptVars;
        *(u8 *)((u8 *)(temp_a0_4) + 2) = (u8) (*(u8 *)((u8 *)(temp_a0_4) + 2) + (arg2 >> 8));
        temp_v1_4 = temp_t0 + gScriptVars;
        *(u8 *)((u8 *)(temp_v1_4) + 3) = (u8) (*(u8 *)((u8 *)(temp_v1_4) + 3) + arg2);
        return;
    }
}

extern u8 D_00236DFD; /* result of the script's condition */

u8 *MsgReadU16(u8 *p, u16 *value);
u8 *MsgReadU32(u8 *p, u32 *value);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);

/* A script's variable command: a u16 of operation (top 3 bits) and offset,
 * then an operand of `width`'s size. 0 writes, 1 is func_001920E8, the rest
 * compare and are skipped once the condition is false. */
u8 *MsgVarCommand(u8 *p, s8 width) {
    u16 word;
    u16 half;
    u32 value;
    u16 offset;
    u16 op;

    p = MsgReadU16(p, &word);
    op = word >> 13;
    offset = word & 0x1FFF;
    switch (width) {
    case 0:
        value = *p++;
        break;
    case 1:
        p = MsgReadU16(p, &half);
        value = half;
        break;
    case 2:
        p = MsgReadU32(p, &value);
        break;
    }
    switch (op) {
    case 0:
        ScriptVarWrite(width, offset, value);
        break;
    case 1:
        ((void (*)(u8, u16, u32))func_001920E8)(width, offset, value);
        break;
    default:
        if (D_00236DFD == 1) {
            D_00236DFD = ScriptVarCompare(width, offset, value, op - 2);
        }
        break;
    }
    return p;
}
