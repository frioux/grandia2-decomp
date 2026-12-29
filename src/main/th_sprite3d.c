/* The renderer: sprites in 3D. */
#include "nj_sprite.h"

typedef struct {
    NJS_SPRITE *sprite;
    s32 unk4;
    s32 flags;
} Object;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Point;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Corner;

typedef union {
    u64 d[2];
    u32 w[4];
    f32 f[4];
} Qword;

typedef struct {
    u8 unk0[0x10];
    s32 texture;
    u8 unk14[0x2];
    u8 src;
    u8 dst;
    u32 flags;
    u32 blend;
    u8 unk20[0x4];
    s32 unk24;
    u8 unk28[0x8];
    u32 packet;
} Node;

typedef struct {
    NJS_SPRITE *sprite;
    s32 unk4;
    u32 flags;
} Draw;

typedef struct {
    s32 word[16];
} Matrix;

typedef struct {
    u32 flags;
    Matrix matrix;
    s32 unk44;
    s32 unk48;
    u8 unk4C[0x4];
    s32 kind;
    u8 unk54[0x4];
    f32 pos[3];
    s32 unk64;
    Node *node;
} Entry;

extern s32 thCnkDrawType;
extern s32 thShapeNodeIndex;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 __th_get_pkt_light_e_idx(s32);
extern s32 __th_get_pkt_light_em_pt(s32);
extern s32 __th_get_pkt_light_ga_pt(void);
extern void njMultiMatrix(void *, void *);
extern void thMtxCopy(void *, void *);
extern double sin(double);
extern double cos(double);
extern u8 *thPolyPoolPtr;
extern u8 D_00B72400_end[] __asm__("thPolyPoolPtr");
extern s32 thPolyPoolOverflow;
extern char D_003FDAF0[];
extern void scePrintf(const char *, s32, s32);
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern u32 njControl3DFlags;
/* const here only: matching quirk */
extern const s32 njConstantMaterialPacked;
extern s32 thCurrentScreenPacket;
extern Node *entry_strip_header(Node *);
extern void thConstantMaterialColor(u8 *, u8 *, u8 *, u8 *);
extern void thMtxMakeRotZ(f32 *, f32 *);
extern void njUnitMatrix(f32 *);
extern Entry *__th_drawentry_trans(void);
extern Entry *__th_drawentry_opaque(void);
extern void njCalcPoint(void *, f32 *, f32 *);

void thCnkLightSet(s32 type) {
    thCnkDrawType = type;
    thShapeNodeIndex = 0;
    switch (type) {
    case 22:
    case 30:
        thCurrentEasyLightPacket = __th_get_pkt_light_e_idx(type);
        break;
    case 24:
        thCurrentLightPacket = __th_get_pkt_light_ga_pt();
        break;
    case 32:
    case 34:
        thCurrentLightPacket = __th_get_pkt_light_em_pt(type);
        break;
    }
}

void thMtxMultiplyRev(void *arg0, void *arg1) {
    u8 sp[64];
    thMtxCopy(sp, arg0);
    njMultiMatrix(arg1, sp);
    thMtxCopy(arg0, arg1);
}

void thSpriteCalcCorners(Object *obj, Point *pos, s32 index, Corner *out, u32 color) {
    NJS_SPRITE *sprite = obj->sprite;
    NJS_TEXANIM *f = &sprite->tanim[index];
    f32 w = f->sx * sprite->sx;
    f32 h = f->sy * sprite->sy;
    f32 z, u0, v0, u1, v1;
    u16 x0;
    u16 x1;
    u16 x2;
    u16 x3;
    u16 y0;
    u16 y1;
    u16 y2;
    u16 y3;
    if ((obj->flags & 1) && (sprite->ang != 0)) {
        f32 a = (sprite->ang * (3.141592 * 2)) / 65536.0;
        f32 c = cos(a);
        f32 s = sin(a);
        f32 top, left, bottom, right;
        left = -(f->cx * sprite->sx);
        top = -(f->cy * sprite->sy);
        bottom = top + h;
        right = left + w;
        x0 = (u16) (s32) (left * c - top * s);
        x1 = (u16) (s32) (left * c - bottom * s);
        x2 = (u16) (s32) (right * c - top * s);
        x3 = (u16) (s32) (right * c - bottom * s);
        y0 = (u16) (s32) (left * s + top * c);
        y1 = (u16) (s32) (left * s + bottom * c);
        y2 = (u16) (s32) (right * s + top * c);
        y3 = (u16) (s32) (right * s + bottom * c);
        x0 += pos->x;
        x1 += pos->x;
        x2 += pos->x;
        x3 += pos->x;
        y0 += pos->y;
        y1 += pos->y;
        y2 += pos->y;
        y3 += pos->y;
    } else {
        x0 = pos->x - (f->cx * sprite->sx);
        y0 = pos->y - (f->cy * sprite->sy);
        x1 = x0;
        y2 = y0;
        x3 = x0 + w;
        y3 = y0 + h;
        x2 = x3;
        y1 = y3;
    }
    u0 = f->u1 * 0.00392157f;
    v0 = f->v1 * 0.00392157f;
    u1 = f->u2 * 0.00392157f;
    v1 = f->v2 * 0.00392157f;
    z = pos->z;
    out[0].x = x0;
    out[0].y = y0;
    out[0].z = z;
    out[0].u = u0;
    out[0].v = v0;
    out[0].color = color;
    out[1].x = x1;
    out[1].y = y1;
    out[1].z = z;
    out[1].u = u0;
    out[1].v = v1;
    out[1].color = color;
    out[2].x = x2;
    out[2].y = y2;
    out[2].z = z;
    out[2].u = u1;
    out[2].v = v0;
    out[2].color = color;
    out[3].x = x3;
    out[3].y = y3;
    out[3].z = z;
    out[3].u = u1;
    out[3].v = v1;
    out[3].color = color;
}

