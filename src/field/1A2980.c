#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x2C];
} Texture;
typedef struct {
    u8 unk0[0xC];
} TextureName;
typedef struct {
    TextureName *names;
    s32 count;
} TextureList;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u8 *gMsgFaceData;
extern TextureList msgFaceTexList;
extern TextureName gMsgFaceTexNames[];
extern void MenuBuildPartyOrder(void);
extern void MenuFreeTextures(s32 kind);
extern void MenuLoadTexture(TextureList *list);

#define TextureLoad(t, pixels, format, w, h)                                                                 \
    ((*(void (**)(Texture *, void *, s32, s32, s32)) njSetTextureInfoSlot)(t, pixels, format, w, h))
#define TextureSetName(s, t, id, scale)                                                                      \
    ((*(void (**)(TextureName *, Texture *, s32, s32)) njSetTextureNameSlot)(s, t, id, scale))

/*
 * Loads the pictures of the party's faces. Kind 0: one each, 1: two each, 2:
 * all of the file.
 */
void MenuLoadFaceTextures(s32 kind) {
    s32 total;
    Texture textures[8];
    s32 count;
    s32 used;
    u8 *p;
    s32 one;
    s32 i;
    s32 size;
    s32 attr;
    s32 width;
    TextureName *name;
    s32 height;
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
    if (gMenuMemberCount < count) {
        for (i = gMenuMemberCount; i < count; i++) {
            gMenuMembers[i] = gMenuMembers[i - 1] + 1;
            gMenuMemberStates[i] = gMenuMemberStates[i - 1] + 1;
        }
    }
    used = 0;
    MenuFreeTextures(4);
    p = gMsgFaceData;
    p += 4;
    p += *(s32 *) p + 4;
    if (kind != 2) {
        for (i = 0; i < 0x30; i++) {
            p += 4;
            size = *((s32 *) p);
            if ((gMenuMemberStates[used] * 2) == i) {
                p += 4;
                attr = *((s32 *) p);
                p += 4;
                width = *((s16 *) p);
                p += 2;
                height = *((s16 *) p);
                p += 2;
                TextureLoad(&textures[used], p, attr | 0x8000, width, height);
                name = &gMsgFaceTexNames[used];
                p += size - 8;
                TextureSetName(name, &textures[used], 0x8B000000 + used, 0x40800000);

                one = 1; /* matching quirk */
                if (kind == 1) {
                    p += 8;
                    attr = *((s32 *) p);
                    p += 4;
                    width = *((s16 *) p);
                    p += 2;
                    height = *((s16 *) p);
                    i++;
                    p += 2;
                    TextureLoad(&textures[used + 4], p, attr | 0x8000, width, height);
                    p += size - 8;

                    TextureSetName(&gMsgFaceTexNames[used + 4], &textures[used + 4], 0x8B000004 + used, 0x40800000);
                }
                used++;
                if (gMenuMemberStates[used - 1] >= 5) {
                    i = 0;
                    p = gMsgFaceData;
                    p += 4;
                    p += *(s32 *) p + 4;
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

            if ((kind == one) && ((used * 2) >= count)) {

                break;
            }
        }
    } else {
        for (i = 0; i < 7; i++) {
            p += 4;
            size = *((s32 *) p);
            p += 4;
            attr = *((s32 *) p);
            p += 4;
            width = *((s16 *) p);
            p += 2;
            height = *((s16 *) p);
            p += 2;
            TextureLoad(&textures[used], p, attr | 0x8000, width, height);
            TextureSetName(&gMsgFaceTexNames[used], &textures[used], 0x8B000000 + used, 0x40800000);
            used++;
            p += size - 8;
        }
    }
    msgFaceTexList.names = gMsgFaceTexNames;

    msgFaceTexList.count = count;
    MenuLoadTexture(&msgFaceTexList);
}
