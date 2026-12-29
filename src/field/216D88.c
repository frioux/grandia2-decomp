#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 frame;
} S216EC0;

typedef struct {
    s32 unk0;
    u32 count;
} S216CF0;

extern S216CF0 *ChrModelGetMotion(S216EC0 *, s32);

s32 ChrMotIsEnd(S216EC0 *obj) {
    S216CF0 *e;
    f32 frame;

    if (obj != 0) {
        e = ChrModelGetMotion(obj, obj->unk38);
        if (e == 0) {
            return 1;
        }
        frame = obj->frame;
        if (frame + 2.0f < e->count) {
            return 0;
        }
        if (obj->flags & 0x800) {
            if (frame + 2.0f == e->count) {
                return 1;
            }
        } else {
            if (frame + 1.0f == e->count) {
                return 1;
            }
        }
        return 0;
    }
}
