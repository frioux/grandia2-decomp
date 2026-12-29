/* Parked: score 3765. The loading steps of the common pictures; loop registers and request set-up are ordered differently. */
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
extern s32 *btlWorkBuffer;
extern s16 *btlMoveVoices;
extern Actor btlUnits[];
extern TextureList btlFxTexList;
extern TextureList btlShadowTexList;
extern TextureList *btlMenuTexList;
extern Texture D_170658[];
extern Texture D_170788[];
extern Texture D_170848[];
extern TextureList D_1708A8;
extern s32 ArchiveReadAsync(s32 archive, s32 file, s32 *buffer);
extern u8 *PackEntry(s32 *pack, s32 index);
extern s32 *PackEntryCopy(s32 *pack, s32 index);
extern void BtlTargetMenuLoad(s32 *pack);
extern void FxHitLoad(s32 *pack);
extern void UnitEffectAssetsLoad(s32 *pack);
extern void BtlDropModelsLoad(s32 *pack);
extern void SoundLoadPackBank(s32 *pack);
extern s32 btlPictureStage;
extern s32 btlPictureStep;
extern s32 btlPictureIndex;

inline static void Upload(Texture *texture, Image *image, u8 *data, void *rect, s32 *width) {
    s32 *header;
    (*((void (**)(Image *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(image, data, 0, 0, 0);
    header = (*((s32 *(**)(void *, s32 *, s32)) njLoadPvrHeaderSlot))(rect, width, *((s32 *) image));
    if (header != ((void *) 0)) {
        header--;
        header--;
        *header |= 0x8000;
    }
    (*((void (**)(Texture *, Image *, s32, s32)) njSetTextureNameSlot))(texture, image, 0, 0x40000000);
}

void BtlLoadCommonPictures(void) {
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
    u32 i;
    switch (btlPictureStage) {
        case 1:
            switch (btlPictureStep) {
            case 1:
                if (ArchiveReadAsync(2, 1, btlWorkBuffer)) {
                btlPictureStep++;
            }
                break;
            case 2:
                for (i = 0; i < 25; i++) {
                Upload(&D_170658[i], &small[i], PackEntry(btlWorkBuffer, i + 0x28), &first, &width1);
            }
                btlFxTexList.count = 25;
                btlFxTexList.textures = D_170658;
                btlPictureStep++;
                btlPictureIndex = 0;
                break;
            case 3:
                if (btlPictureIndex < 25) {
                request.wait = 1;
                request.texture = &D_170658[btlPictureIndex];
                ((void (*)(Request *)) (*((s32 *) 0x10077C)))(&request);
                btlPictureIndex++;
            } else {
                btlPictureStep = 1;
                btlPictureStage++;
            }
                break;
        }
            break;
        case 2:
            switch (btlPictureStep) {
            case 1:
                for (i = 0; i < 16; i++) {
                Upload(&D_170788[i], &large[i], PackEntry(btlWorkBuffer, 0x27), &request, &width2);
            }
                btlShadowTexList.count = 16;
                btlShadowTexList.textures = D_170788;
                btlPictureStep++;
                btlPictureIndex = 0;
                break;
            case 2:
                if (btlPictureIndex < 16) {
                second.wait = 1;
                second.texture = &D_170788[btlPictureIndex];
                ((void (*)(Request *)) (*((s32 *) 0x10077C)))(&second);
                btlPictureIndex++;
            } else {
                btlPictureStep = 3;
            }
                break;
            case 3: {
                Texture *texture = D_170848;
                Image *image = faces;
                for (i = 0; i < 4; i++) {
                    s32 character = (btlUnits[i].kind) ? (btlUnits[i].data->character - 1) : (0);
                    Upload(texture++, image++, PackEntry(btlWorkBuffer, character + 0x20), &third, &width3);
                }
                for (i = 0; i < 4; i++) {
                    s32 character = (btlUnits[i].kind) ? (btlUnits[i].data->character - 1) : (0);
                    Upload(texture++, image++, PackEntry(btlWorkBuffer, character + 0x19), &fourth, &width4);
                }
                D_1708A8.textures = D_170848;
                D_1708A8.count = 8;
                btlPictureStep++;
                btlPictureIndex = 0;
                break;
            }
            case 4:
                if (btlPictureIndex < 8) {
                last.wait = 1;
                last.texture = &D_170848[btlPictureIndex];
                ((void (*)(Request *)) (*((s32 *) 0x10077C)))(&last);
                btlPictureIndex++;
            } else {
                btlMenuTexList = &D_1708A8;
                btlPictureStep = 1;
                btlPictureStage++;
            }
                break;
        }
            break;
        case 3:
            BtlTargetMenuLoad(btlWorkBuffer);
            btlPictureStage++;
            break;
        case 4:
            FxHitLoad(btlWorkBuffer);
            btlPictureStage++;
            break;
        case 5:
            UnitEffectAssetsLoad(btlWorkBuffer);
            btlPictureStage++;
            break;
        case 6:
            BtlDropModelsLoad(btlWorkBuffer);
            btlPictureStage++;
            break;
        case 7:
            btlMoveVoices = PackEntryCopy(btlWorkBuffer, 9);
            btlPictureStage++;
            break;
        case 8:
            SoundLoadPackBank(btlWorkBuffer);
            btlPictureStage++;
            break;
        case 9:
            if (!((s32 (*)(void)) (*((s32 *) 0x10224C)))()) {
            btlPictureStage = 0;
        }
            break;
    }
}
