/* Parked: score 1415. Sets up a member's sheet from its level table; the special-battle index select and register allocation differ. */
#include "common.h"

typedef struct  {
    s32 exp;
    u8 unk4[2];
    u8 unk6[2];
    u8 unk8[2];
    u8 unkA[2];
    u8 unkC[0x44];
} Record;
typedef struct  {
    s32 exp;
    u16 hp;
    u16 mp;
    u16 sp;
    u16 stats[6];
    u8 skill;
    u8 unk17;
} Level;
typedef struct  {
    u8 unk0[0x12];
    u8 level;
    u8 unk13;
    s32 exp;
    s32 next;
    s16 hp;
    s16 max_hp;
    s16 mp;
    s16 max_mp;
    s16 sp;
    s16 max_sp;
    u16 stats[6];
    u8 unk34[0x18];
    u8 skill;
    u8 unk4D[0x1A];
    u8 unk68;
    u8 unk67;
    u8 unk69[3];
} Sheet;
typedef struct  {
    s32 id;
    u8 unk4[0xC];
    Sheet *sheet;
} Member;
typedef struct  {
    u8 unk0[0x70];
    f32 speed;
    u8 unk74[0xB8];
    s32 exp;
    u8 unk130[0x30];
    s32 bonus[6];
} Actor;
typedef struct  {
    s32 exp;
    s16 gains[6];
    u8 unk10[0x2C];
    s16 speed;
    u8 unk3E[0x12];
} Kind;
extern Sheet *D_00161B04;
extern Kind *btlChrParams;
extern Level (*gLevelTables)[99];
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern Sheet *BattleAlloc(s32);

void PartySheetInit(Actor *actor, Member *member) {
    Sheet *sheet;
    Level *row;
    int new_var;
    s32 exp;
    actor->speed = btlChrParams[member->id - 1].speed;
    if ((((u32) (gSpecialBattle - 0x65)) < 5) || (btlStartMode == 0)) {
        sheet = BattleAlloc(0x6C);
        member->sheet = sheet;
        if (((u32) (gSpecialBattle - 0x65)) < 5) {
            Kind *special = &btlChrParams[(gSpecialBattle >= 0x68) ? (gSpecialBattle - 0x5D) : (gSpecialBattle - 0x5E)];
            actor->exp = special->exp;
            actor->bonus[0] = special->gains[0];
            actor->bonus[1] = special->gains[1];
            actor->bonus[2] = special->gains[2];
            actor->bonus[3] = special->gains[3];
            actor->bonus[4] = special->gains[4];
            actor->bonus[5] = special->gains[5];
        }
        exp = actor->exp;
        sheet->level = 0;
        sheet->skill = 0;
        sheet->exp = exp;
        sheet->hp = 0;
        sheet->mp = 0;
        sheet->sp = 0;
        sheet->stats[0] = 0;
        new_var = 1;
        sheet->stats[new_var] = 0;
        sheet->stats[2] = 0;
        sheet->stats[3] = 0;
        sheet->stats[4] = 0;
        sheet->stats[5] = 0;
        row = gLevelTables[member->id - new_var];
        while (exp >= row->exp) {
            row++;
            sheet->level++;
        }
        sheet->next = row->exp - exp;
        row = gLevelTables[member->id - new_var];
        for (exp = sheet->level; exp > 0; exp--) {
            sheet->hp += row->hp;
            sheet->mp += row->mp;
            sheet->sp += row->sp;
            sheet->stats[0] += row->stats[0];
            sheet->stats[1] += row->stats[1];
            sheet->stats[2] += row->stats[2];
            sheet->stats[3] += row->stats[3];
            sheet->stats[4] += row->stats[4];
            sheet->stats[5] += row->stats[5];
            sheet->skill += row->skill;
            row++;
        }
        sheet->max_hp = sheet->hp;
        sheet->max_mp = sheet->mp;
        sheet->max_sp = sheet->sp;
        sheet->unk68 = 0;
        sheet->unk67 = 0;
    } else {
        member->sheet = &D_00161B04[member->id - 1];
    }
}
