/*
 * Textures: the list of loaded textures by map, loading and releasing them,
 * swapping a model's textures, and the decompressor's entry.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x40];
    s16 unk40;
} S233A58_temp_v0;

typedef struct {
    s32 unk0;
    u8 pad4[0x3C];
    u16 unk40;
} S233AB0_temp_s0;

typedef struct  {
    s32 count;
    s32 ids[1];
} S23BAD0;

typedef struct  {
    s32 id;
    u8 pad4[0x3C];
    u16 refs;
} S233C10Tex;

typedef struct  {
    u8 pad0[8];
    S233C10Tex *tex;
} S233C10Entry;

typedef struct  {
    S233C10Entry *entries;
    s32 count;
} S233C10;

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} S233CB0_temp_v1;

typedef struct  {
    u32 id;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 state;
    u8 pad14[0x18];
    s32 size;
    u8 pad30[0x10];
    u16 unk40;
    u16 unk42;
} S233D00;

typedef struct  {
    u32 tag;
    u32 size;
    u32 data;
} S234188;

typedef struct {
    u8 pad0[0x40];
    u16 refs;
} TexEntry;

typedef struct {
    u8 pad0[8];
    TexEntry *tex;
} TexSlot;

typedef struct {
    TexSlot *slots;
    s32 count;
} TexSet;

typedef struct {
    s32 count;
    s32 ids[1];
} TexIds;

typedef struct  {
    s32 unk0;
    u8 pad4[0x40];
} S1020BC;

typedef struct  {
    s32 unk0;
    s16 *code;
} S234420Script;

typedef struct S234420Node {
    u8 pad0[4];
    S234420Script *script;
    u8 pad8[0x24];
    struct S234420Node *child;
    struct S234420Node *next;
} S234420Node;

typedef struct  {
    u32 count;
    struct  {
        u16 id;
        u16 pad;
    } entries[1];
} S234420Table;

typedef struct  {
    s32 unk0;
    s16 *code;
} S234540;

typedef struct S2345F0 {
    u16 flags;
    u8 pad2[2];
    s32 state;
    struct S2345F0 *link;
    u8 padC[0x24];
    struct S2345F0 *child;
    struct S2345F0 *next;
    u16 type;
} S2345F0;

typedef struct {
    s32 unk0;
    u8 pad4[0x3C];
    u16 refs;
} S234328Tex;

typedef struct {
    u8 pad0[8];
    S234328Tex *tex;
} S234278Entry;

typedef struct {
    S234278Entry *entries;
    s32 count;
} S234278;

typedef struct {
    u8 pad0[0x2C];
    void *tree;
    u8 pad30[0x34];
    S234278 *set;
} S2346A8;

extern void *FieldHeapAlloc(s32);
extern void *gFieldTexList;
extern s32 gTexMapIdCount;
extern s32 gTexMapIds;
extern void NoteLogAdd(s32, s32);
extern TexSet *MdlPoolAllocTexSet(void);
extern TexSlot *MdlPoolAllocTexSlots(s32);

void TexEntryClear(void *arg0);
S1020BC *TexEntryFindOrFree(s32 arg0);
S1020BC *TexEntryFind(s32 arg0);

s32 TexTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirTex(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirTex(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirTex(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWTex(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleTex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidTex(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulTex(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Tex(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyTex(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterTex(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeTex(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossTex(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotTex(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisTex(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

void TexSystemInit(s32 arg0) {
    void *new_var3; /* matching quirk */
    void (*new_var2)(void *, s32); /* matching quirk */
    void (*new_var)(s32, s32); /* matching quirk */
    gFieldTexList = (new_var3 = FieldHeapAlloc(0x8800));
    new_var2 = *((void (**)(void *, s32)) njInitTextureSlot);
    new_var2(gFieldTexList, 0x200);
    new_var = *((void (**)(s32, s32)) njInitTextureBufferSlot);
    new_var(arg0, 0x1000);
}

void FieldTexListInit(s32 unused) {
    njGarbageTexture(gFieldTexList, 0x200);
}

