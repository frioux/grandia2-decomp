#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x10];
    s32 state;
} Cast;

typedef struct {
    s32 record;
} ActorData;

typedef struct {
    u8 unk0[0x118];
    Cast *cast;
    u8 unk11C[4];
    ActorData *data;
} Actor;

typedef struct {
    s32 character;
    u8 unk4[0xDC];
} Party;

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
    u32 *pixels;
    u8 unk4[0x28];
} TexInfo;

extern Party btlParty[];
extern s32 *btlReadBuffer;
extern void *btlExitBank;
extern TexName btlResultPortraitTexNames[];
extern TexList btlResultPortraitTexList;
extern s32 btlSpellPortraitStep;
extern s32 btlSpellPortraitIndex;
extern s32 btlVictoryVariant;
extern s32 btlSpellVoiceStreams[][3];
extern s32 ArchiveReadAsync(s32, s32, void *);
extern void *PackEntry(s32 *, s32);
extern void *PackEntryCopy(s32 *, s32);
extern void BattleFree(void *);
extern void VoicePlayStream(s32);

void ResultPortraitLoad(Actor *actor) {
    Cast *cast = actor->cast;
    ActorData *data = actor->data;

    switch (cast->state) {
    case 1:
        switch (btlSpellPortraitStep) {
        case 1:
            if (ArchiveReadAsync(2, 0x11, 0) != 0) {
                TexInfo infos[5];
                TexInfo *info = infos;
                TexName *name = btlResultPortraitTexNames;
                Party *party = btlParty;
                s32 i;

                for (i = 0; i < 4; i++, name++, info++, party++) {
                    s32 size[4];
                    s32 base;
                    u32 *header;

                    ((void (*)(TexInfo *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlReadBuffer, party->character == 0 ? 0 : party->character - 1), 0, 0, 0);
                    header = ((u32 * (*)(s32 *, s32 *, u32 *)) * (s32 *)njLoadPvrHeaderSlot)(size, &base, info->pixels);
                    if (header != 0) {
                        header -= 2;
                        *header |= 0x8000;
                    }
                    ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
                for (i = 0; i < 1; i++, name++, info++) {
                    s32 size[4];
                    s32 base;
                    u32 *header;

                    ((void (*)(TexInfo *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlReadBuffer, i + 7), 0, 0, 0);
                    header = ((u32 * (*)(s32 *, s32 *, u32 *)) * (s32 *)njLoadPvrHeaderSlot)(size, &base, info->pixels);
                    if (header != 0) {
                        header -= 2;
                        *header |= 0x8000;
                    }
                    ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
                btlResultPortraitTexList.names = btlResultPortraitTexNames;
                btlResultPortraitTexList.count = 5;
                btlSpellPortraitStep++;
                btlSpellPortraitIndex = 0;
            }
            break;
        case 2:
            if (btlSpellPortraitIndex < 5) {
                TexList list;

                list.names = &btlResultPortraitTexNames[btlSpellPortraitIndex];
                list.count = 1;
                ((s32 (*)(TexList *)) * (s32 *)njLoadTextureSlot)(&list);
                btlSpellPortraitIndex++;
            } else {
                btlSpellPortraitStep = 1;
                btlExitBank = PackEntryCopy(btlReadBuffer, 8);
                BattleFree(btlReadBuffer);
                cast->state++;
            }
            break;
        }
        break;
    case 2:
        VoicePlayStream(btlSpellVoiceStreams[data->record - 1][btlVictoryVariant]);
        cast->state++;
        break;
    case 3: {
        u8 status[4];

        ((s32 (*)(s32, u8 *)) * (s32 *)sdGetStatusSlot)(0x7D, status);
        if (status[0] == 1 || status[0] == 2) {
            cast->state = 0;
        }
        break;
    }
    }
}
