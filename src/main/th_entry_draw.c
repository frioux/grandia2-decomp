/* The renderer: drawing one queued polygon entry. */
#include "th_render.h"

/* what thEntryDrawPrimitive sends ahead of the prebuilt packet */
typedef struct {
    s32 command;
    s32 screenChanged;
    s32 pad[2];
    s32 matrix[16];
} ThEntryPacket;

extern ThQword thPacketBuffer[];
extern ThEntryPacket thEntryPacket;
extern s32 thCurrentScreenPacket;
extern s32 thPacketTexId;
extern s32 njBlendDstMode;
extern s32 njBlendSrcMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern void th_alphablend(ThQword *);
extern u64 gsGetZbufPage(void);
extern void vifDirectSend(ThQword *, s32);
extern void scePrintf(const char *, ...);
extern void vifUnpackBegin(void);
extern void vifUnpackAddQwords(void *, s32);
extern void vifUnpackEnd(s32);
extern void thScreenPacketSend(s32);
extern void vifAddFlusha(void);
extern void vifAddMscnt(void);
extern void njSetBlendFromAttr(u16);
extern void thTexBind(s32, ThQword *, s32 *, s32, s32);
extern void thStripNodeFree(ThStripNode *);

/* Send the GS registers a prebuilt entry is drawn with: the test, TEXA, the
 * blend and the Z buffer (not written for translucent strips). */
void thEntrySendGsState(ThDrawEntry *entry, ThStripNode *node, s32 modifier) {
    ThQword *packet = thPacketBuffer;
    ThQword *texa = &packet[2];
    ThQword *zbuf;
    s32 count;
    u64 noZWrite;
    u64 zbp;
    u64 value;
    s32 nloop;

    nloop = node->flags & 4 ? 6 : 4;
    packet->d[0] = nloop | (1UL << 15) | (1UL << 60);
    packet[0].d[1] = 0xE;
    packet[1].d[1] = 0x47;
    packet[1].d[0] = 0x5000D;
    texa->d[1] = 0x3B;
    texa->w[1] = 0x80;
    texa->w[0] = modifier ? 0 : 0x80;
    packet[3].d[1] = 0x1A;
    packet[3].d[0] = 1;
    count = 4;
    if (node->flags & 4) {
        count = 6;
        th_alphablend(packet + 4);
        packet[5].d[0] = 0;
        packet[5].d[1] = 0x4A;
        noZWrite = 1;
    } else {
        noZWrite = 0;
    }
    if (entry->flags & 0x80) {
        noZWrite = 0;
    }
    if (entry->flags & 0x100) {
        noZWrite = 1;
    }
    zbuf = &thPacketBuffer[count];
    zbuf->d[1] = 0x4E;
    zbp = gsGetZbufPage();
    value = (noZWrite << 32) | 0x3A000000;
    zbuf->d[0] = zbp | value;
    vifDirectSend(thPacketBuffer, ++count);
}

/* the flags argument of thTexBind
 * matching quirk: the second arm repeats `trans != 0`; `: flags` leaves other
 * registers */
s32 thTexBindFlags(s32 trans, s32 filter, s32 reload) {
    s32 flags = trans != 0;

    flags = filter != 0 ? flags | 2 : trans != 0;
    return reload != 0 ? flags | 4 : flags;
}

/* Draw an entry whose strip is already a VIF packet, then free the strip. */
void thEntryDrawPrimitive(ThDrawEntry *entry, s32 clip) {
    s32 qwords = 0;
    s32 screenChanged;
    ThStripNode *node;
    u32 flags;
    ThQword *data;
    s32 left;
    s32 i;
    if (entry == 0) {
        scePrintf(STR_003FD878);
    }
    thEntryPacket.command = 4;
    memcpy(thEntryPacket.matrix, entry->matrix, sizeof(entry->matrix));
    qwords = 5;
    if (thCurrentScreenPacket != entry->screenPacket) {
        thCurrentScreenPacket = entry->screenPacket;
        screenChanged = 1;
        thEntryPacket.screenChanged = 1;
    } else {
        thEntryPacket.screenChanged = 0;
        screenChanged = 0;
    }
    vifUnpackBegin();
    vifUnpackAddQwords(&thEntryPacket, qwords);
    vifUnpackEnd(0x6C);
    if (screenChanged) {
        thScreenPacketSend(thCurrentScreenPacket);
    }
    vifAddFlusha();
    vifAddMscnt();
    node = entry->node; /* prebuilt: its `strips` counts the packet's quadwords */
    if (entry->flags & 0x40) {
        njSetBlendFromAttr(entry->blendMode);
    } else {
        u32 blend = node->blend;
        njBlendSrcMode = (blend >> 4) & 0xF;
        njBlendDstMode = blend & 0xF;
    }
    flags = node->flags;
    if (((((s32) flags) >> 2) & 1) != clip) {
        scePrintf(STR_003FD8A0, (((s32) flags) >> 2) & 1, clip);
        if (clip) {
            flags = node->flags |= 4;
        } else {
            flags = node->flags &= ~4;
        }
    }
    if (flags & 2) {
        u32 texture = node->texture;
        if ((texture != 0xFFFFFFFE) && (texture != thPacketTexId)) {
            thPacketTexId = texture;
            qwords = 0;
            njTexClamp = node->clamp;
            njTexFlip = node->flip;
            thTexBind(thPacketTexId, thPacketBuffer, &qwords, 0, thTexBindFlags(node->flags & 4, 1, 0));
        }
    }
    thEntrySendGsState(entry, node, clip);
    data = node->data;
    if (node->flags & 0x100) {
        vifUnpackBegin();
        vifUnpackAddQwords(data, 10);
        vifUnpackEnd(0x6C);
        vifAddFlusha();
        vifAddMscnt();
    } else if (entry->count == 1) {
        vifUnpackBegin();
        vifUnpackAddQwords(data, node->strips);
        vifUnpackEnd(0x6C);
        vifAddFlusha();
        vifAddMscnt();
    } else {
        left = node->strips;
        for (i = 0; i < entry->count; i++) {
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
            data += n;
        }
    }
    thStripNodeFree(entry->node);
}
