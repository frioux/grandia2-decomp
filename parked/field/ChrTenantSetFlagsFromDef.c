#pragma nosched
/* score 845. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    u16 flags;
    u16 more;
} Out;

typedef struct {
    u8 pad0[2];
    u16 kind;
    u8 pad4[6];
    s16 flags;
} In;

void ChrTenantSetFlagsFromDef(Out *out, In *in) {
    s32 options = in->flags;
    s32 base;
    s32 second;
    s32 third;
    s32 flags;

    out->more = 0;
    base = ~(options & 1) & 0xCAF;
    second = !(options & 2) ? base : base & 0xC8F;
    third = !(options & 4) ? second : second & 0xCAD;
    flags = !(options & 0x20) ? third : third & 0xCAB;
    out->flags = flags;
    flags |= in->kind << 4;
    out->flags = flags;
    flags = (in->flags & 0x80) ? flags & 0xFDFF : flags | 0x200;
    out->flags = flags;
    if (in->flags & 8) {
        out->flags &= 0xFFF7;
    }
    if (in->flags & 4) {
        out->flags &= 0xFBFF;
    }
    if (in->flags & 0x40) {
        out->flags &= 0xF7FF;
    }
    if (in->flags & 0x100) {
        out->more |= 2;
    }
    flags = out->flags;
    out->flags = (flags & 1) ? flags | 2 : flags & 0xFFFD;
    out->flags |= 0x1000;
    out->more |= 1;
}
