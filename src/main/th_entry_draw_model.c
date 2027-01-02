/* The renderer: drawing one entry of the draw list. What the match depends on: the mesh part is one loop level deeper than it looks (the
   do { ... break ... } while (0) round it), which weighs the strip loops' registers as on the disc;
   the tag helpers get the packet through a pointer set before the strips; and the box branch sets
   that pointer again, so the address in its loop is a copy of it. One tag helper with the slot as an
   argument does not match (3330): there is one for each slot. */
#include "common.h"

typedef struct {
    f32 m[16];
} Matrix;
typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    s32 w[4];
} Qword;
/* One light as the vector unit wants it. */
typedef struct {
    f32 near;
    f32 far;
    f32 angle;
    Vec *color;
    f32 dir[3];
} LightDef;
typedef struct {
    s32 count;
    LightDef *lights[7];
    Vec *ambient;
    Vec *specular;
    f32 power;
    f32 scale[3];
    Vec *eye;
} LightPacket;
/* The packet of the easy lighting: two rows. */
typedef struct {
    f32 v[8];
} EasyLight;
typedef union {
    s32 i[96];
    f32 f[96];
    u64 d[48];
    Qword q[24];
} Packet;
typedef struct {
    u32 color[3];
    s32 count;
    u32 *texture;
    u8 pad14[2];
    u8 wrapS;
    u8 wrapT;
    s32 flags;
    u32 blend;
    s32 kind;
    s32 heap;
    s32 prim;
} Mesh;
typedef struct {
    s32 flags;
    Matrix matrix;
    s32 view;
    s32 ambient;
    u16 format;
    u8 pad4E[2];
    s32 lightType;
    void *light;
    u8 pad58[0x10];
    Mesh *mesh;
} Model;
typedef struct {
    s32 count;
    s32 flags;
    u32 magic;
    s32 padC;
} Strip;
typedef struct {
    Strip *data;
    s32 unk4[3];
} HeapNode;

extern Packet thEntryDrawPacket;
extern HeapNode sysHeapNodes[];
extern u8 thPacketBuffer[];
extern LightPacket *thCurrentLightPacket;
extern EasyLight *thCurrentEasyLightPacket;
extern s32 thCnkDrawType;
extern s32 thCurrentScreenPacket;
extern u32 *thPacketTexId;
extern s32 njBlendDstMode;
extern s32 njBlendSrcMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern char D_003FD8C0[];
extern char D_003FD8E8[];
extern void scePrintf(char *, ...);
extern void vifUnpackBegin();
extern void vifUnpackAddQwords();
extern void vifUnpackEnd(s32);
extern void thScreenPacketSend(s32);
extern void vifAddFlusha(void);
extern void vifAddMscnt(void);
extern void njSetBlendFromAttr(u16);
extern s32 thTexBindFlags(s32, s32, s32);
extern void thTexBind(u32 *, void *, s32 *, s32, s32);
extern void thEntrySendGsState(Model *, Mesh *, s32);
extern void thEntryDrawPrimitive(Model *, s32);

#define SEND(data, size) \
    vifUnpackBegin(); \
    vifUnpackAddQwords(data, size); \
    vifUnpackEnd(0x6C); \
    vifAddFlusha(); \
    vifAddMscnt()
#define SEND_STRIP(head, data, size) \
    vifUnpackBegin(); \
    vifUnpackAddQwords(&thEntryDrawPacket, head); \
    vifUnpackAddQwords(data, size); \
    vifUnpackEnd(0x6C); \
    vifAddFlusha(); \
    vifAddMscnt()
#define LIGHT(n) thCurrentLightPacket->lights[n]
#define R(c) (((c) & 0xFF0000) >> 16)
#define G(c) (((c) & 0xFF00) >> 8)
#define B(c) ((c) & 0xFF)
#define SR(c) (((c) & 0xFF0000) << 8 >> 24)
#define SG(c) ((c) << 16 >> 24)
#define SB(c) ((c) << 24 >> 24)
#define C 0.00392157f
/* Write the GIF tag of a strip piece of n vertices into the packet, behind a three qword head. */
static inline void setStripTag4(Packet *pk, Model *m, Mesh *mesh, s32 n) {
    s32 prim;
    s32 kind = mesh->prim & 7;
    s32 flags = mesh->flags;
    s32 other = kind | 8;

    kind |= 0x18;
    prim = flags & 2 ? kind : other;
    if (flags & 4) {
        prim |= 0x40;
    }
    pk->d[4] = (n | 0x8000) | (1UL << 46)
        | (m->flags & 2 ? (u64)(prim | 0x20) << 47 : (u64)prim << 47) | (3UL << 60);
}

