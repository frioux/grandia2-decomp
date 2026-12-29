#include "common.h"

typedef struct {
    u8 pad0[0x30];
    s16 *records;
} Obj10C130;

/* Walks a list of records (frame, tag, length, data) that a negative frame
   ends to the one with this tag; returns its frame and where its data starts. */
f32 BtlMotionKeyTime(Obj10C130 *o, s32 tag, s16 **out) {
    s16 *p = o->records;
    f32 frame;

    if (p != NULL && *p >= 0) {
        do {
            frame = *p++;
            if (*p == tag) {
                p++;
                if (out != NULL) {
                    *out = p;
                }
                return frame;
            }
            p++;
            p += *p + 1;
            if (p == NULL) {
                break;
            }
        } while (*p >= 0);
    }
    return frame;
}
