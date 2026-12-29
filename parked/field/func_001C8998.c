/* Score 4190: the disc works the new totals out in other registers and copies them back after the
   test of the first slot, and it keeps one more address. Jump tables differ with it. */
#include "common.h"

typedef struct {
    u8 pad0[0x28];
    u16 baseHp;
    u16 baseMp;
    u16 baseSp;
    u16 baseAp;
    u8 pad30[4];
    s16 hp;
    s16 mp;
    s16 sp;
    s16 ap;
    u8 pad3C[4];
    s16 equip[6];
    u8 pad4C[0xD];
    s8 bonus[5];
    u8 ward;
} Member1C8998;

typedef struct {
    u8 pad0[0x3A];
    u8 type;
    u8 pad3B[9];
    u32 data;
    u8 pad48[8];
} Item1C8998;

typedef struct {
    u8 pad0[2];
    u16 hp;
    u16 mp;
    u16 sp;
    u16 ap;
    u8 padA;
    u8 bonus[5];
    u8 ward;
} Gear1C8998;

typedef struct {
    u8 pad0[0x24];
    s8 count[1];
} Pack1C8998;

extern Item1C8998 *mapModelTable;
extern Pack1C8998 *gSaveData;

/* puts an item in a slot (modes 0 to 2 of mode), then adds up what the six worn items give */
Member1C8998 *func_001C8998(Member1C8998 *m, s8 slot, s16 item, s8 mode) {
    Item1C8998 *it = mapModelTable;
    Pack1C8998 *pack = gSaveData;
    Item1C8998 *items;
    Gear1C8998 *gear;
    s32 old;
    s32 id;
    s32 i;
    s32 hp;
    s32 mp;
    s32 sp;
    s32 ap;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;

    it += item;
    if (item != 0) {
        if (mode == 1 && pack->count[item] == 0) {
            return m;
        }
        if (it->data == 0xFFFFFFFF) {
            return m;
        }
        if (slot == -1) {
            slot = it->type - 4;
        }
    }
    if (mode != 3) {
        switch (slot) {
            case 0:
                old = m->equip[0];
                break;
            case 1:
                old = m->equip[1];
                break;
            case 2:
                old = m->equip[2];
                break;
            case 3:
                old = m->equip[3];
                break;
            case 4:
                old = m->equip[4];
                break;
            case 5:
                old = m->equip[5];
                break;
        }
        switch (slot) {
            case 0:
                m->equip[0] = item;
                break;
            case 1:
                m->equip[1] = item;
                break;
            case 2:
                m->equip[2] = item;
                break;
            case 3:
                m->equip[3] = item;
                break;
            case 4:
                m->equip[4] = item;
                break;
            case 5:
                m->equip[5] = item;
                break;
        }
        if (mode != 0) {
            if (mode != 1) {
                return m;
            }
            if (item != 0) {
                pack->count[item]--;
                if (pack->count[old] < 0) {
                    pack->count[old] = 0;
                }
            }
            if (old != 0) {
                pack->count[old]++;
                if (pack->count[old] >= 100) {
                    pack->count[old] = 99;
                }
            }
            return m;
        }
    }
    b0 = 0;
    ap = m->baseAp;
    m->ap = ap;
    hp = m->baseHp;
    m->hp = hp;
    mp = m->baseMp;
    m->mp = mp;
    sp = m->baseSp;
    m->sp = sp;
    b4 = 0;
    b1 = 0;
    b2 = 0;
    b3 = 0;
    m->bonus[0] = 0;
    m->bonus[4] = 0;
    m->bonus[1] = 0;
    m->bonus[2] = 0;
    m->bonus[3] = 0;
    m->ward = 0;
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                id = m->equip[0];
                break;
            case 1:
                id = m->equip[1];
                break;
            case 2:
                id = m->equip[2];
                break;
            case 3:
                id = m->equip[3];
                break;
            case 4:
                id = m->equip[4];
                break;
            case 5:
                id = m->equip[5];
                break;
        }
        if (id != 0) {
            it = mapModelTable;
            items = it;
            it += id;
            gear = (Gear1C8998 *) ((u8 *) items + it->data);
            m->hp = hp += gear->hp;
            m->mp = mp += gear->mp;
            m->sp = sp += gear->sp;
            m->ap = ap += gear->ap;
            if (i != 0) {
                m->bonus[0] = b0 += gear->bonus[0];
                m->bonus[4] = b4 += gear->bonus[4];
                m->bonus[1] = b1 += gear->bonus[1];
                m->bonus[2] = b2 += gear->bonus[2];
                m->bonus[3] = b3 += gear->bonus[3];
                m->ward |= gear->ward;
            }
        }
    }
    if ((s16) hp >= 1000) {
        m->hp = 999;
    }
    if ((s16) mp >= 1000) {
        m->mp = 999;
    }
    if ((s16) sp >= 1000) {
        m->sp = 999;
    }
    if ((s16) ap >= 1000) {
        m->ap = 999;
    }
    if ((s8) b0 > 10) {
        m->bonus[0] = b0 = 10;
    }
    if ((s8) b0 < -10) {
        m->bonus[0] = -10;
    }
    if ((s8) b4 > 10) {
        m->bonus[4] = b4 = 10;
    }
    if ((s8) b4 < -10) {
        m->bonus[4] = -10;
    }
    if ((s8) b1 > 10) {
        m->bonus[1] = b1 = 10;
    }
    if ((s8) b1 < -10) {
        m->bonus[1] = -10;
    }
    if ((s8) b2 > 10) {
        m->bonus[2] = b2 = 10;
    }
    if ((s8) b2 < -10) {
        m->bonus[2] = -10;
    }
    if ((s8) b3 > 10) {
        m->bonus[3] = b3 = 10;
    }
    if ((s8) b3 < -10) {
        m->bonus[3] = -10;
    }
    return m;
}
