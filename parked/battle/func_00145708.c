/* Parked: score 4240. The loading steps of the common pictures; loop registers and request set-up are ordered differently. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0x2C];
} Image;
typedef struct  {
    u8 unk0[0xC];
} Texture;
typedef struct  {
    u8 unk0[0x10];
} Rect;
typedef struct  {
    void *texture;
    s32 wait;
} Request;
typedef struct  {
    Texture *textures;
    s32 count;
} TextureList;
typedef struct  {
    s32 character;
} CharacterData;
typedef struct  {
    u8 unk0[0x48];
    s32 kind;
    u8 unk4C[0xD4];
    CharacterData *data;
    u8 unk124[0x130];
} Actor;
extern s32 *D_00161878;
extern s16 *D_00161B14;
extern Actor D_00161B18[];
extern TextureList D_00161AC0;
extern TextureList D_00161AC8;
extern TextureList *D_00161AD0;
extern Texture D_170658[];
extern Texture D_170788[];
extern Texture D_170848[];
extern TextureList D_1708A8;
extern s32 ArchiveReadAsync(s32 archive, s32 file, s32 *buffer);
extern u8 *PackEntry(s32 *pack, s32 index);
extern s32 *PackEntryCopy(s32 *pack, s32 index);
extern void func_00139190(s32 *pack);
extern void func_0011F588(s32 *pack);
extern void func_0015DEA8(s32 *pack);
extern void func_00131630(s32 *pack);
extern void func_0010FCD0(s32 *pack);
extern s32 D_00170430;
extern s32 D_00170434;
extern s32 D_00170438;

inline static void Upload(Texture *texture, Image *image, u8 *data, void *rect, s32 *width) {
    s32 *header;
    (*((void (**)(Image *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(image, data, 0, 0, 0);
    header = (*((s32 *(**)(void *, s32 *, s32)) func_00259FA8Slot))(rect, width, *((s32 *) image));
    if (header != ((void *) 0)) {
        header--;
        header--;
        *header |= 0x8000;
    }
    (*((void (**)(Texture *, Image *, s32, s32)) njSetTextureNameSlot))(texture, image, 0, 0x40000000);
}

void func_00145708(void) {
    Image small[25];
    Rect first;
    Request request;
    Image large[16];
    Request second;
    Image faces[8];
    Rect third;
    Rect fourth;
    Request last;
    s32 width1;
    s32 width2;
    s32 width3;
    s32 width4;
    s32 i;
    switch (D_00170430) {
        case 1:
            switch (D_00170434) {
            case 1:
                if (ArchiveReadAsync(2, 1, D_00161878)) {
                D_00170434++;
            }
                break;
            case 2:
                for (i = 0; i < 25; i++) {
                Upload(&D_170658[i], &small[i], PackEntry(D_00161878, i + 0x28), &first, &width1);
            }
                D_00161AC0.count = 25;
                D_00161AC0.textures = D_170658;
                D_00170434++;
                D_00170438 = 0;
                break;
            case 3:
                if (D_00170438 < 25) {
                request.wait = 1;
                request.texture = &D_170658[D_00170438];
                ((void (*)(Request *)) (*((s32 *) 0x10077C)))(&request);
                D_00170438++;
            } else {
                D_00170434 = 1;
                D_00170430++;
            }
                break;
        }
            break;
        case 2:
            switch (D_00170434) {
            case 1:
                for (i = 0; i < 16; i++) {
                Upload(&D_170788[i], &large[i], PackEntry(D_00161878, 0x27), &request, &width2);
            }
                D_00161AC8.count = 16;
                D_00161AC8.textures = D_170788;
                D_00170434++;
                D_00170438 = 0;
                break;
            case 2:
                if (D_00170438 < 16) {
                second.wait = 1;
                second.texture = &D_170788[D_00170438];
                ((void (*)(Request *)) (*((s32 *) 0x10077C)))(&second);
                D_00170438++;
            } else {
                D_00170434 = 3;
            }
                break;
            case 3: {
                Texture *texture = D_170848;
                Image *image = faces;
                for (i = 0; i < 4; i++) {
                    s32 character = (D_00161B18[i].kind) ? (D_00161B18[i].data->character - 1) : (0);
                    Upload(texture++, image++, PackEntry(D_00161878, character + 0x20), &third, &width3);
                }
                for (i = 0; i < 4; i++) {
                    s32 character = (D_00161B18[i].kind) ? (D_00161B18[i].data->character - 1) : (0);
                    Upload(texture++, image++, PackEntry(D_00161878, character + 0x19), &fourth, &width4);
                }
                D_1708A8.count = 8;
                D_1708A8.textures = D_170848;
                D_00170434++;
                D_00170438 = 0;
                break;
            }
            case 4:
                if (D_00170438 < 8) {
                last.wait = 1;
                last.texture = &D_170848[D_00170438];
                ((void (*)(Request *)) (*((s32 *) 0x10077C)))(&last);
                D_00170438++;
            } else {
                D_00161AD0 = &D_1708A8;
                D_00170434 = 1;
                D_00170430++;
            }
                break;
        }
            break;
        case 3:
            func_00139190(D_00161878);
            D_00170430++;
            break;
        case 4:
            func_0011F588(D_00161878);
            D_00170430++;
            break;
        case 5:
            func_0015DEA8(D_00161878);
            D_00170430++;
            break;
        case 6:
            func_00131630(D_00161878);
            D_00170430++;
            break;
        case 7:
            D_00161B14 = PackEntryCopy(D_00161878, 9);
            D_00170430++;
            break;
        case 8:
            func_0010FCD0(D_00161878);
            D_00170430++;
            break;
        case 9:
            if (!((s32 (*)(void)) (*((s32 *) 0x10224C)))()) {
            D_00170430 = 0;
        }
            break;
    }
}
