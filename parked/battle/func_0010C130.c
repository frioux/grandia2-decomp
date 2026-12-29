/* Parked: score about 1400. Record walker; the disc reads the tag unsigned and converts it twice. */
#include "common.h"

typedef struct {
    u8 pad0[0x30];
    s16 *records;
} Obj10C130;

/* Walks tagged, length-prefixed records to the one with this tag. */
f32 BtlMotionKeyTime(Obj10C130 *o, s32 tag, s16 **out) {
    s16 *p = o->records;
    f32 result;
    u16 id;

    if (p != NULL) {
        for (id = *p; (s16)id >= 0; id = *p) {
            p++;
            result = (s16)id;
            if (*p++ == tag) {
                if (out != NULL) {
                    *out = p;
                }
                break;
            }
            p = (s16 *)((u8 *)p + *p * 2 + 2);
            if (p == NULL) {
                break;
            }
        }
    }
    return result;
}