void TexDefaultSetMark(s32 arg0) {
    S233A58_temp_v0 *temp_v0;
    temp_v0 = TexEntryFind(0x1000);
    if (temp_v0 != 0) {
        temp_v0->unk40 = arg0;
    }
}

void TexMapIdAdd(s32 arg0) {
    *(s32 *)((u8 *)(&(&gTexMapIdCount)[gTexMapIdCount]) + 4) = arg0;
    gTexMapIdCount += 1;
}

void TexMapIdsRelease(void) {
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    S233AB0_temp_s0 *temp_s0;
    temp_s4 = *(*((s32 **) 0x1020C0));
    var_a0 = 0;
    temp_s6 = *(*((s32 **) 0x1020BC));
    temp_s5 = gTexMapIdCount;
    if (temp_s5 > 0) {
        var_v0 = 0 * 4;
        do {
            var_v0 = var_a0 * 4;
            var_s1 = 0;
            temp_s3 = *((s32 *) (var_v0 + ((u8 *) (&gTexMapIds))));
            if (temp_s4 > 0) {
                do {
                    var_v0_2 = var_s1 * 0x44;
                    temp_s0 = var_v0_2 + temp_s6;
                    if (((temp_s0->unk0) == temp_s3) && ((temp_s0->unk40) == 0)) {
                        njReleaseTextureNum(temp_s0);
                        TexEntryClear(temp_s0);
                    }
                    var_s1 += 1;
                }
                while (var_s1 < temp_s4);
                var_s2 = var_a0 + 1;
                var_v0_2 = 0 * 0x44;
            } else {
            }
            var_s2 = var_a0 + 1;
            var_a0 = var_s2;
        }
        while (var_a0 < temp_s5);
    }
    gTexMapIdCount = 0;
    FieldTexListInit(var_a0);
}

s32 TexMapIdRemove(s32 arg0) {
    int new_var; /* matching quirk */
    s32 i;
    new_var = ((S23BAD0 *) &gTexMapIdCount)->count;
    for (i = 0; i < new_var; i++) {
        if (((S23BAD0 *) &gTexMapIdCount)->ids[i] == arg0) {
            ((S23BAD0 *) &gTexMapIdCount)->ids[i] = 0;
            return 0;
        }
    }
    return 0;
}

void TexListRelease(S233C10 *arg0) {
    S233C10Tex *tex;
    S233C10Entry *entry;
    s32 n;
    s32 i;
    n = arg0->count;
    for (i = 0; i < n; i++) {
        entry = &arg0->entries[i];
        tex = entry->tex;
        if (tex->refs >= 2) {
            tex->refs--;
        } else {
            TexMapIdRemove(tex->id);
            (*(s32 (**)(S233C10Tex *)) njReleaseTextureNumSlot)(tex);
            TexEntryClear(tex);
        }
    }
}

void TexEntryClear(void *arg0) {
    S233CB0_temp_v1 *temp_v1;
    temp_v1 = arg0 + 0x18;
    *((s32 *) (((u8 *) arg0) + 0x18)) = 0;
    *((u32 *) (((u8 *) arg0) + 0)) = 0xFFFFFFFF;
    *((u32 *) (((u8 *) arg0) + 4)) = 0xFFFFFFFF;
    *((s32 *) (((u8 *) arg0) + 8)) = 0;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0;
    temp_v1->unk24 = 0;
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
    temp_v1->unk8 = 0;
    temp_v1->unkC = 0;
    temp_v1->unk10 = 0;
    temp_v1->unk14 = 0;
    temp_v1->unk18 = 0;
    temp_v1->unk1C = 0;
    temp_v1->unk20 = 0;
    temp_v1->unk4 = 0;
}

