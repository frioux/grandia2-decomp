/* Parked: score 1565. Spell portraits' loader; register choice in the two upload loops differs. */
#include "common.h"

typedef struct  {
    u8 unk0[0x10];
    s32 state;
} Cast;
typedef struct  {
    s32 record;
} ActorData;
typedef struct  {
    u8 unk0[0x118];
    Cast *cast;
    u8 unk11C[4];
    ActorData *data;
} Actor;
typedef struct  {
    s32 character;
    u8 unk4[0xDC];
} Party;
typedef struct  {
    u32 words[3];
} Texture;
typedef struct  {
    u32 words;
    u8 unk4[0x28];
} Image;
typedef struct  {
    Texture *items;
    s32 count;
} Bank;
extern Party btlParty[];
extern s32 *btlReadBuffer;
extern void *D_001657F0;
extern Texture D_00165E00[];
extern volatile Bank D_00165E40;
extern s32 D_00170904;
extern s32 D_00170908;
extern s32 D_00165678;
extern s32 D_0016B998[][3];
extern s32 ArchiveReadAsync(s32, s32, void *);
extern void *PackEntry(s32 *, s32);
extern void *PackEntryCopy(s32 *, s32);
extern void BattleFree(void *);
extern void VoicePlayStream(s32);

void SpellPortraitLoad(Actor *actor) {
    Cast *cast = actor->cast;
    s32 i;
    s32 temp_new;
    temp_new = *((s32 *) 0x10077C);
    switch (cast->state) {
        case 1: {
            Image images[5];
            Image *image;
            Texture *texture;
            Party *party;
            s32 sizeA[4];
            s32 sizeB[4];
            s32 bank[4];
            s32 baseA;
            s32 baseB;
            switch (D_00170904) {
                case 1:
                    if (ArchiveReadAsync(2, 0x11, 0) != 0) {
                    image = images;
                    texture = D_00165E00;
                    party = btlParty;
                    for (i = 3; i >= 0; i--) {
                        ((void (*)(Image *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(image, PackEntry(btlReadBuffer, (party->character == 0) ? (0) : (party->character - 1)), 0, 0, 0);
                        {
                            u32 *p = ((u32 *(*)(s32 *, s32 *, u32)) (*((s32 *) 0x100778)))(sizeA, &baseA, image->words);
                            if (p != 0) {
                                p -= 2;
                                *p |= 0x8000;
                            }
                        }
                        ((void (*)()) (*((s32 *) 0x100A20)))(texture, image, 0, 0);
                        image++;
                        texture++;
                        party++;
                    }
                    for (i = 0; i < 1; i++) {
                        ((void (*)(Image *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(image, PackEntry(btlReadBuffer, i + 7), 0, 0, 0);
                        {
                            u32 *p = ((u32 *(*)(s32 *, s32 *, u32)) (*((s32 *) 0x100778)))(sizeB, &baseB, image->words);
                            if (p != 0) {
                                p -= 2;
                                *p |= 0x8000;
                            }
                        }
                        ((void (*)()) (*((s32 *) 0x100A20)))(texture, image, 0);
                        texture++;
                        image++;
                    }
                    D_00165E40.items = D_00165E00;
                    do {
                    }
                    while (0);
                    D_00165E40.count = 5;
                    D_00170904++;
                    D_00170908 = 0;
                }
                    break;
                case 2:
                    if (D_00170908 < 5) {
                    bank[0] = (s32) (&D_00165E00[D_00170908]);
                    bank[1] = 1;
                    ((s32 (*)()) temp_new)(bank, actor);
                    D_00170908++;
                } else {
                    D_00170904 = 1;
                    D_001657F0 = PackEntryCopy(btlReadBuffer, 8);
                    BattleFree(btlReadBuffer);
                    cast->state++;
                }
                    break;
            }
            break;
        }
        case 2:
            VoicePlayStream(D_0016B998[actor->data->record - 1][D_00165678]);
            cast->state++;
            break;
        case 3: {
            s32 status[4];
            ((s32 (*)(s32, s32 *)) (*((s32 *) 0x10222C)))(0x7D, status);
            if (((u8) (status[0] - 1)) < 2) {
                cast->state = 0;
            }
            break;
        }
    }
}
