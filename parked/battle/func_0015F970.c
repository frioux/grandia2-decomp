/* Parked: score 75 (permuter). */
#include "common.h"

typedef struct  {
    u32 offset;
    u32 info;
} Rel;
extern u32 func_0015F8C8(u8 *p, s32 offset);
extern void func_0015F908(u8 *p, s32 offset, u32 value);
extern unsigned char func_0015F960(s32 value);

s32 func_0015F970(u8 *text, Rel rel, s32 low) {
    u32 word = func_0015F8C8(text, rel.offset);
    int new_var;
    switch (rel.info & 0xFF) {
        case 1:
            new_var = (((word & 0xFFFF) + low) + ((u32) text)) & 0xFFFF;
            func_0015F908(text, rel.offset, new_var | (word & ((int) 0xFFFF0000)));
            break;
        case 2:
            func_0015F908(text, rel.offset, (word + low) + ((u32) text));
            break;
        case 4:
            do {
  do { new_var = (((((word & 0x3FFFFFF) << 2) + low) + ((u32) text)) & 0xFFFFFFF) >> 2; func_0015F908(text, rel.offset, new_var | (word & 0xFC000000)); } while (0);
        }
        while (0);
            break;
        case 5:
            func_0015F908(text, rel.offset, (word & 0xFFFF0000) | func_0015F960(((word << 16) + low) + ((u32) text)));
            break;
        case 6:
            func_0015F908(text, rel.offset, (new_var = (((word & 0xFFFF) + low) + ((u32) text)) & 0xFFFF) | (word & 0xFFFF0000));
            break;
    }
    return 1;
}