s32 TexEntryLoad(void *data) {
    s32 info[4];
    s32 head[4];
    S233D00 *slot;
    S233D00 *slots;
    s32 *header;
    s32 *tag;
    s32 free;
    s32 i;
    s32 count;
    header = (*((s32 *(**)(s32 *, s32 *, void *)) njLoadPvrHeaderSlot))(info, head, data);
    if (header == 0) {
        return 0;
    }
    if (head[0] > 0xFFFFFFEF) {
        return 0;
    }
    slot = *(*((S233D00 ***) 0x1020BC));
    slots = slot;
    count = *(*((s32 **) 0x1020C0));
    for (i = 0; i < count; i++) {
        if (slot->id == head[0]) {
            return 0;
        }
        slot++;
    }
    slot = slots;
    free = 1;
    for (i = 0; i < count; i++) {
        if (slot->id == 0xFFFFFFFF) {
            free = 0;
            break;
        }
        slot++;
    }
    if (free) {
        return 0;
    }
    slot->id = head[0];
    tag = header - 2;
    if (((((((((((((((((((((((((((((((((((((head[0] == 0x0284FFDB) || (head[0] == 0x02C4FFFF)) || (head[0] == 0x0384FFFF)) || (head[0] == 0x0384FFFB)) || (head[0] == 0x0404FFFB)) || (head[0] == 0x0404FFB6)) || (head[0] == 0x0404FFB7)) || (head[0] == 0x0404FFBC)) || (head[0] == 0x0504FFB3)) || (head[0] == 0x0504FFFE)) || (head[0] == 0x0504FFDC)) || (head[0] == 0x0544FFEB)) || (head[0] == 0x0544FFFC)) || (head[0] == 0x0584FFE2)) || (head[0] == 0x0604FFFF)) || (head[0] == 0x06C4FFB0)) || (head[0] == 0x06C4FFFE)) || (head[0] == 0x06C4FFE1)) || (head[0] == 0x0704FFDD)) || (head[0] == 0x0784FFFD)) || (head[0] == 0x0804FFF3)) || (head[0] == 0x0804FFFF)) || (head[0] == 0x0884FFFF)) || (head[0] == 0x0904FFF6)) || (head[0] == 0x0904FFEB)) || (head[0] == 0x0904FFDC)) || (head[0] == 0x0984FFE1)) || (head[0] == 0x0984FFED)) || (head[0] == 0x09C4FFC6)) || (head[0] == 0x09C4FFDB)) || (head[0] == 0x09C4FFEC)) || (head[0] == 0x09C4FFEF)) || (head[0] == 0x0A04FFD5)) || (head[0] == 0x0A04FFE7)) || (head[0] == 0x0A44FFF1)) || (head[0] == 0x0A44FFCC)) || (head[0] == 0x0D04FFF6)) {
        *tag |= 0x8000;
        info[0] |= 0x8000;
    }
    if (thTexSlotSetFormat(slot, info) == (-1)) {
        NoteLogAdd(0xA0000, 0);
        TexEntryClear(slot);
        return 0;
    }
    if (njLoadTexturePartLow(slot, header, 0, slot->size) == (-1)) {
        NoteLogAdd(0xA0001, 0);
        TexEntryClear(slot);
        return 0;
    }
    while (thTexLoadIsDone() != 1) {
    }
    func_0025D3F8(slot);
    {
        u32 key = head[0];
        slot->state = 2;
        slot->id = key;
        slot->unk42 = 0;
        slot->unk40 = 0;
    }
    return 1;
}

s32 TexChunksLoadFree(u8 *p, s32 size) {
    u8 *end = p + size;
    void *buf;
    void (**new_var2)(void *, u8 *); /* matching quirk */
    void **new_var; /* matching quirk */
    while ((p < end) && (((S234188 *) p)->tag != 0)) {
        new_var2 = (void (**)(void *, u8 *)) sysLzExpandSlot;
        buf = p;
        if (((S234188 *) buf)->tag == 0x58494247) {
            TexEntryLoad(p);
            TexMapIdAdd(((S234188 *) p)->data);
        }
        new_var = &buf;
        if (((S234188 *) p)->tag == 0x4332364C) {
            buf = (void *) memAlloc(((S234188 *) p)->data);
            (*new_var2)(*new_var, p + 0xC);
            TexMapIdAdd(((S234188 *) (*new_var))->data);
            TexEntryLoad(*new_var);
            memFree(*new_var);
        }
        p = (p + ((S234188 *) p)->size) + 8;
    }
    return 1;
}

