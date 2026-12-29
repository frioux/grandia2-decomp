/* parked (score 240, 12 bytes short): the two table copies and the list
 * setup are scheduled differently */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[0x3A];
    s8 unk3A;
    s8 unk3B;
    u8 unk3C;
    u8 pad3D[3];
    s32 unk40;
    u32 effect; /* offset of its Effect, or -1 */
    u32 motion; /* offset of its Motion, or -1 */
    u8 pad4C[4];
} Skill;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    s8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    u8 unk1A;
} SkillEffect;

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s8 unkA;
    u8 padB;
    s8 unkC;
    s8 unkD;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s8 unk18;
    s8 unk19;
    s8 unk1A;
    s8 unk1B;
    s8 unk1C;
    u8 unk1D;
} SkillMotion;

typedef struct {
    u8 pad0[0x24];
    s8 level[1];
} SkillSet;

typedef struct {
    f32 x;
    f32 y;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    u8 *unk18;
    char **items;
} List;

typedef struct {
    char item[5][4]; /* five pointers, copied bytewise */
} Items;

typedef struct {
    char *item[7];
} Help;

extern s32 D_00236B64; /* skill shown */
extern s32 D_00246610; /* which of its two records */
extern SkillSet *gSaveData;
extern u8 *mapModelTable; /* the skill file */
extern u8 gMenuTextTexList[];
extern Items D_0023E0E0;
extern Help D_0023E0F8;
extern void DrawSprite2D(List *, s32, s32, f32);
extern void MenuDrawWindow(Help *, s32);

/* prints one skill's data */
void DebugItemCountsDraw(void) {
    List list;
    Items items = D_0023E0E0;
    Help help = D_0023E0F8;
    Skill *skill = (Skill *) mapModelTable;
    SkillSet *set = gSaveData;
    s32 line = 0xC;
    void (*print)(s32, const char *, ...);
    skill += D_00236B64;
    list.unk14 = 0;
    print = (void (*)(s32, const char *, ...))(*((s32 *) 0x100810));
    list.unk8 = 0;
    list.unk18 = gMenuTextTexList;
    list.unkC = 1.0f;
    list.items = (char **) items.item;
    list.unk10 = 1.0f;
    print(0x20005, STR_0023E118, D_00236B64);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160006, STR_0023E128, set->level[D_00236B64]);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20008, STR_0023E138, skill->unk3A);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20009, STR_0023E148, skill->unk3B);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000A, STR_0023E158, skill->unk3C);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000B, STR_0023E168, skill->unk3C);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160008, STR_0023E178, skill->unk40);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160009, STR_0023E188, skill->effect);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000A, STR_0023E1A0, skill->motion);
    if (D_00246610 == 0) {
        SkillEffect *effect = (SkillEffect *) (mapModelTable + skill->effect);
        ((void (*)(u32)) (*((s32 *) 0x10081C)))(0xFFC0C000);
        ((void (*)(s32, const char *)) (*((s32 *) 0x100818)))(0x2000C, STR_0023E1B8);
        line = 0xE;
        ((void (*)(u32)) (*((s32 *) 0x10081C)))(0xFFC0C0C0);
        if (skill->effect != 0xFFFFFFFF) {
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(line | 0x20000, STR_0023E1C8);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000F, STR_0023E1E0, effect->unk2);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20010, STR_0023E1F8, effect->unk4);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20011, STR_0023E210, effect->unk6);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20012, STR_0023E228, effect->unk8);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20013, STR_0023E240, effect->unkA);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20014, STR_0023E258, effect->unkB);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20015, STR_0023E270, effect->unkC);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20016, STR_0023E288, effect->unkD);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20017, STR_0023E2A0, effect->unkE);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20018, STR_0023E2B8, effect->unkF);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000D, STR_0023E2D0, effect->unk10);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000E, STR_0023E2E0, effect->unk11);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000F, STR_0023E2F0, effect->unk12);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160010, STR_0023E300, effect->unk13);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160011, STR_0023E310, effect->unk14);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160012, STR_0023E320, effect->unk15);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160013, STR_0023E330, effect->unk16);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160014, STR_0023E340, effect->unk17);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160015, STR_0023E350, effect->unk18);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160016, STR_0023E360, effect->unk19);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x160017, STR_0023E370, effect->unk1A);
            line = 0x19;
        }
    }
    if (D_00246610 != 0) {
        SkillMotion *motion = (SkillMotion *) (mapModelTable + skill->motion);
        ((void (*)(u32)) (*((s32 *) 0x10081C)))(0xFFC0C000);
        ((void (*)(s32, const char *)) (*((s32 *) 0x100818)))(line | 0x20000, STR_0023E380);
        line += 0x1;
        ((void (*)()) (*((s32 *) 0x10081C)))(0xFFC0C0C0, 0);
        if (skill->motion != 0xFFFFFFFF) {
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E390, motion->unk0);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E3A0, motion->unk1);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E3B0, motion->unk2);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E3C0, motion->unk4);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E3D0, motion->unk6);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E3E0, motion->unk8);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E3F0, motion->unkA);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E400, motion->unkC);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E410, motion->unkD);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E420, motion->unkE);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x20000, STR_0023E430, motion->unk10);
            line -= 0xC;
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E440, motion->unk12);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E450, motion->unk14);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E460, motion->unk15);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E470, motion->unk16);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E480, motion->unk17);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E490, motion->unk18);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E4A0, motion->unk19);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E4B0, motion->unk1A);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E4C0, motion->unk1B);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E4D0, motion->unk1C);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((line++) | 0x160000, STR_0023E4E0, motion->unk1D);
        }
    }
    list.x = 128.0f;
    list.y = 408.0f;
    DrawSprite2D(&list, 0, 0x22, -16.0f);
    MenuDrawWindow(&help, 0);
}
