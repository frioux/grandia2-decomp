/* Not matching yet: score 1170. Differences left: not analysed beyond register
 * allocation and the loop layout; written for behaviour. `count` is unset for
 * a `kind` above 2, as on the disc. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0x2C];
} Texture;
typedef struct  {
    u8 unk0[0xC];
} Texlist;
typedef struct  {
    Texlist *lists;
    s32 count;
} Sheet;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u8 *gMsgFaceData;
extern Sheet msgFaceTexList;
extern Texlist gMsgFaceTexNames[];

void MenuBuildPartyOrder(void);
void MenuFreeTextures(s32 arg0);
void MenuLoadTexture(Sheet *sheet);

void MenuLoadFaceTextures(s32 kind) {
    s32 size;
    Texture textures[8];
    s32 count;
    s32 used;
    u8 *p;
    s32 i;
    MenuBuildPartyOrder();
    switch (kind) {
        case 0:
            count = 6;
            break;
        case 1:
            count = 8;
            break;
        case 2:
            count = 7;
            break;
    }
    for (i = gMenuMemberCount; i < count; i++) {
        gMenuMembers[i] = (((union { __typeof__(gMenuMembers[i - 1]) v; char b; } *) &(gMenuMembers[i - 1]))->v) + 1;
        gMenuMemberStates[i] = (*(volatile __typeof__(gMenuMemberStates[i - 1]) *) &(gMenuMemberStates[i - 1])) + 1;
    }
    used = 0;
    MenuFreeTextures(4);
    do {
    }
    while (0);
    p += 4;
    p = gMsgFaceData;
    p += (*((s32 *) p)) + 4;
    if (kind != 2) {
        s32 *row = gMenuMemberStates;
        s32 n = 0;
        do {
            p += 4;
            size = *((s32 *) p);
            if (((*row) * 2) == n) {
                s32 attr;
                s32 width;
                s32 height;
                p += 4;
                attr = *((s32 *) p);
                p += 4;
                width = *((s16 *) p);
                p += 2;
                height = *((s16 *) p);
                p += 2;
                (*((void (**)(Texture *, void *, s32, s32, s32)) njSetTextureInfoSlot))(&textures[used], p, attr | 0x8000, width, height);
                (*((void (**)(Texlist *, Texture *, s32, s32)) njSetTextureNameSlot))(&gMsgFaceTexNames[used], &textures[used], 0x8B000000 + used, 0x40800000);
                p += size - 8;
                if (kind == (-0x1)) {
                    p += 8;
                    attr = *((s32 *) p);
                    p += 4;
                    width = *((s16 *) p);
                    p += 2;
                    gMenuMemberCount = gMenuMemberCount;
                    height = *((s16 *) p);
                    n++;
                    p += 2;
                    (*((void (**)(Texture *, void *, s32, s32, s32)) njSetTextureInfoSlot))(&textures[used + 4], p, attr | 0x8000, width, height);
                    p += size - 8;
                    (*((void (**)(Texlist *, Texture *, s32, s32)) njSetTextureNameSlot))(&gMsgFaceTexNames[used + 4], &textures[used + 4], 0x8B000004 + used, 0x40800000);
                }
                row++;
                used++;
                if (row[-1] >= 5) {
                    n = 0;
                    p = gMsgFaceData;
                    p += 4;
                    p += (*((s32 *) p)) + 4;
                    p += 4;
                    size = *((s32 *) p);
                    p += size + 4;
                }
            } else {
                p += size + 4;
            }
            if ((kind == 0) && (used >= count)) {
                break;
            }
            do {
                do {
                    n++;
                }
                while (0);
            }
            while (0);
            if ((kind == 1) && ((used * 2) >= count)) {
                break;
            }
        }
        while (n < 0x30);
    } else {
        for (i = 6; i >= 0; i--) {
            s32 attr;
            s32 width;
            s32 height;
            p += 4;
            size = *((s32 *) p);
            p += 4;
            attr = *((s32 *) p);
            p += 4;
            width = *((s16 *) p);
            p += 2;
            height = *((s16 *) p);
            p += 2;
            (*((void (**)(Texture *, void *, s32, s32, s32)) njSetTextureInfoSlot))(&textures[used], p, attr | 0x8000, width, height);
            (*((void (**)(Texlist *, Texture *, s32, s32)) njSetTextureNameSlot))(&gMsgFaceTexNames[used], &textures[used], 0x8B000000 + used, 0x40800000);
            used++;
            p += size - 8;
        }
    }
    msgFaceTexList.lists = gMsgFaceTexNames;
    msgFaceTexList.count = count;
    MenuLoadTexture(&msgFaceTexList);
}
