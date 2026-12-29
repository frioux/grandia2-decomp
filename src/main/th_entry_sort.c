/* The renderer: sorting and drawing the opaque and translucent entries. */
#include "th_render.h"

extern ThDrawEntry *thOpaqueEntries[];
extern s32 thOpaqueEntryCount;
extern ThDrawEntry *thModifierEntries[];
extern s32 thModifierEntryCount;
extern ThDrawEntry *thTransEntries[];
extern s32 thTransEntryCount;
extern NJS_ARGB njConstantMaterial;
extern void thEntryDrawPrimitive(ThDrawEntry *, s32);
extern void thEntryDraw(ThDrawEntry *, s32);
extern void thPolygonEntryDraw(ThPolygonEntry *);

/* Draw the opaque list; flag 8 marks the entries with a prebuilt packet. */
void thOpaqueEntriesDraw(void) {
    ThDrawEntry **next = thOpaqueEntries;
    s32 i;

    for (i = 0; i < thOpaqueEntryCount; i++, next++) {
        ThDrawEntry *entry = *next;

        if (entry->flags & 8) {
            thEntryDrawPrimitive(entry, 0);
        } else {
            thEntryDraw(entry, 0);
        }
    }
}

/* draw the modifier volume list */
void thModifierEntriesDraw(void) {
    ThDrawEntry **next = thModifierEntries;
    s32 i;

    for (i = 0; i < thModifierEntryCount; i++) {
        thEntryDraw(*next++, 1);
    }
}

/* sort entries by view depth, farthest first */
void thTransEntriesQuickSort(ThDrawEntry **entries, s32 low, s32 high) {
    f32 pivot = entries[(low + high) >> 1]->pos.z;
    s32 i = low;
    s32 j = high;

    while (i <= j) {
        while (entries[i]->pos.z > pivot) {
            i++;
        }
        while (entries[j]->pos.z < pivot) {
            j--;
        }
        if (i <= j) {
            ThDrawEntry *t = entries[i];

            entries[i] = entries[j];
            entries[j] = t;
            i++;
            j--;
        }
    }
    if (low < j) {
        thTransEntriesQuickSort(entries, low, j);
    }
    if (i < high) {
        thTransEntriesQuickSort(entries, i, high);
    }
}

/* sort the translucent list */
void thTransEntriesSort(void) {
    s32 count = thTransEntryCount;

    if (count >= 2) {
        thTransEntriesQuickSort(thTransEntries, 0, count - 1);
    }
}

/* draw a list of polygons in order */
void thPolygonEntriesDraw(ThPolygonEntry **polygons, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        thPolygonEntryDraw(polygons[i]);
    }
}

/* Draw the translucent entries and polygons, both sorted, merged by depth. */
void thTransDraw(ThDrawEntry **entries, s32 entryCount, ThPolygonEntry **polygons, s32 polygonCount) {
    s32 p = 0;
    s32 e = 0;
    s32 morePolygons = p < polygonCount;
    s32 moreEntries = e < entryCount;
    f32 entryDepth;
    f32 polygonDepth;

    while (1) {
        s32 have = 0;

        if (moreEntries) {
            have = 1;
            entryDepth = entries[e]->pos.z;
        }
        if (morePolygons) {
            have |= 2;
            polygonDepth = polygons[p]->z;
            polygonDepth = 65535.0f - polygonDepth;
        }
        if (have == 3) {
            if (polygonDepth <= entryDepth) {
                while (polygonDepth <= entryDepth) {
                    thEntryDraw(entries[e], 1);
                    e++;
                    moreEntries = e < entryCount;
                    if (moreEntries) {
                        entryDepth = entries[e]->pos.z;
                    } else {
                        break;
                    }
                }
            } else {
                while (entryDepth < polygonDepth) {
                    thPolygonEntryDraw(polygons[p]);
                    p++;
                    morePolygons = p < polygonCount;
                    if (morePolygons) {
                        polygonDepth = polygons[p]->z;
                        polygonDepth = 65535.0f - polygonDepth;
                    } else {
                        break;
                    }
                }
            }
        } else if (have == 1) {
            while (moreEntries) {
                thEntryDraw(entries[e], 1);
                e++;
                moreEntries = e < entryCount;
            }
            break;
        } else if (have == 2) {
            while (morePolygons) {
                thPolygonEntryDraw(polygons[p]);
                p++;
                morePolygons = p < polygonCount;
            }
            break;
        } else {
            break;
        }
    }
}

/* Move polygons[last + 1] towards the front while it is nearer in front of its
 * neighbour.
 * matching quirk: `count` is unused; the caller passes it */
void thPolygonEntriesSortPass(ThPolygonEntry **polygons, s32 last, s32 count) {
    s32 i;

    for (i = last; i >= 0; i--) {
        ThPolygonEntry *a = polygons[i];
        ThPolygonEntry *b = polygons[i + 1];

        if (b->z < a->z) {
            polygons[i] = b;
            polygons[i + 1] = a;
        }
    }
}

/* insertion sort of the translucent polygons by depth */
void thPolygonEntriesSort(ThPolygonEntry **polygons, s32 count) {
    s32 i;

    if (count != 0) {
        for (i = 0; i <= count - 2; i++) {
            if (!(polygons[i]->z <= polygons[i + 1]->z)) {
                thPolygonEntriesSortPass(polygons, i, count);
            }
        }
    }
}

/* njConstantMaterial as bytes; alpha is halved for the GS */
s32 thConstantMaterialColor(u8 *r, u8 *g, u8 *b, u8 *a) {
    *r = njConstantMaterial.r * 255.0f;
    *g = njConstantMaterial.g * 255.0f;
    *b = njConstantMaterial.b * 255.0f;
    if (0.0f < njConstantMaterial.a) {
        *a = njConstantMaterial.a * 128.0f;
    } else {
        *a = 0;
    }
    return 1;
}
