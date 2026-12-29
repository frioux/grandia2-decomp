#include "common.h"
#include "slots.h"

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} TexName;

typedef struct {
    TexName *names;
    u32 count;
} TexList;

typedef struct {
    s32 *header;
    u8 unk4[0x28];
} TexInfo;

typedef struct {
    u8 data[0x10];
} PvrHeader;

typedef struct {
    s32 character;
} Member;

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0xD4];
    Member *member;
    u8 unk124[0x130];
} Unit;

extern void *btlWorkBuffer;
extern s16 *btlMoveVoices;
extern Unit btlUnits[];
extern TexList btlFxTexList;
extern TexList btlShadowTexList;
extern TexList *btlMenuTexList;
extern TexName D_170658[];
extern TexName D_170788[];
extern TexName D_170848[];
extern TexList D_1708A8;
extern s32 btlPictureStage;
extern s32 btlPictureStep;
extern s32 btlPictureIndex;
extern s32 ArchiveReadAsync(s32 archive, s32 file, s32 *buffer);
extern u8 *PackEntry(void *pack, s32 index);
extern void *PackEntryCopy(s32 *pack, s32 index);
extern void BtlTargetMenuLoad(s32 *pack);
extern void FxHitLoad(s32 *pack);
extern void UnitEffectAssetsLoad(s32 *pack);
extern void BtlDropModelsLoad(s32 *pack);
extern void SoundLoadPackBank(s32 *pack);

/* Loads the pictures and tables that every battle uses, a step a call. */
void BtlLoadCommonPictures(void) {
    TexInfo first[25];
    PvrHeader firstPvr;
    TexList firstList;
    TexInfo second[16];
    TexList secondList;
    TexInfo third[8];
    PvrHeader thirdPvr;
    PvrHeader fourthPvr;
    TexList thirdList;

    switch (btlPictureStage) {
    case 1:
        switch (btlPictureStep) {
        case 1:
            if (ArchiveReadAsync(2, 1, btlWorkBuffer)) {
                btlPictureStep++;
            }
            break;
        case 2: {
            s32 data;
            u32 *flags;
            TexInfo *info = first;
            TexName *name = D_170658;
            s32 i;

            for (i = 0; i < 25; i++, name++, info++) {
                ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                    info, PackEntry(btlWorkBuffer, i + 40), 0, 0, 0);
                flags = njLoadPvrHeader(&firstPvr, &data, info->header);
                if (flags != 0) {
                    flags -= 2;
                    *flags |= 0x8000;
                }
                ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, info, 0, 0x40000000);
            }
        }
            btlFxTexList.names = D_170658;
            btlFxTexList.count = 25;
            btlPictureStep++;
            btlPictureIndex = 0;
            break;
        case 3:
            if (btlPictureIndex < 25) {
                firstList.count = 1;
                firstList.names = &D_170658[btlPictureIndex];
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&firstList);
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
        case 1: {
            s32 data;
            u32 *flags;
            TexInfo *info = second;
            TexName *name = D_170788;
            s32 i;

            for (i = 0; i < 16; i++, name++, info++) {
                ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                    info, PackEntry(btlWorkBuffer, 39), 0, 0, 0);
                flags = njLoadPvrHeader(&firstList, &data, info->header);
                if (flags != 0) {
                    flags -= 2;
                    *flags |= 0x8000;
                }
                ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, info, 0, 0x40000000);
            }
        }
            btlShadowTexList.names = D_170788;
            btlShadowTexList.count = 16;
            btlPictureStep++;
            btlPictureIndex = 0;
            break;
        case 2:
            if (btlPictureIndex < 16) {
                secondList.count = 1;
                secondList.names = &D_170788[btlPictureIndex];
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&secondList);
                btlPictureIndex++;
            } else {
                btlPictureStep = 3;
            }
            break;
        case 3: {
            TexInfo *info = third;
            TexName *name = D_170848;
            Unit *unit;
            s32 i;

            {
                s32 data;
                u32 *flags;

                for (i = 0, unit = btlUnits; i < 4; name++, info++, i++, unit++) {
                    s32 n = unit->state != 0 ? unit->member->character - 1 : 0;

                    ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlWorkBuffer, n + 32), 0, 0, 0);
                    flags = njLoadPvrHeader(&thirdPvr, &data, info->header);
                    if (flags != 0) {
                        flags -= 2;
                        *flags |= 0x8000;
                    }
                    ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
            }
            {
                s32 data;
                u32 *flags;

                for (i = 0, unit = btlUnits; i < 4; name++, info++, i++, unit++) {
                    s32 n = unit->state != 0 ? unit->member->character - 1 : 0;

                    ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlWorkBuffer, n + 25), 0, 0, 0);
                    flags = njLoadPvrHeader(&fourthPvr, &data, info->header);
                    if (flags != 0) {
                        flags -= 2;
                        *flags |= 0x8000;
                    }
                    ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
            }
        }
            D_1708A8.names = D_170848;
            D_1708A8.count = 8;
            btlPictureStep++;
            btlPictureIndex = 0;
            break;
        case 4:
            if (btlPictureIndex < 8) {
                thirdList.count = 1;
                thirdList.names = &D_170848[btlPictureIndex];
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&thirdList);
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
        if (((s32 (*)(void)) * (s32 *)sdLoading_2Slot)() == 0) {
            btlPictureStage = 0;
        }
        break;
    }
}
