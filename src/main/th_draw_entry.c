/* The renderer: the queue of draw entries and their state. */
#include "th_render.h"

extern s32 njFogEnabled;
extern s32 njCnkBlendMode;
extern s32 njConstantMaterialPacked;
extern u32 njControl3DFlags;
extern s32 njControl3DToggleBits;
extern s16 njConstantAttrAnd, njConstantAttrOr;
extern s32 thCurrentScreenPacket;
extern s32 thCnkDrawType;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern ThModelCache *thCurrentModelCache;
extern ThDrawEntry thDrawEntries[];
extern s32 thDrawEntryCount;
extern ThDrawEntry *thOpaqueEntries[];
extern s32 thOpaqueEntryCount;
extern ThDrawEntry *thModifierEntries[];
extern s32 thModifierEntryCount;
extern ThDrawEntry *thTransEntries[];
extern s32 thTransEntryCount;
extern s32 thCnkForceDoubleSide;
extern void njCalcPoint(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern void scePrintf(const char *, ...);

/* Copy the current matrix and drawing state into an entry; with `sorted`, also
 * the model's centre in view space, which translucent entries are sorted by. */
void thDrawEntrySetState(ThDrawEntry *entry, s32 sorted) {
    if (njFogEnabled != 0) {
        entry->flags |= 2;
    }
    if (njControl3DFlags & 0x10) {
        entry->flags |= 0x10;
    }
    if (njControl3DFlags & 0x20) {
        entry->flags |= 0x20;
    }
    if (njControl3DFlags & 0x8000) {
        entry->flags |= 0x40;
        entry->blendMode = njCnkBlendMode;
    }
    memcpy(entry->matrix, njCurrentMatrix, sizeof(entry->matrix));
    entry->screenPacket = thCurrentScreenPacket;
    entry->drawType = thCnkDrawType;
    entry->constantMaterial = njConstantMaterialPacked;
    if ((thCnkDrawType == 0x16) || (thCnkDrawType == 0x1E)) {
        entry->lightPacket = thCurrentEasyLightPacket;
        entry->flags &= ~4;
    } else {
        entry->lightPacket = thCurrentLightPacket;
        entry->flags |= 4;
    }
    if (sorted != 0) {
        NJS_CNK_MODEL *model = thCurrentModelCache->model;

        entry->pos.x = model->center.x;
        entry->pos.y = model->center.y;
        entry->pos.z = model->center.z;
        njCalcPoint(0, &entry->pos, &entry->pos);
    }
}

/* Take a draw entry for the opaque list (at most 1600 entries in all). */
ThDrawEntry *__th_drawentry_opaque(void) {
    ThDrawEntry *entry;

    if (thDrawEntryCount >= 0x640) {
        scePrintf(STR_003FDBB0, thDrawEntryCount);
        return thOpaqueEntries[0];
    }
    if (thOpaqueEntryCount >= 0x4B0) {
        scePrintf(STR_003FDBE0, thOpaqueEntryCount);
        return thOpaqueEntries[0x4B0 - 1];
    }
    entry = &thDrawEntries[thDrawEntryCount++];
    thOpaqueEntries[thOpaqueEntryCount++] = entry;
    entry->flags = 1;
    return entry;
}

/* Take a draw entry for the modifier volume list. */
ThDrawEntry *__th_drawentry_modifier(void) {
    ThDrawEntry *entry;

    if (thDrawEntryCount >= 0x640) {
        scePrintf(STR_003FDC10, thDrawEntryCount);
        return thModifierEntries[0];
    }
    if (thModifierEntryCount >= 0x12C) {
        scePrintf(STR_003FDC40, thModifierEntryCount);
        return thModifierEntries[0x12C - 1];
    }
    entry = &thDrawEntries[thDrawEntryCount++];
    thModifierEntries[thModifierEntryCount++] = entry;
    entry->flags = 1;
    return entry;
}

/* Take a draw entry for the translucent list, or for the modifier list if the
 * 3D control says so. */
ThDrawEntry *__th_drawentry_trans(void) {
    ThDrawEntry *entry;

    if ((njControl3DToggleBits & 0x300000) == 0x100000) {
        entry = __th_drawentry_modifier();
        entry->flags |= 0x80;
        return entry;
    }
    if (thDrawEntryCount >= 0x640) {
        scePrintf(STR_003FDC70, thDrawEntryCount);
        return thTransEntries[0];
    }
    if (thTransEntryCount >= 1000) {
        scePrintf(STR_003FDC98, thTransEntryCount);
        return thTransEntries[1000 - 1];
    }
    entry = &thDrawEntries[thDrawEntryCount++];
    thTransEntries[thTransEntryCount++] = entry;
    entry->flags = 1;
    return entry;
}

/* Queue each strip of the current model's cache as an opaque or translucent
 * entry. */
void thCnkStripEntries(void) {
    ThStripNode *node;

    for (node = thCurrentModelCache->nodes; node != 0; node = node->next) {
        s32 attr = node->attr;
        ThDrawEntry *entry;

        if (njControl3DFlags & 0x800) {
            attr = (s16)(attr & njConstantAttrAnd) | njConstantAttrOr;
        }
        attr >>= 8;
        /* attr now holds the strip's NJD_FST bits: 0x40 environment mapping,
         * 8 use alpha, 0x10 double sided */
        if (attr & 0x40) {
            node->flags |= 0x200;
        }
        if (attr & 8) {
            node->flags |= 4;
            entry = __th_drawentry_trans();
        } else {
            node->flags &= ~4;
            entry = __th_drawentry_opaque();
        }
        if (attr & 0x10) {
            node->flags |= 8;
        } else {
            node->flags &= ~8;
        }
        if (thCnkDrawType == 0x18) {
            if (thCnkForceDoubleSide != 0) {
                node->flags |= 8;
            } else {
                node->flags &= ~8;
            }
        }
        thDrawEntrySetState(entry, ((s32)node->flags >> 2) & 1);
        if ((thCurrentModelCache->flags & 0x200) && (node->flags & 4)) {
            entry->flags |= 0x100;
        }
        entry->node = node;
        entry->count = 1;
    }
}

/* The strip flag is the 0x8000 bit of the word that follows a 0x40..0x7F
 * list entry; walk the list to the end. */
s32 thCnkPlistHasStripFlag80(NJS_CNK_MODEL *model) {
    s16 *p;
    s32 head;
    s32 word;
    short new_var;

    new_var = 0;
    p = model->plist;
    if (p != 0) {
        head = *p;
        if (head != NJD_ENDOFF) {
            word = head;
            do {
                head &= 0xFF;
                if (head < NJD_TINYOFF) {
                    p += 1;
                } else {
                    if (head < NJD_MATOFF) {
                        p += 2;
                    } else {
                        p += 1;
                        if (head >= NJD_STRIPOFF && (word & 0x8000)) {
                            return 1;
                        }
                        p = (p + *p) + 1;
                    }
                    do {
                    } while (new_var);
                }
                word = *(u16 *)p;
                head = word << 16;
                head = head >> 16;
            } while (head != NJD_ENDOFF);
        }
    }
    return new_var;
}
