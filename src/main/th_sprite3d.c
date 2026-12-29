/* The renderer: sprites in 3D. */
#include "common.h"
#include "th_render.h"

typedef struct {
    s32 word[16];
} MatrixWords;

extern s32 thCnkDrawType;
extern s32 thShapeNodeIndex;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 thCurrentScreenPacket;
extern u8 *thPolyPoolPtr;
/* the pool ends where its pointer is */
extern u8 D_00B72400_end[] __asm__("thPolyPoolPtr");
extern s32 thPolyPoolOverflow;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern u32 njControl3DFlags;
/* matching quirk: const here only */
extern const s32 njConstantMaterialPacked;

extern s32 __th_get_pkt_light_e_idx(s32);
extern s32 __th_get_pkt_light_em_pt(s32);
extern s32 __th_get_pkt_light_ga_pt(void);
extern void njMultiMatrix(f32 *, f32 *);
extern void thMtxCopy(f32 *, f32 *);
extern double sin(double);
extern double cos(double);
extern ThStripNode *entry_strip_header(ThStripNode *);
extern void thConstantMaterialColor(u8 *, u8 *, u8 *, u8 *);
extern void thMtxMakeRotZ(f32 *, s32);
extern void njUnitMatrix(f32 *);
extern ThDrawEntry *__th_drawentry_trans(void);
extern ThDrawEntry *__th_drawentry_opaque(void);
extern void njCalcPoint(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern void scePrintf(const char *, ...);

/* note the draw type and pick the light packet it uses */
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

/* a = b * a, through a copy and b */
void thMtxMultiplyRev(f32 *a, f32 *b) {
    NJS_MATRIX m;

    thMtxCopy(m, a);
    njMultiMatrix(b, m);
    thMtxCopy(a, b);
}

/* the four corners of a sprite's rectangle `index` at `pos` */
void thSpriteCalcCorners(ThSpriteArg *arg, NJS_VECTOR *pos, s32 index, NJS_TEXTURE_VTX *out, u32 color) {
    NJS_SPRITE *sprite = arg->sprite;
    NJS_TEXANIM *anim = &sprite->tanim[index];
    f32 w = anim->sx * sprite->sx;
    f32 h = anim->sy * sprite->sy;
    f32 z, u0, v0, u1, v1;
    u16 x0;
    u16 x1;
    u16 x2;
    u16 x3;
    u16 y0;
    u16 y1;
    u16 y2;
    u16 y3;
    if ((arg->attr & 1) && (sprite->ang != 0)) {
        f32 a = (sprite->ang * (3.141592 * 2)) / 65536.0;
        f32 c = cos(a);
        f32 s = sin(a);
        f32 top, left, bottom, right;
        left = -(anim->cx * sprite->sx);
        top = -(anim->cy * sprite->sy);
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
        x0 = pos->x - (anim->cx * sprite->sx);
        y0 = pos->y - (anim->cy * sprite->sy);
        x1 = x0;
        y2 = y0;
        x3 = x0 + w;
        y3 = y0 + h;
        x2 = x3;
        y1 = y3;
    }
    u0 = anim->u1 * 0.00392157f;
    v0 = anim->v1 * 0.00392157f;
    u1 = anim->u2 * 0.00392157f;
    v1 = anim->v2 * 0.00392157f;
    z = pos->z;
    out[0].x = x0;
    out[0].y = y0;
    out[0].z = z;
    out[0].u = u0;
    out[0].v = v0;
    out[0].col = color;
    out[1].x = x1;
    out[1].y = y1;
    out[1].z = z;
    out[1].u = u0;
    out[1].v = v1;
    out[1].col = color;
    out[2].x = x2;
    out[2].y = y2;
    out[2].z = z;
    out[2].u = u1;
    out[2].v = v0;
    out[2].col = color;
    out[3].x = x3;
    out[3].y = y3;
    out[3].z = z;
    out[3].u = u1;
    out[3].v = v1;
    out[3].col = color;
}

/* take n quadwords of the 3D polygon pool */
ThQword *__th_get_poly3dpool_buffer(s32 n) {
    u8 *p = thPolyPoolPtr;

    thPolyPoolPtr = p + n * 16;
    if ((s32)thPolyPoolPtr >= (s32)D_00B72400_end) {
        thPolyPoolOverflow += n;
        scePrintf(STR_003FDAF0, 0x3A98, thPolyPoolOverflow);
    }
    return (ThQword *)p;
}

/* build a sprite's GIF packet and queue it */
void thSprite3DEntry(s32 texture, s32 cell, ThSpriteArg *arg) {
    NJS_SPRITE *sprite = arg->sprite;
    ThStripNode *node = entry_strip_header(0);
    s32 prim = 0xC;
    NJS_TEXANIM *anim;
    ThQword *packet;
    f32 *v;
    f32 *m;
    u8 color[4];
    ThDrawEntry *entry;
    node->texture = texture;
    node->blend = (njBlendSrcMode << 4) | njBlendDstMode;
    anim = &sprite->tanim[cell];
    node->clamp = njTexClamp;
    node->flip = njTexFlip;
    node->flags |= 0x100;
    if (texture) {
        node->flags |= 2;
        prim = 0x1C;
    }
    if (arg->attr & 0x20) {
        node->flags |= 4;
        prim |= 0x40;
    }
    node->heapBlock = -1;
    packet = __th_get_poly3dpool_buffer(10);
    node->data = packet;
    packet[0].w[0] = 0x10;
    packet[0].w[1] = 0x1A;
    packet++;
    v = (f32 *)(packet + 1);
    packet->d[1] = 0x412;
    packet->d[0] = (((u64) prim) << 47) | 0x3000400000008004UL;
    if (arg->attr & 2) {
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
    v[4] = -(anim->cx * sprite->sx);
    v[5] = -(anim->cy * sprite->sy);
    v[6] = anim->sx * sprite->sx;
    v[7] = anim->sy * sprite->sy;
    v[8] = anim->u1 * 0.0039215698f;
    v[9] = anim->v1 * 0.0039215698f;
    v[10] = anim->u2 * 0.0039215698f;
    v[11] = anim->v2 * 0.0039215698f;
    v[12] = color[0];
    v[13] = color[1];
    v[14] = color[2];
    v[15] = color[3];
    m = v + 16;
    if ((arg->attr & 1) && sprite->ang) {
        thMtxMakeRotZ(m, sprite->ang);
    } else {
        njUnitMatrix(m);
    }
    if (arg->attr & 0x20) {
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
    entry->count = 1;
    entry->node = node;
    *(MatrixWords *)entry->matrix = *(MatrixWords *)njCurrentMatrix;
    entry->drawType = 0x1A;
    entry->constantMaterial = njConstantMaterialPacked;
    entry->screenPacket = thCurrentScreenPacket;
    if (node->flags & 4) {
        entry->pos.x = sprite->p.x;
        entry->pos.y = sprite->p.y;
        entry->pos.z = sprite->p.z;
        njCalcPoint(0, &entry->pos, &entry->pos);
    }
}
