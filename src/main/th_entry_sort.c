/* The renderer: sorting and drawing the opaque and translucent entries. */
#include "common.h"

typedef struct {
    u8 unk0[0x60];
    f32 z;
} E;

typedef struct {
    u8 unk0[0x60];
    f32 depth;
} Model;

typedef struct {
    u8 unk0[0x1C];
    f32 z;
} Sprite;

extern void thEntryDrawPrimitive(s32 *, s32);
extern void thEntryDraw();
extern s32 *thOpaqueEntries;
extern s32 thOpaqueEntryCount;
extern s32 thModifierEntryCount;
extern s32 thModifierEntries;
extern s32 thTransEntryCount;
extern u8 thTransEntries[];
extern void thPolygonEntryDraw(s32);
extern f32 njConstantMaterial[];

void thOpaqueEntriesDraw(void) {
    s32 **var_s1;
    s32 *temp_a0;
    s32 var_s0;
    var_s1 = &thOpaqueEntries;
    var_s0 = 0;
    if (thOpaqueEntryCount > 0) {
        do {
            temp_a0 = *var_s1;
            if ((*temp_a0) & 8) {
                thEntryDrawPrimitive(temp_a0, 0);
            } else {
                thEntryDraw(temp_a0, 0);
            }
            var_s0 += 1;
            var_s1 += 0x1;
        }
        while (var_s0 < thOpaqueEntryCount);
    }
}

void thModifierEntriesDraw(void) {
    s32 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    var_s1 = &thModifierEntries;
    var_s0 = 0;
    if (thModifierEntryCount > 0) {
        do {
            temp_a0 = *var_s1;
            var_s0 += 1;
            var_s1 += 1;
            thEntryDraw(temp_a0, 1);
        } while (var_s0 < thModifierEntryCount);
    }
}

void thTransEntriesQuickSort(E **a, s32 low, s32 high) {
    f32 pivot = a[(low + high) >> 1]->z;
    s32 i = low;
    s32 j = high;

    while (i <= j) {
        while (a[i]->z > pivot) {
            i++;
        }
        while (a[j]->z < pivot) {
            j--;
        }
        if (i <= j) {
            E *t = a[i];

            a[i] = a[j];
            a[j] = t;
            i++;
            j--;
        }
    }
    if (low < j) {
        thTransEntriesQuickSort(a, low, j);
    }
    if (i < high) {
        thTransEntriesQuickSort(a, i, high);
    }
}

void thTransEntriesSort(void) {
    s32 n = thTransEntryCount;

    if (n >= 2) {
        thTransEntriesQuickSort(thTransEntries, 0, n - 1);
    }
}

void thPolygonEntriesDraw(s32 *items, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        thPolygonEntryDraw(items[i]);
    }
}

void thTransDraw(Model **models, s32 modelCount, Sprite **sprites, s32 spriteCount) {
    s32 n = 0;
    s32 m = 0;
    s32 moreSprites = n < spriteCount;
    s32 moreModels = m < modelCount;
    f32 modelDepth;
    f32 spriteDepth;

    while (1) {
        s32 have = 0;

        if (moreModels) {
            have = 1;
            modelDepth = models[m]->depth;
        }
        if (moreSprites) {
            have |= 2;
            spriteDepth = sprites[n]->z;
            spriteDepth = 65535.0f - spriteDepth;
        }
        if (have == 3) {
            if (spriteDepth <= modelDepth) {
                while (spriteDepth <= modelDepth) {
                    thEntryDraw(models[m], 1);
                    m++;
                    moreModels = m < modelCount;
                    if (moreModels) {
                        modelDepth = models[m]->depth;
                    } else {
                        break;
                    }
                }
            } else {
                while (modelDepth < spriteDepth) {
                    thPolygonEntryDraw(sprites[n]);
                    n++;
                    moreSprites = n < spriteCount;
                    if (moreSprites) {
                        spriteDepth = sprites[n]->z;
                        spriteDepth = 65535.0f - spriteDepth;
                    } else {
                        break;
                    }
                }
            }
        } else if (have == 1) {
            while (moreModels) {
                thEntryDraw(models[m], 1);
                m++;
                moreModels = m < modelCount;
            }
            break;
        } else if (have == 2) {
            while (moreSprites) {
                thPolygonEntryDraw(sprites[n]);
                n++;
                moreSprites = n < spriteCount;
            }
            break;
        } else {
            break;
        }
    }
}

void thPolygonEntriesSortPass(s32 arg0, s32 arg1, s32 unused) {
    s32 var_a1;
    void *temp_a0;
    void *temp_v1;
    void *var_v0;

    var_a1 = arg1;
    if (var_a1 >= 0) {
        var_v0 = (var_a1 * 4) + arg0;
        do {
            temp_a0 = (*(void **)((u8 *)(var_v0) + 0));
            temp_v1 = (*(void **)((u8 *)(var_v0) + 4));
            var_a1 -= 1;
            if ((*(f32 *)((u8 *)(temp_v1) + 0x1C)) < (*(f32 *)((u8 *)(temp_a0) + 0x1C))) {
                (*(void **)((u8 *)(var_v0) + 0)) = temp_v1;
                (*(void **)((u8 *)(var_v0) + 4)) = temp_a0;
            }
            var_v0 -= 4;
        } while (var_a1 >= 0);
    }
}

void thPolygonEntriesSort(void *arg0, s32 arg1) {
    s32 temp_s3;
    s32 var_s1;
    void *var_s0;

    if (arg1 != 0) {
        temp_s3 = arg1 - 2;
        var_s1 = 0;
        if (temp_s3 >= 0) {
            var_s0 = arg0;
            do {
                if (!((*(f32 *)((u8 *)((*(void **)((u8 *)(var_s0) + 0))) + 0x1C)) <= (*(f32 *)((u8 *)((*(void **)((u8 *)(var_s0) + 4))) + 0x1C)))) {
                    thPolygonEntriesSortPass(arg0, var_s1, arg1);
                }
                var_s1 += 1;
                var_s0 += 4;
            } while (temp_s3 >= var_s1);
        }
    }
}

s32 thConstantMaterialColor(u8 *r, u8 *g, u8 *b, u8 *a) {
    *r = njConstantMaterial[1] * 255.0f;
    *g = njConstantMaterial[2] * 255.0f;
    *b = njConstantMaterial[3] * 255.0f;
    if (0.0f < njConstantMaterial[0]) {
        *a = njConstantMaterial[0] * 128.0f;
    } else {
        *a = 0;
    }
    return 1;
}
