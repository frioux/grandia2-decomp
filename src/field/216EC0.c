#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 frame;
    f32 speed;
} S216EC0;

typedef struct {
    s32 unk0;
    u32 count;
} S216CF0;

extern S216CF0 *ChrModelGetMotion(S216EC0 *, s32);

void ChrMotUpdate(S216EC0 *obj) {
    S216CF0 *e;
    f32 frame;
    f32 speed;
    f32 end;
    s32 flags;

    if (obj != 0 && (flags = obj->flags, flags & 0x400) && (flags & 0x1000)) if (!(flags & 0x100)) {
        e = ChrModelGetMotion(obj, obj->unk38);
        if (e != 0) {
            frame = obj->frame;
            speed = obj->speed;
            end = e->count - 1;
            if (frame < 0.0f) {
                obj->frame = 0.0f;
            } else if (obj->flags & 0x800) {
                frame += speed;
                if (end <= frame) {
                    obj->frame = 0.0f;
                } else {
                    obj->frame = frame;
                }
            } else {
                if (end <= frame) {
                    obj->frame = end;
                } else {
                    obj->frame = frame + speed;
                }
            }
        }
    }
}
