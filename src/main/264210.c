#include "common.h"

s32 thTexBindFlags(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    temp_v0_2 = arg0 != 0;
    temp_v0_2 = (arg1 != 0) ? (temp_v0_2 | 2) : (arg0 != 0);
    temp_v0 = temp_v0_2;
    return (arg2 != 0) ? (temp_v0 | 4) : (temp_v0);
}

typedef struct  {
    f32 m[16];
} Matrix;
typedef struct  {
    s32 command;
    s32 changed;
    u8 pad8[8];
    Matrix matrix;
} Packet;
typedef struct  {
    u8 pad0[0xC];
    s32 count;
    u32 texture;
    u8 pad14[2];
    u8 wrapS;
    u8 wrapT;
    u32 flags;
    u32 clamp;
    u8 pad20[0x10];
    u8 *data;
} Mesh;
typedef struct  {
    u32 flags;
    Matrix matrix;
    s32 view;
    u8 pad48[4];
    u16 format;
    u8 pad4E[0x16];
    s32 batches;
    Mesh *mesh;
} Model;
extern Packet thEntryPacket;
extern u8 thPacketBuffer[];
extern s32 thCurrentScreenPacket;
extern s32 thPacketTexId;
extern s32 njBlendDstMode;
extern s32 njBlendSrcMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern char D_003FD878[];
extern char D_003FD8A0[];
extern void scePrintf(char *, ...);
extern void vifUnpackBegin();
extern void vifUnpackAddQwords();
extern void vifUnpackEnd(s32);
extern void thScreenPacketSend(s32);
extern void vifAddFlusha(void);
extern void vifAddMscnt(void);
extern void njSetBlendFromAttr(u16);
extern s32 thTexBindFlags(s32, s32, s32);
extern void thTexBind(s32, void *, s32 *, s32, s32);
extern void thEntrySendGsState(Model *, Mesh *, s32);
extern void thStripNodeFree(Mesh *);

void thEntryDrawPrimitive(Model *m, s32 clip) {
    s32 size = 0;
    s32 changed;
    Mesh *mesh;
    u32 flags;
    u8 *data;
    s32 left;
    s32 i;
    if (m == 0) {
        scePrintf(D_003FD878);
    }
    thEntryPacket.command = 4;
    thEntryPacket.matrix = m->matrix;
    size = 5;
    if (thCurrentScreenPacket != m->view) {
        thCurrentScreenPacket = m->view;
        changed = 1;
        thEntryPacket.changed = 1;
    } else {
        thEntryPacket.changed = 0;
        changed = 0;
    }
    vifUnpackBegin();
    vifUnpackAddQwords(&thEntryPacket, size);
    vifUnpackEnd(0x6C);
    if (changed) {
        thScreenPacketSend(thCurrentScreenPacket);
    }
    vifAddFlusha();
    vifAddMscnt();
    mesh = m->mesh;
    if (m->flags & 0x40) {
        njSetBlendFromAttr(m->format);
    } else {
        u32 clamp = mesh->clamp;
        njBlendSrcMode = (clamp >> 4) & 0xF;
        njBlendDstMode = clamp & 0xF;
    }
    flags = mesh->flags;
    if (((((s32) flags) >> 2) & 1) != clip) {
        scePrintf(D_003FD8A0, (((s32) flags) >> 2) & 1, clip);
        if (clip) {
            flags = mesh->flags |= 4;
        } else {
            flags = mesh->flags &= 0xFFFFFFFB;
        }
    }
    if (flags & 2) {
        u32 texture = mesh->texture;
        if ((texture != 0xFFFFFFFE) && (texture != thPacketTexId)) {
            thPacketTexId = texture;
            size = 0;
            njTexClamp = mesh->wrapS;
            njTexFlip = mesh->wrapT;
            thTexBind(thPacketTexId, thPacketBuffer, &size, 0, thTexBindFlags(mesh->flags & 4, 1, 0));
        }
    }
    thEntrySendGsState(m, mesh, clip);
    data = mesh->data;
    if (mesh->flags & 0x100) {
        vifUnpackBegin();
        vifUnpackAddQwords(data, 10);
        vifUnpackEnd(0x6C);
        vifAddFlusha();
        vifAddMscnt();
    } else
        if (m->batches == 1) {
        vifUnpackBegin();
        vifUnpackAddQwords(data, mesh->count);
        vifUnpackEnd(0x6C);
        vifAddFlusha();
        vifAddMscnt();
    } else {
        left = mesh->count;
        for (i = 0; i < m->batches; i++) {
            s32 n;

            if (left >= 0xD2) {
                n = 0xD4;
                left -= 0xD4;
            } else {
                n = left;
            }
            vifUnpackBegin();
            vifUnpackAddQwords(data, n);
            vifUnpackEnd(0x6C);
            vifAddFlusha();
            vifAddMscnt();
            data += n * 16;
        }
    }
    thStripNodeFree(m->mesh);
}
