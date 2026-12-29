/* score 1325: the disc allocates the two indices and their in-range flags to the saved registers in another order. */
#include "common.h"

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
    s32 n;
    s32 m;
    s32 moreSprites;
    s32 moreModels;
    f32 modelDepth;
    f32 spriteDepth;
    n = 0;
    m = 0;
    moreSprites = n < spriteCount;
    moreModels = m < modelCount;
    while (1) {
        s32 have = 0;
        if (moreModels) {
            have = 1;
            modelDepth = models[m]->depth;
        }
        if (moreSprites) {
            have |= 2;
            spriteDepth = 65535.0f - sprites[n]->z;
        }
        if (have == 3) {
            do {
                if (spriteDepth <= modelDepth) {
                    while (spriteDepth <= modelDepth) {
                        thEntryDraw(models[m], 1);
                        m++;
                        moreModels = m < modelCount;
                        if (!moreModels) {
                            break;
                        }
                        modelDepth = models[m]->depth;
                    }
                } else {
                    while (modelDepth < spriteDepth) {
                        thPolygonEntryDraw(sprites[n]);
                        n++;
                        moreSprites = n < spriteCount;
                        if (!moreSprites) {
                            break;
                        }
                        spriteDepth = 65535.0f - sprites[n]->z;
                    }
                }
            }
            while (0);
        } else
            if (have == 1) {
            do {
                if (moreModels) {
                    s32 left = modelCount - m;
                    Model **at = &models[m];
                    do {
                        thEntryDraw(*(at++), 1);
                    }
                    while ((--left) != 0);
                }
            }
            while (0);
            break;
        } else
            if (have == 2) {
            if (moreSprites) {
                s32 left = spriteCount - n;
                Sprite **at = &sprites[n];
                do {
                    thPolygonEntryDraw(*(at++), moreModels);
                }
                while ((--left) != 0);
            }
            break;
        } else {
            break;
        }
    }
}
