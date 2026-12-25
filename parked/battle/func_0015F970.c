/* Parked: score 655. Same operations; the OR of each case is built in other registers. */
#include "common.h"

typedef struct {
    u32 offset;
    u32 info;

} Rel;

extern u32 func_0015F8C8(u8 *p, s32 offset);
extern void func_0015F908(u8 *p, s32 offset, u32 value);
extern u32 func_0015F960(s32 value);

/* Applies one relocation of a module loaded at `text`; `low` is the low half
 * that belongs to a HI16. */
s32 func_0015F970(u8 *text, Rel rel, s32 low) {
    u32 word = func_0015F8C8(text, rel.offset);

    switch (rel.info & 0xFF) {
    case 1:
//{
        func_0015F908(text, rel.offset, (((word & 0xFFFF) + low + (u32)text) & 0xFFFF) | (word & 0xFFFF0000));
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (((word & 0xFFFF) + low + (u32)text) & 0xFFFF));
//|
        {
            u32 value = ((word & 0xFFFF) + low + (u32)text) & 0xFFFF;
            func_0015F908(text, rel.offset, (word & 0xFFFF0000) | value);
        }
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (u16)((word & 0xFFFF) + low + (u32)text));
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (u16)(low + (u16)word + (u32)text));
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (((u32)text + low + (word & 0xFFFF)) & 0xFFFF));
//}
        break;
    case 2:
        func_0015F908(text, rel.offset, word + low + (u32)text);
        break;
    case 4:
        func_0015F908(text, rel.offset, (word & 0xFC000000) | ((((word & 0x3FFFFFF) << 2) + low + (u32)text & 0xFFFFFFF) >> 2));
        break;
    case 5:
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | func_0015F960((word << 16) + low + (u32)text));
        break;
    case 6:
//{
        func_0015F908(text, rel.offset, (((word & 0xFFFF) + low + (u32)text) & 0xFFFF) | (word & 0xFFFF0000));
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (((word & 0xFFFF) + low + (u32)text) & 0xFFFF));
//|
        {
            u32 value = ((word & 0xFFFF) + low + (u32)text) & 0xFFFF;
            func_0015F908(text, rel.offset, (word & 0xFFFF0000) | value);
        }
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (u16)((word & 0xFFFF) + low + (u32)text));
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (u16)(low + (u16)word + (u32)text));
//|
        func_0015F908(text, rel.offset, (word & 0xFFFF0000) | (((u32)text + low + (word & 0xFFFF)) & 0xFFFF));
//}
        break;
    }
    return 1;
}