s32 TexChunksLoad(u8 *p, s32 size) {
    S234188 *new_var; /* matching quirk */
    u8 *end = p + size;
    void *buf;
    int new_var2; /* matching quirk */
    while ((p < end) && (((S234188 *) p)->tag != 0)) {
        if (p) {
            new_var = (S234188 *) p;
        } else {
            new_var = (S234188 *) p;
        }
        if (new_var->tag == 0x58494247) {
            TexEntryLoad(p);
        }
        if (((S234188 *) p)->tag == 0x4332364C) {
            buf = (void *) memAlloc(((S234188 *) p)->data);
            new_var2 = 0x101798;
            (*((void (**)(void *, u8 *)) sysLzExpandSlot))(buf, p + 0xC);
            TexEntryLoad(buf);
            (*((void (**)(void *)) new_var2))(buf);
        }
        p = (p + ((S234188 *) p)->size) + 8;
    }
    return 1;
}

TexSet *TexListCreate(TexIds *ids) {
    s32 count = ids->count;
    TexSet *set = MdlPoolAllocTexSet();
    TexSlot *slots = MdlPoolAllocTexSlots(count);
    TexEntry *tex;
    s32 i;
    s32 unused[4];

    set->count = count;
    set->slots = slots;
    for (i = 0; i < count; i++) {
        tex = TexEntryFindOrFree(ids->ids[i]);
        slots[i].tex = tex;
        tex->refs++;
    }
    return set;
}

S1020BC *TexEntryFindOrFree(s32 arg0) {
    s32 n = *(*((s32 **) 0x1020C0));
    s32 i;
    S1020BC *table = *(*((S1020BC ***) 0x1020BC));
    S1020BC *e = table;
    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == arg0) {
            return e;
        }
    }
    e = table;
    NoteLogAdd(0xA0002, 0);
    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == 0x1000) {
            return e;
        }
    }
    return 0;
}

S1020BC *TexEntryFind(s32 arg0) {
    S1020BC **table = *((S1020BC ***) 0x1020BC);
    s32 n = **((s32 **) 0x1020C0);
    s32 i;
    S1020BC *e = *table;
    for (i = 0; i < n; i++, e++) {
        if (e->unk0 == arg0) {
            return e;
        }
    }
    return 0;
}

void ChrModelRemapTextureIds(S234420Node *node, S234420Table *table) {
    u16 entryId;
    s16 *p;
    s32 op;
    u16 value;
    s32 code;
    u32 index;
    do {
        while (node != 0) {
            if (node->script != 0 && (p = node->script->code) != 0) {
                for (code = *p++; code != 0xFF; code = *p++) {
                    op = code & 0xFF;
                    if (op >= 8) {
                        if (op < 0x10) {
                            if (op == 8) {
                                value = *(u16 *)p;
                                if ((value & 0x1FFF) < table->count) {
                                    index = value & 0x1FFF;
                                    value &= 0xE000;
                                    *(u16 *)p = value;
                                    entryId = table->entries[index].id;
                                    value |= entryId;
                                    *(u16 *)p = value;
                                }
                            }
                            p++;
                        } else {
                            if (op >= 0x40) {
                                *(u16 *)(p - 1) |= 0x8000;
                            }
                            p += *p + 1;
                        }
                    }
                }
            }
            if (node->child != 0) {
                ChrModelRemapTextureIds(node->child, table);
            }
            node = node->next;
        }
    } while (0);
}

void ChrModelMarkStrips(S234540 *arg0, s32 arg1) {
    s16 *p;
    s32 found = 0;
    s32 op;
    if (arg0 == 0) {
        return;
    }
    p = arg0->code;
    if (p == 0) {
        return;
    }
    while ((op = *(p++)) != 0xFF) {
        op &= 0xFF;
        if (op >= 8) {
            if (op < 0x10) {
                if ((op == 8) && (((*((u16 *) p)) & 0x1FFF) == arg1)) {
                    found = 1;
                }
                p++;
            } else
                if (op < 0x40) {
                p += (*p) + 1;
            } else {
                if (found) {
                    *((s16 *) (p - 1)) |= -0x8000;
                }
                return;
            }
        }
    }
}

