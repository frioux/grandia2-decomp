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

extern void *D_00161878;
extern s16 *btlMoveVoices;
extern Unit btlUnits[];
extern TexList D_00161AC0;
extern TexList D_00161AC8;
extern TexList *D_00161AD0;
extern TexName D_170658[];
extern TexName D_170788[];
extern TexName D_170848[];
extern TexList D_1708A8;
extern s32 D_00170430;
extern s32 D_00170434;
extern s32 D_00170438;
extern s32 ArchiveReadAsync(s32 archive, s32 file, s32 *buffer);
extern u8 *PackEntry(void *pack, s32 index);
extern void *PackEntryCopy(s32 *pack, s32 index);
extern void func_00139190(s32 *pack);
extern void func_0011F588(s32 *pack);
extern void func_0015DEA8(s32 *pack);
extern void func_00131630(s32 *pack);
extern void func_0010FCD0(s32 *pack);

/* Loads the pictures and tables that every battle uses, a step a call. */
void func_00145708(void) {
    TexInfo first[25];
    PvrHeader firstPvr;
    TexList firstList;
    TexInfo second[16];
    TexList secondList;
    TexInfo third[8];
    PvrHeader thirdPvr;
    PvrHeader fourthPvr;
    TexList thirdList;

    switch (D_00170430) {
    case 1:
        switch (D_00170434) {
        case 1:
            if (ArchiveReadAsync(2, 1, D_00161878)) {
                D_00170434++;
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
                    info, PackEntry(D_00161878, i + 40), 0, 0, 0);
                flags = njLoadPvrHeader(&firstPvr, &data, info->header);
                if (flags != 0) {
                    flags -= 2;
                    *flags |= 0x8000;
                }
                ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, info, 0, 0x40000000);
            }
        }
            D_00161AC0.names = D_170658;
            D_00161AC0.count = 25;
            D_00170434++;
            D_00170438 = 0;
            break;
        case 3:
            if (D_00170438 < 25) {
                firstList.count = 1;
                firstList.names = &D_170658[D_00170438];
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&firstList);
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
        case 1: {
            s32 data;
            u32 *flags;
            TexInfo *info = second;
            TexName *name = D_170788;
            s32 i;

            for (i = 0; i < 16; i++, name++, info++) {
                ((s32 (*)(TexInfo *, u8 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                    info, PackEntry(D_00161878, 39), 0, 0, 0);
                flags = njLoadPvrHeader(&firstList, &data, info->header);
                if (flags != 0) {
                    flags -= 2;
                    *flags |= 0x8000;
                }
                ((s32 (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(name, info, 0, 0x40000000);
            }
        }
            D_00161AC8.names = D_170788;
            D_00161AC8.count = 16;
            D_00170434++;
            D_00170438 = 0;
            break;
        case 2:
            if (D_00170438 < 16) {
                secondList.count = 1;
                secondList.names = &D_170788[D_00170438];
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&secondList);
                D_00170438++;
            } else {
                D_00170434 = 3;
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
                        info, PackEntry(D_00161878, n + 32), 0, 0, 0);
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
                        info, PackEntry(D_00161878, n + 25), 0, 0, 0);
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
            D_00170434++;
            D_00170438 = 0;
            break;
        case 4:
            if (D_00170438 < 8) {
                thirdList.count = 1;
                thirdList.names = &D_170848[D_00170438];
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&thirdList);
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
        btlMoveVoices = PackEntryCopy(D_00161878, 9);
        D_00170430++;
        break;
    case 8:
        func_0010FCD0(D_00161878);
        D_00170430++;
        break;
    case 9:
        if (((s32 (*)(void)) * (s32 *)0x10224C)() == 0) {
            D_00170430 = 0;
        }
        break;
    }
}
