#include "common.h"

typedef struct  {
    u8 unk0[0x2C];
} Texture;
typedef struct  {
    u8 unk0[0xC];
} TextureName;
typedef struct  {
    TextureName *names;
    s32 count;
} TextureList;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u8 *gMsgFaceData;
extern TextureList msgFaceTexList;
extern TextureName D_002398A0[];
extern void MenuBuildPartyOrder(void);
extern void MenuFreeTextures(s32 kind);
extern void MenuLoadTexture(TextureList *list);

#define setInfo (*(void (**)(Texture *, void *, s32, s32, s32))0x100A18)
#define setName (*(void (**)(TextureName *, Texture *, s32, s32))0x100A20)
void MenuLoadFaceTextures(s32 kind) {
    s32 at;
    s32 id;
    Texture textures[8];
    s32 count;
    s32 used;
    u8 *p;
    s32 one;
s32 rest;
    s32 i;
    s32 size;
    s32 attr;
    s32 width;
    s32 height;
    s32 j;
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
    j = gMenuMemberCount;
    if (j < count) {
        for (i = j; i < count; i++) {
            gMenuMembers[i] = gMenuMembers[i - 1] + 1;
            gMenuMemberStates[i] = gMenuMemberStates[i - 1] + 1;
        }
    }
    used = 0;
    MenuFreeTextures(4);
    p = gMsgFaceData;
    p += 4;
    p += (*((s32 *) p)) + 4;
    if (kind != 2) {
        for (i = 0; i < 0x30; i++) {
            p += 4;
            size = *(s32 *) p;


            if ((gMenuMemberStates[used] * 2) == i) {
                p += 4;
                attr = *((s32 *) p);
                p += 4;
                width = *((s16 *) p);
                p += 2;
                height = *((s16 *) p);
                p += 2;
                setInfo(&textures[used], p, attr | 0x8000, width, height);
                
p += size - 8;

                
setName(&D_002398A0[used], &textures[used], 0x8B000000 + used, 0x40800000);

                
one = 1;
                if (kind == 1) {
                    p += 8;
                    attr = *((s32 *) p);
                    p += 4;
                    width = *((s16 *) p);
                    p += 2;
                    height = *((s16 *) p);
                    i++;
                    p += 2;
                    
setInfo(&textures[used + 4], p, attr | 0x8000, width, height);

                    
p += size - 8;

                    
setName(&D_002398A0[used + 4], &textures[used + 4], 0x8B000004 + used, 0x40800000);

                }
used++;
                if (gMenuMemberStates[used - 1] >= 5) {
                    i = 0;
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
            setInfo(&textures[used], p, attr | 0x8000, width, height);
            setName(&D_002398A0[used], &textures[used], 0x8B000000 + used, 0x40800000);
            used++;
            p += size - 8;
        }
    }
    msgFaceTexList.names = D_002398A0;
    msgFaceTexList.count = count;
    MenuLoadTexture(&msgFaceTexList);
}