void ChrModelMarkStripsWalk(S2345F0 *node, s32 arg1) {
top:
    if (!(node->flags & 0x1000) && node->type != 6) {
        if (!(node->state & 8)) {
            ChrModelMarkStrips(node->link, arg1);
        }
    } else {
        if (node->state & 8) {
            return;
        }
        node = node->link;
        goto top;
    }
    if (!(node->state & 0x10) && node->child != 0) {
        ChrModelMarkStripsWalk(node->child, arg1);
    }
    if (node->next != 0) {
        ChrModelMarkStripsWalk(node->next, arg1);
    }
}

s32 ChrModelSwapTexture(S2346A8 *obj, s32 oldId, s32 newId) {
    S234278 *set;
    S234278Entry *entry;
    S234328Tex *oldTex;
    S234328Tex *newTex;
    s32 i;

    if (obj != 0) {
        set = obj->set;
        oldTex = TexEntryFindOrFree(oldId);
        if (oldTex == 0) {
            return 0;
        }
        for (i = 0; i < set->count; i++) {
            entry = &set->entries[i];
            if (entry->tex == oldTex) {
                newTex = TexEntryFindOrFree(newId);
                if (newTex == 0) {
                    return 0;
                }
                entry->tex = newTex;
                if (oldTex->refs != 0) {
                    oldTex->refs--;
                }
                newTex->refs++;
                ChrModelMarkStripsWalk((S2345F0 *)obj->tree, i);
                return 1;
            }
        }
    }
    return 0;
}

void TexEntriesPin(void) {
    s32 temp_v0;
    s32 var_a0;
    void *var_v1;

    temp_v0 = **(s32 **)0x1020C0;
    var_v1 = **(void ***)0x1020BC;
    if (temp_v0 > 0) {
        var_a0 = temp_v0;
        do {
            if ((*(s32 *)((u8 *)(var_v1) + 0) != 0xFFFFFFFF) && (*(u16 *)((u8 *)(var_v1) + 0x40) == 0)) {
                *(u16 *)((u8 *)(var_v1) + 0x40) = 0x1000U;
            }
            var_a0 -= 1;
            var_v1 += 0x44;
        } while (var_a0 != 0);
    }
}

void TexEntriesUnpin(void) {
    s32 temp_v0;
    s32 var_a0;
    void *var_v1;

    temp_v0 = **(s32 **)0x1020C0;
    var_v1 = **(void ***)0x1020BC;
    if (temp_v0 > 0) {
        var_a0 = temp_v0;
        do {
            if ((*(s32 *)((u8 *)(var_v1) + 0) != 0xFFFFFFFF) && (*(u16 *)((u8 *)(var_v1) + 0x40) == 0x1000)) {
                *(u16 *)((u8 *)(var_v1) + 0x40) = 0U;
            }
            var_a0 -= 1;
            var_v1 += 0x44;
        } while (var_a0 != 0);
    }
}

void FldDecompress(u8 *dst, u8 *src) {
    s32 size = (((src[0] << 24) | (src[1] << 16)) | (src[2] << 8)) | ((unsigned long long) src[3]);
    u8 *in = src + 4;
    u8 *start = dst;
    u8 *from;
    s32 bits = 0;
    s32 flags;
    s32 c;
    s32 n;
    while (dst < start + size) {
        if ((--bits) <= 0) {
            flags = *(in++);
            bits = 8;
        }
        c = *(in++);
        if (flags & 1) {
            n = (c & 3) + 2;
            from = (dst - (c >> 2)) - 1;
            do {
                *(dst++) = *(from++);
            }
            while ((--n) > 0);
        } else {
            *(dst++) = c;
        }
        flags >>= 1;
    }
}