/* The same behind a two qword head. */
static inline void setStripTag2(Packet *pk, Model *m, Mesh *mesh, s32 n) {
    s32 prim;
    s32 kind = mesh->prim & 7;
    s32 flags = mesh->flags;
    s32 other = kind | 8;

    kind |= 0x18;
    prim = flags & 2 ? kind : other;
    if (flags & 4) {
        prim |= 0x40;
    }
    pk->d[2] = (n | 0x8000) | (1UL << 46)
        | (m->flags & 2 ? (u64)(prim | 0x20) << 47 : (u64)prim << 47) | (3UL << 60);
}

/* Draw one queued entry: its lights, matrix and colours, then its strips. */
void thEntryDraw(Model *m, s32 clip) {
    s32 size = 0;
    Packet *packet;
    s32 changed;
    Mesh *mesh;
    Strip *strip;
    s32 count;
    s32 i;
    s32 j;
    s32 left;
    s32 n;
    f32 *p;
    u32 c0, c1, c2;
    s32 c3;

    if (m == 0) {
        scePrintf(D_003FD8C0);
        return;
    }
    if (m->flags & 8) {
        thEntryDrawPrimitive(m, clip);
        return;
    }
    if (m->lightType != 0x12) {
        if (m->flags & 4) {
            if (m->lightType == 0x18) {
                if (thCurrentLightPacket != m->light) {
                    LightPacket *light = m->light;
                    Vec *ambient;
                    Vec *specular;
                    Vec *eye;

                    size = 0;
                    thEntryDrawPacket.i[0] = 0x1C;
                    thCurrentLightPacket = light;
                    size++;
                    p = (f32 *)&thEntryDrawPacket.q[size];
                    *p++ = (ambient = light->ambient)->x;
                    *p++ = ambient->y;
                    *p++ = ambient->z;
                    *(s32 *)p = light->count;
                    p++;
                    *p++ = (specular = light->specular)->x;
                    *p++ = specular->y;
                    *p++ = specular->z;
                    *p++ = light->power;
                    *p++ = (eye = light->eye)->x;
                    *p++ = eye->y;
                    *p++ = eye->z;
                    *p++ = 1.0f;
                    *p++ = light->scale[0];
                    *p++ = light->scale[1];
                    *p++ = light->scale[2];
                    *p++ = 1.0f;
                    size += 4;
                    for (i = 0; i < thCurrentLightPacket->count; i++) {
                        *p++ = LIGHT(i)->near;
                        *p++ = LIGHT(i)->far;
                        *p++ = LIGHT(i)->angle;
                        *p++ = 1.0f / (LIGHT(i)->far - LIGHT(i)->near);
                        size++;
                        *p++ = LIGHT(i)->color->x;
                        *p++ = LIGHT(i)->color->y;
                        *p++ = LIGHT(i)->color->z;
                        *p++ = 1.0f;
                        size++;
                        *p++ = LIGHT(i)->dir[0];
                        *p++ = LIGHT(i)->dir[1];
                        *p++ = LIGHT(i)->dir[2];
                        *p++ = 1.0f;
                        size++;
                    }
                    SEND(&thEntryDrawPacket, size);
                }
            } else {
                if (thCurrentLightPacket != m->light) {
                    size = 0;
                    thCurrentLightPacket = m->light;
                    if (m->lightType == 0x20) {
                        thEntryDrawPacket.i[0] = 0x24;
                        size++;
                    } else {
                        thEntryDrawPacket.i[0] = 0x24;
                        size++;
                    }
                    p = (f32 *)&thEntryDrawPacket.q[size];
                    *p++ = thCurrentLightPacket->ambient->x;
                    *p++ = thCurrentLightPacket->ambient->y;
                    *p++ = thCurrentLightPacket->ambient->z;
                    *(s32 *)p = thCurrentLightPacket->count;
                    p++;
                    *p++ = thCurrentLightPacket->specular->x;
                    *p++ = thCurrentLightPacket->specular->y;
                    *p++ = thCurrentLightPacket->specular->z;
                    *p++ = thCurrentLightPacket->power;
                    *p++ = thCurrentLightPacket->scale[0];
                    *p++ = thCurrentLightPacket->scale[1];
                    *p++ = thCurrentLightPacket->scale[2];
                    *p++ = 1.0f;
                    size += 3;
                    for (i = 0; i < thCurrentLightPacket->count; i++) {
                        *p++ = LIGHT(i)->near;
                        *p++ = LIGHT(i)->far;
                        *p++ = LIGHT(i)->angle;
                        *p++ = 1.0f / (LIGHT(i)->far - LIGHT(i)->near);
                        *p++ = LIGHT(i)->color->x;
                        *p++ = LIGHT(i)->color->y;
                        *p++ = LIGHT(i)->color->z;
                        *p++ = 1.0f;
                        *p++ = LIGHT(i)->dir[0];
                        *p++ = LIGHT(i)->dir[1];
                        *p++ = LIGHT(i)->dir[2];
                        *p++ = 1.0f;
                        size += 3;
                    }
                    SEND(&thEntryDrawPacket, size);
                }
            }
        } else if (thCnkDrawType == 0x16) {
            if (thCurrentEasyLightPacket != m->light) {
                thCurrentEasyLightPacket = m->light;
                thEntryDrawPacket.i[0] = 0xE;
                *(EasyLight *)&thEntryDrawPacket.q[1] = *thCurrentEasyLightPacket;
                SEND(&thEntryDrawPacket, 3);
            }
        } else {
            if (thCurrentEasyLightPacket != m->light) {
                thCurrentEasyLightPacket = m->light;
                thEntryDrawPacket.i[0] = 0xE;
                *(EasyLight *)&thEntryDrawPacket.q[1] = *thCurrentEasyLightPacket;
                SEND(&thEntryDrawPacket, 3);
            }
        }
    }
    if (size >= 20) {
        scePrintf(D_003FD8E8, size);
    }
    size = 0;
    thEntryDrawPacket.i[0] = 4;
    size++;
    *(Matrix *)&thEntryDrawPacket.q[size] = m->matrix;
    size += 4;
    if (thCurrentScreenPacket != m->view) {
        thCurrentScreenPacket = m->view;
        changed = 1;
        thEntryDrawPacket.i[1] = 1;
    } else {
        thEntryDrawPacket.i[1] = 0;
        changed = 0;
    }
    vifUnpackBegin();
    vifUnpackAddQwords(&thEntryDrawPacket, size);
    vifUnpackEnd(0x6C);
    if (changed) {
        thScreenPacketSend(thCurrentScreenPacket);
    }
    vifAddFlusha();
    vifAddMscnt();
    do {
        mesh = m->mesh;
        if (mesh == 0) {
            break;
        }
        if (m->flags & 0x40) {
            njSetBlendFromAttr(m->format);
        } else {
            u32 blend = mesh->blend;
            njBlendSrcMode = (blend >> 4) & 0xF;
            njBlendDstMode = blend & 0xF;
        }
        if (((mesh->flags >> 2) & 1) != clip) {
            if (clip) {
                mesh->flags |= 4;
            } else {
                mesh->flags &= 0xFFFFFFFB;
            }
        }
        thEntryDrawPacket.i[0] = 0x14;
        thEntryDrawPacket.i[1] = (m->flags >> 4) & 1;
        thEntryDrawPacket.i[2] = (m->flags >> 5) & 1;
        c0 = mesh->color[0];
        c1 = mesh->color[1];
        c2 = mesh->color[2];
        c3 = m->ambient;
        thEntryDrawPacket.f[4] = (s32)R(c0) * C;
        thEntryDrawPacket.f[5] = (s32)G(c0) * C;
        thEntryDrawPacket.f[6] = (s32)B(c0) * C;
        thEntryDrawPacket.f[7] = (s32)(c0 >> 25) * (1.0f / 128.0f);
        thEntryDrawPacket.f[8] = (s32)R(c1) * C;
        thEntryDrawPacket.f[9] = (s32)G(c1) * C;
        thEntryDrawPacket.f[10] = (s32)B(c1) * C;
        thEntryDrawPacket.f[11] = (s32)(c1 >> 25) * (1.0f / 128.0f);
        thEntryDrawPacket.f[12] = (s32)R(c2) * C;
        thEntryDrawPacket.f[13] = (s32)G(c2) * C;
        thEntryDrawPacket.f[14] = (s32)B(c2) * C;
        thEntryDrawPacket.f[15] = (s32)(c2 >> 25) * (1.0f / 128.0f);
        thEntryDrawPacket.f[16] = SR(c3) * 0.01f;
        thEntryDrawPacket.f[17] = SG(c3) * 0.01f;
        thEntryDrawPacket.f[18] = SB(c3) * 0.01f;
        thEntryDrawPacket.f[19] = (c3 >> 24) * 0.01f;
        SEND(&thEntryDrawPacket, 5);
        if (mesh->flags & 2) {
            u32 *texture = mesh->texture;

            if (texture != (u32 *)-2 && texture != thPacketTexId) {
                s32 full;
                u32 fmt;
                size = 0;
                thPacketTexId = texture;
                fmt = *texture;
                njTexClamp = mesh->wrapS;
                njTexFlip = mesh->wrapT;
                full = 1;
                if (fmt == 0x22814 || fmt == 0x22815) { full = 0; }
                thTexBind(thPacketTexId, thPacketBuffer, &size, 0, thTexBindFlags(mesh->flags & 4, full, 0));
            }
        }
        thEntrySendGsState(m, mesh, clip);
        packet = &thEntryDrawPacket;
        count = mesh->count;
        strip = sysHeapNodes[mesh->heap].data;
        for (i = 0; i < count; i++) {
            u8 *data;
            f32 sign;

            data = (u8 *)(strip + 1);
            if (strip->magic != 0x56545848) {
                return;
            }
            if (mesh->kind == 0xC) {
                u8 *v = data;
                s32 lit;

                left = strip->count;
                if (m->lightType == 0x18 || m->lightType == 0x20 || m->lightType == 0x22) {
                    lit = 1;
                } else {
                    lit = 0;
                }
                thEntryDrawPacket.i[0] = 0xC;
                thEntryDrawPacket.i[1] = m->lightType;
                sign = 1.0f;
                if (strip->flags & 2) {
                    sign = -1.0f;
                }
                thEntryDrawPacket.i[3] = (mesh->flags >> 3) & 1;
                thEntryDrawPacket.f[2] = sign;
                thEntryDrawPacket.i[4] = (m->flags >> 4) & 1;
                thEntryDrawPacket.i[5] = (m->flags >> 5) & 1;
                thEntryDrawPacket.i[6] = lit;
                thEntryDrawPacket.d[5] = 0x412;
                while (left > 0) {
                    n = left;
                    if (left >= 70) {
                        n = 70;
                    }
                    setStripTag4(packet, m, mesh, n);
                    SEND_STRIP(3, v, n * 3);
                    left += 3 - n;
                    v += n * 0x30 - 0x90;
                    if (left <= 3) {
                        left = 0;
                    }
                }
                data += strip->count * 0x30;
            } else if (mesh->kind == 0xA || mesh->kind == 8) {
                u8 *v = data;

                left = strip->count;
                thEntryDrawPacket.i[0] = mesh->kind;
                thEntryDrawPacket.i[1] = m->lightType;
                sign = 1.0f;
                if (strip->flags & 2) {
                    sign = -1.0f;
                }
                thEntryDrawPacket.i[3] = (mesh->flags >> 3) & 1;
                thEntryDrawPacket.f[2] = sign;
                thEntryDrawPacket.d[3] = 0x412;
                while (left > 0) {
                    n = left;
                    if (left >= 70) {
                        n = 70;
                    }
                    setStripTag2(packet, m, mesh, n);
                    SEND_STRIP(2, v, n * 3);
                    left += 3 - n;
                    v += n * 0x30 - 0x90;
                    if (left <= 3) {
                        left = 0;
                    }
                }
                data += strip->count * 0x30;
            } else if (mesh->kind == 6 || mesh->kind == 0x26) {
                u8 *start = data;

                left = strip->count;
                thEntryDrawPacket.i[0] = mesh->kind;
                thEntryDrawPacket.i[1] = m->lightType;
                sign = 1.0f;
                if (strip->flags & 2) {
                    sign = -1.0f;
                }
                thEntryDrawPacket.i[3] = (mesh->flags >> 3) & 1;
                thEntryDrawPacket.f[2] = sign;
                thEntryDrawPacket.d[3] = 0x412;
                while (left > 0) {
                    n = left;
                    if (left >= 70) {
                        n = 70;
                    }
                    setStripTag2(packet, m, mesh, n);
                    SEND_STRIP(2, data, n * 2);
                    left += 3 - n;
                    data += (n - 3) * 0x20;
                    if (left <= 3) {
                        left = 0;
                    }
                }
                data = start + strip->count * 0x20;
            } else if (mesh->kind == 0x1000) {
                u8 *v = data;
                s32 boxes = strip->count;

                packet = &thEntryDrawPacket;
                packet->i[0] = 8;
                packet->i[1] = 0x12;
                packet->f[2] = 1.0f;
                packet->i[3] = 0;
                packet->d[3] = 0x412;
                for (j = 0; j < boxes; j++) {
                    thEntryDrawPacket.d[2] = 0x3025C00000008003;
                    SEND_STRIP(2, v, 9);
                    v += 0x90;
                }
                data += strip->count * 0x90;
            }
            if (strip->flags & 1) {
                return;
            }
            strip = (Strip *)data;
        }
    } while (0);
}
