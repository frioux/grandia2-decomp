#include "common.h"

extern void thPolygonEntryDraw(s32);

void thPolygonEntriesDraw(s32 *items, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        thPolygonEntryDraw(items[i]);
    }
}

typedef struct  {
    u8 pad0[0x60];
    f32 depth;
} Model;
typedef struct  {
    u8 pad0[0x1C];
    f32 z;
} Sprite;
extern void thEntryDraw(Model *, s32);
extern void thPolygonEntryDraw();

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
