#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s16 glyph;
    u8 pad16[2];
    u32 flags;
} Node;

typedef struct {
    s32 unk0;
    s32 count;
    Node *nodes;
    u32 flags;
} Ctx;

extern Ctx *thCurrentModelCache;
extern u32 thPacketTexId;
extern s32 thPlistCacheDepth;
extern s16 *thCachedPlists[];
extern s32 thModifierVolumeSet;
extern char D_003FD708[];
extern char D_003FD730[];
extern char D_003FD758[];
extern s32 thCnkSetTextureAttr(u16, s32);
extern u32 thTexListGetNum(u32);
extern void njSetBlendFromAttr(u16);
extern void njCnkSetDiffuse(u32);
extern void njCnkSetAmbient(u32);
extern void njCnkSetSpecular(u32);
extern void thModifierVolumeGenerate(s16 *);
extern Node *entry_strip_header(Node *);
extern void thStripGenerate(Node *, s32, f32, s16 *, s32);
extern void scePrintf(char *, ...);

/* Carry out a polygon list: state changes and runs of polygons. */
void thCnkPlistDraw(s16 *list, s32 clip) {
    s32 op;
    s32 code;
    s32 length;
    s32 type;
    s32 texture;
    s16 *strips;
    Node *node;
    f32 scale;

    while ((op = *list++) != 0xFF) {
        code = op & 0xFF;
        if (code < 8) {
            if (code == 4) {
                op = (op >> 8) & 0xFF;
                thPlistCacheDepth++;
                thCachedPlists[op] = list;
                thCurrentModelCache->flags |= 0x20;
                break;
            } else if (code == 5) {
                op = (op >> 8) & 0xFF;
                thCnkPlistDraw(thCachedPlists[op], clip);
                if (--thPlistCacheDepth < 0) {
                    for (;;) {
                    }
                }
            }
        } else if (code < 16) {
            if (code == 8) {
                s32 n = *list++;

                thCnkSetTextureAttr(op, n);
                thPacketTexId = thTexListGetNum(n & 0xFFFF1FFF);
            }
        } else if (code < 32) {
            length = *list++;
            if (code == 0x17) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
                njCnkSetAmbient(*(u32 *)(list + 2));
                njCnkSetSpecular(*(u32 *)(list + 4));
            } else if (code == 0x11) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
            } else if (code == 0x12) {
                njSetBlendFromAttr(op);
                njCnkSetAmbient(*(u32 *)list);
            } else if (code == 0x13) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
                njCnkSetAmbient(*(u32 *)(list + 2));
            } else if (code == 0x14) {
                njSetBlendFromAttr(op);
                njCnkSetSpecular(*(u32 *)list);
            } else if (code == 0x15) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
                njCnkSetSpecular(*(u32 *)(list + 2));
            } else {
                scePrintf(D_003FD708, code);
            }
            list += length;
        } else if (code < 64) {
            length = *list++;
            if (code == 0x38) {
                thCurrentModelCache->flags |= 0x10;
                if (thModifierVolumeSet == 0) {
                    thModifierVolumeSet = 1;
                    thModifierVolumeGenerate(list);
                }
            } else {
                scePrintf(D_003FD730, code);
            }
            list += length;
        } else {
            length = *(u16 *)list++;
            type = op;
            texture = *list++;
            if (op & 0x8000) {
                type = op & 0x7FFF;
                thCurrentModelCache->flags |= 0x320;
            }
            node = entry_strip_header(thCurrentModelCache->nodes);
            thCurrentModelCache->count++;
            if (thCurrentModelCache->nodes == 0) {
                thCurrentModelCache->nodes = node;
            }
            node->glyph = type;
            if (code == 0x40) {
                scale = 1.0f;
            } else if ((u32)(code - 0x41) < 2) {
                node->flags |= 2;
                scale = 1.0f / 1023.0f;
                if (code == 0x41) {
                    scale = 0.0039215698f;
                }
            } else {
                scePrintf(D_003FD758, code);
            }
            thStripGenerate(node, texture, scale, list, clip);
            list += length - 1;
        }
    }
}