void *__th_get_poly3dpool_buffer(s32 n) {
    u8 *p = thPolyPoolPtr;

    thPolyPoolPtr = p + n * 16;
    if ((s32)thPolyPoolPtr >= (s32)D_00B72400_end) {
        thPolyPoolOverflow += n;
        scePrintf(D_003FDAF0, 0x3A98, thPolyPoolOverflow);
    }
    return p;
}

void thSprite3DEntry(s32 texture, s32 cell, Draw *draw) {
    NJS_SPRITE *sprite = draw->sprite;
    Node *node = entry_strip_header(0);
    s32 prim = 0xC;
    s16 *c;
    u32 flags;
    u32 *packet;
    f32 *v;
    f32 *m;
    u8 color[4];
    Entry *entry;
    node->texture = texture;
    node->blend = (njBlendSrcMode << 4) | njBlendDstMode;
    c = (s16 *)&sprite->tanim[cell];
    node->src = njTexClamp;
    node->dst = njTexFlip;
    node->flags |= 0x100;
    if (texture) {
        node->flags |= 2;
        prim = 0x1C;
    }
    if (draw->flags & 0x20) {
        node->flags |= 4;
        prim |= 0x40;
    }
    node->unk24 = -1;
    packet = __th_get_poly3dpool_buffer(10);
    node->packet = packet;
    packet[0] = 0x10;
    packet[1] = 0x1A;
    packet += 4;
    v = (f32 *) (packet + 4);
    ((Qword *) packet)->d[1] = 0x412;
    ((Qword *) packet)->d[0] = (((u64) prim) << 47) | 0x3000400000008004UL;
    if (draw->flags & 2) {
        thConstantMaterialColor(&color[0], &color[1], &color[2], &color[3]);
        color[1] >>= 1;
        color[0] >>= 1;
        color[2] >>= 1;
    } else {
        color[3] = 0x80;
        color[2] = 0x80;
        color[1] = 0x80;
        color[0] = 0x80;
    }
    v[0] = sprite->p.x;
    v[1] = sprite->p.y;
    v[2] = sprite->p.z;
    v[4] = -(c[2] * sprite->sx);
    v[5] = -(c[3] * sprite->sy);
    v[6] = c[0] * sprite->sx;
    v[7] = c[1] * sprite->sy;
    v[8] = c[4] * 0.0039215698f;
    v[9] = c[5] * 0.0039215698f;
    v[10] = c[6] * 0.0039215698f;
    v[11] = c[7] * 0.0039215698f;
    v[12] = color[0];
    v[13] = color[1];
    v[14] = color[2];
    v[15] = color[3];
    m = v + 16;
    if ((draw->flags & 1) && sprite->ang) {
        thMtxMakeRotZ(m, sprite->ang);
    } else {
        njUnitMatrix(m);
    }
    if (draw->flags & 0x20) {
        entry = __th_drawentry_trans();
    } else {
        entry = __th_drawentry_opaque();
    }
    entry->flags |= 8;
    if (njControl3DFlags & 0x10) {
        entry->flags |= 0x18;
    }
    if (njControl3DFlags & 0x20) {
        entry->flags |= 0x20;
    }
    entry->unk64 = 1;
    entry->node = node;
    entry->matrix = *(Matrix *)njCurrentMatrix;
    entry->kind = 0x1A;
    entry->unk48 = njConstantMaterialPacked;
    entry->unk44 = thCurrentScreenPacket;
    if (node->flags & 4) {
        entry->pos[0] = sprite->p.x;
        entry->pos[1] = sprite->p.y;
        entry->pos[2] = sprite->p.z;
        njCalcPoint(0, entry->pos, entry->pos);
    }
}
