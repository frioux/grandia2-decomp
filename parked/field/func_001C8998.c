/* Score 6345: 12 instructions shorter than the disc, jump table differs. */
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

Member1C8998 *func_001C8998(Member1C8998 *m, s8 slot, s16 item, s8 mode) {
    Item1C8998 *it = mapModelTable;
    Pack1C8998 *pack = gSaveData;
    Gear1C8998 *gear;
    s32 old;
    s32 id;
    s32 i;
    s16 hp;
    s16 mp;
    s16 sp;
    s16 ap;
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4;
    it += item;
    if (item != 0) {
        if ((mode == 1) && (pack->count[item] == 0)) {
            return m;
        }
        if (it->data == 0xFFFFFFFF) {
            return m;
        }
        if (slot == (-1)) {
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
    m->hp = (hp = m->baseHp);
    m->mp = (mp = m->baseMp);
    m->sp = (sp = m->baseSp);
    m->ap = (ap = m->baseAp);
    b0 = 0;
    b4 = 0;
    b1 = 0;
    do {
    }
    while (0);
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
            gear = (Gear1C8998 *) (((u8 *) mapModelTable) + mapModelTable[id].data);
            hp += gear->hp;
            do {
            }
            while (0);
            m->hp = hp;
            do {
            }
            while (0);
            mp += gear->mp;
            m->mp = mp;
            sp += gear->sp;
            m->sp = sp;
            ap += gear->ap;
            m->ap = ap;
            if (i != 0) {
                do {
                    b0 += gear->bonus[0];
                }
                while (0);
                do {
                }
                while (0);
                m->bonus[0] = b0;
                b4 += gear->bonus[4];
                m->bonus[4] = b4;
                do {
                    b1 += gear->bonus[1];
                }
                while (0);
                m->bonus[1] = b1;
                b2 += gear->bonus[2];
                m->bonus[2] = b2;
                b3 += gear->bonus[3];
                m->bonus[3] = b3;
                m->ward |= gear->ward;
            }
        }
    }
    if (hp > 999) {
        m->hp = 999;
    }
    if (mp > 999) {
        m->mp = 999;
    }
    if (sp > 999) {
        m->sp = 999;
    }
    if (ap > 999) {
        m->ap = 999;
    }
    if (b0 > 10) {
        m->bonus[0] = 10;
        b0 = 10;
    }
    if (b0 < (-10)) {
        m->bonus[0] = -10;
    }
    do {
        if (b4 > 10) {
            m->bonus[4] = 10;
            b4 = 10;
        }
    }
    while (0);
    if (b4 < (-10)) {
        m->bonus[4] = -10;
    }
    do {
        do {
            if (b1 > 10) {
                m->bonus[1] = 10;
                b1 = 10;
            }
        }
        while (0);
    }
    while (0);
    if (b1 < (-10)) {
        m->bonus[1] = -10;
    }
    do {
        if (b2 > 10) {
            m->bonus[2] = 10;
            b2 = 10;
        }
    }
    while (0);
    if (b2 < (-10)) {
        m->bonus[2] = -10;
    }
    do {
        if (b3 > 10) {
            m->bonus[3] = 10;
            b3 = 10;
        }
    }
    while (0);
    if (b3 < (-10)) {
        m->bonus[3] = -10;
    }
    return m;
}
