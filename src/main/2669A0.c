#include "common.h"

extern u8 *thPolyPoolPtr;
extern u8 D_00B72400_end[] __asm__("thPolyPoolPtr");
extern s32 thPolyPoolOverflow;
extern char D_003FDAF0[];
extern void scePrintf(const char *, s32, s32);

void *__th_get_poly3dpool_buffer(s32 n) {
    u8 *p = thPolyPoolPtr;

    thPolyPoolPtr = p + n * 16;
    if ((s32)thPolyPoolPtr >= (s32)D_00B72400_end) {
        thPolyPoolOverflow += n;
        scePrintf(D_003FDAF0, 0x3A98, thPolyPoolOverflow);
    }
    return p;
}

typedef union {
    u64 d[2];
    u32 w[4];
    f32 f[4];
} Qword;
typedef struct  {
    u8 pad0[0x10];
    s32 texture;
    u8 pad14[2];
    u8 src;
    u8 dst;
    u32 flags;
    u32 blend;
    u8 pad20[4];
    s32 unk24;
    u8 pad28[8];
    u32 packet;
} Node;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 scale_x;
    f32 scale_y;
    f32 *matrix;
    u8 pad18[4];
    s16 (*cells)[10];
} Sprite;
typedef struct  {
    Sprite *sprite;
    s32 unk4;
    u32 flags;
} Draw;
typedef struct  {
    s32 word[16];
} Matrix;
typedef struct  {
    u32 flags;
    Matrix matrix;
    s32 unk44;
    s32 unk48;
    u8 pad4C[4];
    s32 kind;
    u8 pad54[4];
    f32 pos[3];
    s32 unk64;
    Node *node;
} Entry;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern u32 njControl3DFlags;
extern Matrix *njCurrentMatrix;
/* const here only: matching quirk */
extern const s32 njConstantMaterialPacked;
extern s32 thCurrentScreenPacket;
extern Node *entry_strip_header(Node *);
extern void *__th_get_poly3dpool_buffer(s32);
extern void thConstantMaterialColor(u8 *, u8 *, u8 *, u8 *);
extern void thMtxMakeRotZ(f32 *, f32 *);
extern void njUnitMatrix(f32 *);
extern Entry *__th_drawentry_trans(void);
extern Entry *__th_drawentry_opaque(void);
extern void njCalcPoint(void *, f32 *, f32 *);

void thSprite3DEntry(s32 texture, s32 cell, Draw *draw) {
    Sprite *sprite = draw->sprite;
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
    c = sprite->cells[cell];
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
    v[0] = sprite->x;
    v[1] = sprite->y;
    v[2] = sprite->z;
    v[4] = -(c[2] * sprite->scale_x);
    v[5] = -(c[3] * sprite->scale_y);
    v[6] = c[0] * sprite->scale_x;
    v[7] = c[1] * sprite->scale_y;
    v[8] = c[4] * 0.0039215698f;
    v[9] = c[5] * 0.0039215698f;
    v[10] = c[6] * 0.0039215698f;
    v[11] = c[7] * 0.0039215698f;
    v[12] = color[0];
    v[13] = color[1];
    v[14] = color[2];
    v[15] = color[3];
    m = v + 16;
    if ((draw->flags & 1) && sprite->matrix) {
        thMtxMakeRotZ(m, sprite->matrix);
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
    entry->matrix = *njCurrentMatrix;
    entry->kind = 0x1A;
    entry->unk48 = njConstantMaterialPacked;
    entry->unk44 = thCurrentScreenPacket;
    if (node->flags & 4) {
        entry->pos[0] = sprite->x;
        entry->pos[1] = sprite->y;
        entry->pos[2] = sprite->z;
        njCalcPoint(0, entry->pos, entry->pos);
    }
}
