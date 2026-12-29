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
    s16 f;
    u16 a, b, c, d;

    f = in->flags;
    out->more = 0;
    a = 0xCAF & ~(f & 1);
    b = a & 0xC8F;
    if (!(f & 2)) b = a;
    c = b & 0xCAD;
    if (!(f & 4)) c = b;
    d = c & 0xCAB;
    if (!(f & 0x20)) d = c;
    out->flags = d;
    out->flags |= in->kind << 4;
    if (in->flags & 0x80) {
        out->flags &= ~0x200;
    } else {
        out->flags |= 0x200;
    }
    if (in->flags & 8) out->flags &= ~8;
    if (in->flags & 4) out->flags &= ~0x400;
    if (in->flags & 0x40) out->flags &= ~0x800;
    if (in->flags & 0x100) out->more |= 2;
    if (out->flags & 1) {
        out->flags |= 2;
    } else {
        out->flags &= ~2;
    }
    out->flags |= 0x1000;
    out->more |= 1;
}
