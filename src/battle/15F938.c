#include "common.h"

typedef struct  {
    u32 offset;
    u32 info;
} Rel;

extern u32 UtilReadU32LE(u8 *p, s32 offset);
extern void UtilWriteU32LE(u8 *p, s32 offset, u32 value);

s32 UtilSignExtend(s32 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = arg0;
    if ((var_a0 >> (arg1 - 1)) & 1) {
        var_a0 |= -1 << arg1;
    }
    return var_a0;
}

u32 UtilFixedRound(s32 arg0) {
    return (u32) (arg0 + 0x8000) >> 0x10;
}

/* Applies one MIPS relocation to a module's text. */
s32 ModuleRelocate(u8 *text, Rel rel, s32 low) {
    u32 word = UtilReadU32LE(text, rel.offset);
    u32 part;
    switch (rel.info & 0xFF) {
        case 1:
            part = (((word & 0xFFFF) + low) + ((u32) text)) & 0xFFFF;
            UtilWriteU32LE(text, rel.offset, part | (word & ((int) 0xFFFF0000)));
            break;
        case 2:
            UtilWriteU32LE(text, rel.offset, (word + low) + ((u32) text));
            break;
        case 4:
                part = ((((word & 0x3FFFFFF) << 2) + low) + ((u32) text));
                part &= 0xFFFFFFF;
                UtilWriteU32LE(text, rel.offset, (word & 0xFC000000) | ((part & 0xFFFFFFF) >> 2));
            break;
        case 5:
            part = (word << 15) << 1;
            UtilWriteU32LE(text, rel.offset, (word & 0xFFFF0000) | UtilFixedRound((part + low) + ((u32) text)));
            break;
        case 6:
                part = (((word & 0xFFFF) + low) + ((u32) text)) & 0xFFFF;
                UtilWriteU32LE(text, rel.offset, (word & 0xFFFF0000) | part);
            break;
    }
    return 1;
}
