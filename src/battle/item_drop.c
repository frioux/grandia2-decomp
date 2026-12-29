/* What beaten enemies drop: what it is, and the coins and things that fall,
 * lie there for a while and fade. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_drop.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_handoff.h"
#include "btl_result.h"
#include "btl_sound.h"
#include "btl_tables.h"
#include "btl_unit.h"

#define DROP_COINS 12       /* of the larger purses */
#define COIN_FLOOR 0.9f
#define ITEM_FLOOR 0.1f

typedef struct {
    NJS_VECTOR p;
    NJS_VECTOR v;           /* +0xC */
    s32 tilt;               /* +0x18 */
    s32 tiltSpeed;
    s32 turn;               /* +0x20 */
    s32 turnSpeed;
    s32 bounces;            /* +0x28 */
} DropCoin;

typedef struct {
    s32 kind;               /* DROP_... below 3, else the model of an item */
    s32 bounces;
    s32 time;               /* +0x8 */
    f32 fade;
    f32 velocity;           /* +0x10: of an item */
    NJS_VECTOR p;           /* +0x14 */
    DropCoin *coins;        /* +0x20 */
} DropObject;

/* an enemy with this much money leaves a purse */
typedef struct {
    s32 low;
    s32 high;
} MoneyTiers;

extern DropObject *btlDropObjs[DROPS];
extern MoneyTiers btlDropMoneyTiers;
extern s32 btlUnitDropBonus[];
extern u8 btlSaveItemCounts[];

extern BtlTexList *btlDropItemTexList;
extern NJS_OBJECT *btlDropItemModels[ITEM_MODELS];
extern NJS_OBJECT *btlDropCoinModel;
extern BtlTexList *btlDropCoinTextures;
extern NJS_OBJECT *btlDropCoinModelKind1; /* of DROP_PURSE */
extern BtlTexList *btlDropCoinTexturesKind1;

extern BtlTexList btlShadowTexList;
extern f32 envShadowMatrix[];

void BtlDropCoinsUpdate(DropObject *drop);
void BtlDropCoinsDraw(DropObject *drop);
void BtlDropItemUpdate(DropObject *drop);
void BtlDropItemDraw(DropObject *drop);

/* Loads the models of items (archive 2, file 14), or takes the field's. */
void BtlDropItemModelsLoad(void) {
    u8 *entry;
    s32 i;
    s32 j;

    if (btlStartMode == 0) {
        if (ArchiveRead(2, 14, btlWorkBuffer) != 0) {
            entry = PackEntry(btlWorkBuffer, 1);
            btlDropItemTexList = BtlChunkUnpackAlloc(&entry);
            btlDropItemModels[0] = BtlChunkUnpackAlloc(&entry);
            btlDropItemModels[0]->evalflags &= ~7;
            for (i = 1; i < ITEM_MODELS; i++) {
                entry = PackEntry(btlWorkBuffer, i);
                if (entry != btlWorkBuffer) {
                    btlDropItemModels[i] = BtlChunkUnpackAlloc(&entry);
                    btlDropItemModels[i]->evalflags &= ~7;
                } else {
                    btlDropItemModels[i] = btlDropItemModels[0];
                }
            }
            BtlTexListLoadPack(btlWorkBuffer, btlDropItemTexList);
        }
    } else {
        btlDropItemTexList = btlHandoff->itemTextures;
        for (j = 0; j < ITEM_MODELS; j++) {
            btlDropItemModels[j] = btlHandoff->itemModels[j];
            if (btlDropItemModels[j] == NULL) {
                btlDropItemModels[j] = btlHandoff->itemModels[1];
            }
            btlDropItemModels[j]->evalflags &= ~7;
        }
    }
}

void BtlDropModelsLoad(void *pack) {
    u8 *entry;

    entry = PackEntry(pack, 7);
    btlDropCoinTextures = BtlChunkUnpackAlloc(&entry);
    btlDropCoinModel = BtlChunkUnpackAlloc(&entry);
    btlDropCoinModel->evalflags &= ~7;
    entry = PackEntry(pack, 8);
    btlDropCoinTexturesKind1 = BtlChunkUnpackAlloc(&entry);
    btlDropCoinModelKind1 = BtlChunkUnpackAlloc(&entry);
    btlDropCoinModelKind1->evalflags &= ~7;
    BtlTexListLoadPack(pack, btlDropCoinTextures);
    BtlTexListLoadPack(pack, btlDropCoinTexturesKind1);
}

#define GEAR(unit, n) btlUnits[unit].sheet.equip[n]

/* Decides what each enemy will drop: one of its two items, or a purse by its
 * money, and how good a find it is. An item of rate 120 is there once only: not
 * if another enemy drops it, or the party has it. */
void BtlSpoilsRoll(void) {
    f32 rate[2];
    Actor *unit;
    EnemyData *enemy;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 bonus;
    s32 base;
    f32 r;
    f32 roll;

    {
        DropObject **slot;

        for (k = 0, slot = btlDropObjs; k < DROPS; k++, slot++) {
            *slot = NULL;
        }
    }
    for (m = 0; m < DROPS; m++) {
        btlReward.drops[m].count = 0;
        btlDropPurses[m] = 0;
    }
    btlReward.experience = 0;
    btlDropPurseCount = 0;
    btlReward.money = 0;
    btlReward.skill = 0;
    btlReward.magic = 0;
    if (btlStartMode == 0) {
        btlDropMoneyTiers.low = 100;
        btlDropMoneyTiers.high = 500;
    } else {
        btlDropMoneyTiers.low = btlHandoff->purseMoney;
        btlDropMoneyTiers.high = btlHandoff->richPurseMoney;
    }
    bonus = 0;
    for (i = 0, unit = btlUnits; i < PARTY_UNITS; i++, unit++) {
        if (unit->life >= UNIT_IN_FIGHT) {
            bonus += btlUnitDropBonus[i];
        }
    }
    unit = &btlUnits[PARTY_UNITS];
    base = bonus - 120;
    for (i = PARTY_UNITS; i < BATTLE_UNITS; i++, unit++) {
        unit->sheet.drop = 0;
        if (unit->life > UNIT_NONE) {
            enemy = ENEMY(unit);
            if (enemy->template.itemRates[1] == 120) {
                for (n = i - 1; n >= PARTY_UNITS; n--) {
                    if ((u16)btlUnits[n].sheet.drop == enemy->template.items[1]) {
                        break;
                    }
                }
                if (n >= 4 || (s8)btlSaveItemCounts[enemy->template.items[1]] > 0) {
                    enemy->template.items[1] = 0;
                } else {
                    for (n = 0; n < PARTY_UNITS; n++) {
                        if (GEAR(n, 0) == enemy->template.items[1] ||
                            GEAR(n, 1) == enemy->template.items[1] ||
                            GEAR(n, 2) == enemy->template.items[1] ||
                            GEAR(n, 3) == enemy->template.items[1] ||
                            GEAR(n, 4) == enemy->template.items[1] ||
                            GEAR(n, 5) == enemy->template.items[1]) {
                            break;
                        }
                    }
                    if (n < 4) {
                        enemy->template.items[1] = 0;
                    }
                }
            }
            if (enemy->template.itemRates[0] == 120) {
                for (j = i - 1; j >= PARTY_UNITS; j--) {
                    if ((u16)btlUnits[j].sheet.drop == enemy->template.items[0]) {
                        break;
                    }
                }
                if (j >= 4 || (s8)btlSaveItemCounts[enemy->template.items[0]] > 0) {
                    enemy->template.items[0] = 0;
                } else {
                    for (j = 0; j < 4; j++) {
                        if (GEAR(j, 0) == enemy->template.items[0] ||
                            GEAR(j, 1) == enemy->template.items[0] ||
                            GEAR(j, 2) == enemy->template.items[0] ||
                            GEAR(j, 3) == enemy->template.items[0] ||
                            GEAR(j, 4) == enemy->template.items[0] ||
                            GEAR(j, 5) == enemy->template.items[0]) {
                            break;
                        }
                    }
                    if (j < 4) {
                        enemy->template.items[0] = 0;
                    }
                }
            }
            if (enemy->template.itemRates[1] > 120) {
                rate[1] = (enemy->template.itemRates[1] + base) * 0.1f;
            } else {
                rate[1] = enemy->template.itemRates[1] + bonus;
            }
            if (enemy->template.itemRates[0] > 120) {
                rate[0] = (enemy->template.itemRates[0] + base) * 0.1f;
            } else {
                rate[0] = enemy->template.itemRates[0] + bonus;
            }
            if (enemy->template.items[1] != 0 && RANDOM() * 99.9f < rate[1]) {
                unit->sheet.drop = enemy->template.items[1];
            } else if (enemy->template.items[0] != 0 && RANDOM() * 99.9f < rate[0]) {
                unit->sheet.drop = enemy->template.items[0];
            } else {
                if (enemy->template.money >= btlDropMoneyTiers.high) {
                    unit->sheet.drop = DROP_RICH_PURSE;
                } else if (enemy->template.money >= btlDropMoneyTiers.low) {
                    unit->sheet.drop = DROP_PURSE;
                }
                if (enemy->template.money > 0) {
                    r = RANDOM();
                    if (r < 0.01f) {
                        unit->sheet.drop += 2 * FIND_BETTER;
                    } else if (r < 0.05f) {
                        unit->sheet.drop += FIND_BETTER;
                    }
                } else {
                    unit->sheet.drop = DROP_NOTHING;
                }
            }
            if (unit->sheet.drop >= DROP_NOTHING) {
                roll = RANDOM();
                if (gSpecialBattle == 0x69) {
                    unit->sheet.drop += 2 * FIND_BETTER;
                } else {
                    switch (gItems[unit->sheet.drop].rare) {
                    case 3:
                        if (roll < 0.95f) {
                            unit->sheet.drop += 3 * FIND_BETTER;
                        } else if (roll < 0.99f) {
                            unit->sheet.drop += 2 * FIND_BETTER;
                        } else {
                            unit->sheet.drop += FIND_BETTER;
                        }
                        break;
                    case 2:
                        if (roll < 0.05f) {
                            unit->sheet.drop += 3 * FIND_BETTER;
                        } else if (roll < 0.65f) {
                            unit->sheet.drop += 2 * FIND_BETTER;
                        } else if (roll < 0.9f) {
                            unit->sheet.drop += FIND_BETTER;
                        }
                        break;
                    case 1:
                        if (roll < 0.02f) {
                            unit->sheet.drop += 3 * FIND_BETTER;
                        } else if (roll < 0.12f) {
                            unit->sheet.drop += 2 * FIND_BETTER;
                        } else if (roll < 0.8f) {
                            unit->sheet.drop += FIND_BETTER;
                        }
                        break;
                    case 0:
                        if (roll < 0.01f) {
                            unit->sheet.drop += 3 * FIND_BETTER;
                        } else if (roll < 0.05f) {
                            unit->sheet.drop += 2 * FIND_BETTER;
                        } else if (roll < 0.4f) {
                            unit->sheet.drop += FIND_BETTER;
                        }
                        break;
                    }
                }
            }
        }
    }
}

void BtlDropModelsRelease(void) {
    njReleaseTexture(btlDropCoinTextures);
    njReleaseTexture(btlDropCoinTexturesKind1);
}

/* An enemy drops something, which goes to the spoils of the fight. */
void BtlEnemyDrop(s32 type, NJS_VECTOR *p) {
    DropObject *drop;
    DropCoin *coin;
    s32 i;
    s32 j;
    s32 k;

    if (type == DROP_NOTHING) {
        return;
    }
    {
        DropObject **slot = btlDropObjs;

        for (i = 0; i < DROPS; i++, slot++) {
            if (*slot == NULL) {
                break;
            }
        }
    }
    if (i < DROPS) {
        drop = BattleAlloc(sizeof(DropObject));
        drop->bounces = 0;
        btlDropObjs[i] = drop;
        drop->fade = 1.0f;
        drop->time = 0;
        drop->p = *p;
        drop->coins = NULL;
        if (type < DROP_NOTHING) {
            if (btlDropPurseCount < DROPS) {
                btlDropPurses[btlDropPurseCount++] = type + 1;
            }
            drop->kind = type;
            if (type == DROP_COIN) {
                DropCoin *one;

                one = BattleAlloc(sizeof(DropCoin));
                drop->coins = one;
                one->p = *p;
                one->v.x = 0.0f;
                one->v.z = 0.0f;
                one->p.y = 100.0f;
                one->v.y = 10.0f;
                one->tilt = RANDOM() * 65536.0f;
                one->turn = RANDOM() * 65536.0f;
                one->tiltSpeed = 8192.0f - RANDOM() * 16384.0f;
                one->turnSpeed = 8192.0f - RANDOM() * 16384.0f;
                one->bounces = 0;
            } else {
                coin = drop->coins = BattleAlloc(DROP_COINS * sizeof(DropCoin));
                for (j = 0; j < DROP_COINS; j++, coin++) {
                    coin->p = *p;
                    coin->p.y = 100.0f;
                    coin->v.x = (RANDOM() - 0.5f) * 4.0f;
                    coin->v.y = RANDOM() * 10.0f;
                    coin->v.z = (RANDOM() - 0.5f) * 4.0f;
                    coin->tilt = RANDOM() * 65536.0f;
                    coin->turn = RANDOM() * 65536.0f;
                    coin->tiltSpeed = 8192.0f - RANDOM() * 16384.0f;
                    coin->turnSpeed = 8192.0f - RANDOM() * 16384.0f;
                    coin->bounces = 0;
                }
            }
        } else {
            drop->kind = (s8)gItems[type].icon;
            drop->velocity = 10.0f;
            drop->p.y = 100.0f;
            for (k = 0; k < 8; k++) {
                if (btlReward.drops[k].count > 0 && btlReward.drops[k].item == type) {
                    btlReward.drops[k].count++;
                    return;
                }
            }
            for (k = 0; k < 7; k++) {
                if (btlReward.drops[k].count == 0) {
                    break;
                }
            }
            btlReward.drops[k].count = 1;
            btlReward.drops[k].item = type;
        }
    }
}

/* Moves what lies about, and fades it after 224 frames. */
void BtlDropObjsUpdate(void) {
    DropObject **drop;
    s32 i;

    for (i = 0, drop = btlDropObjs; i < DROPS; i++, drop++) {
        if (*drop != NULL) {
            if ((*drop)->kind < DROP_NOTHING) {
                BtlDropCoinsUpdate(*drop);
            } else {
                BtlDropItemUpdate(*drop);
            }
            if (++(*drop)->time >= 224) {
                (*drop)->fade -= 1.0f / 32.0f;
                if ((*drop)->fade <= 0.0f) {
                    if ((*drop)->coins != NULL) {
                        BattleFree((*drop)->coins);
                    }
                    BattleFree(*drop);
                    *drop = NULL;
                }
            }
        }
    }
}

void BtlDropObjsDraw(void) {
    f32 color[4];
    DropObject **drop;
    s32 i;

    for (i = 0, drop = btlDropObjs; i < DROPS; i++, drop++) {
        if (*drop != NULL) {
            if ((*drop)->fade < 1.0f) {
                njControl3D(0x920);
                njSetConstantAttr(0xFFFFFFFF, 0x800);
                color[0] = (*drop)->fade - 1.0f;
                color[1] = color[2] = color[3] = 0.0f;
                njSetConstantMaterial(color);
            } else {
                njControl3D(0x100);
            }
            if ((*drop)->kind < DROP_NOTHING) {
                BtlDropCoinsDraw(*drop);
            } else {
                BtlDropItemDraw(*drop);
            }
        }
    }
    color[0] = color[1] = color[2] = color[3] = 1.0f;
    njSetConstantMaterial(color);
    njControl3D(0x100);
}

/* Tumbles the coins until they lie flat. */
void BtlDropCoinsUpdate(DropObject *drop) {
    s32 count = DROP_COINS;
    DropCoin *coin = drop->coins;

    if (drop->kind == DROP_COIN) {
        count = 1;
    }
    for (; count > 0; count--, coin++) {
        if (coin->p.y == COIN_FLOOR && coin->v.y == 0.0f) {
            coin->turnSpeed &= 0xFFFF;
            coin->tilt = (s32)((0x8000 - coin->tilt) * 0.9f + 32768.0f) & 0xFFFF;
            if (coin->turnSpeed <= 0x7FFF) {
                coin->turnSpeed = coin->turnSpeed * 0.9f;
            } else {
                coin->turnSpeed = 65536.0f - (0x10000 - coin->turnSpeed) * 0.9f;
            }
            coin->turn += coin->turnSpeed;
        } else {
            coin->v.y -= 1.0f;
            coin->p.x += coin->v.x;
            coin->p.y += coin->v.y;
            coin->p.z += coin->v.z;
            coin->tilt += coin->tiltSpeed;
            coin->turn += coin->turnSpeed;
            if (coin->p.y <= COIN_FLOOR) {
                if (coin->bounces == 0) {
                    SePlay(0x21, NULL);
                    coin->bounces++;
                }
                coin->v.x *= 0.5f;
                coin->v.z *= 0.5f;
                coin->v.y *= -0.5f;
                if (coin->v.y <= 1.0f) {
                    coin->p.y = COIN_FLOOR;
                    coin->v.y = 0.0f;
                    coin->tilt &= 0xFFFF;
                    if (coin->tilt < 0x4000) {
                        coin->tilt += 0x8000;
                    } else if (coin->tilt > 0xBFFF) {
                        coin->tilt -= 0x8000;
                    }
                } else {
                    coin->p.y = 2 * COIN_FLOOR - coin->p.y;
                    coin->tilt &= 0xFFFF;
                    if (coin->tilt < 0x4000) {
                        coin->tiltSpeed = coin->v.y * -1024.0f;
                    } else if (coin->tilt > 0x7FFF) {
                        if (coin->tilt > 0xBFFF) {
                            coin->tiltSpeed = coin->v.y * 1024.0f;
                        } else {
                            coin->tiltSpeed = coin->v.y * -1024.0f;
                        }
                    } else {
                        coin->tiltSpeed = coin->v.y * 1024.0f;
                    }
                    coin->turnSpeed &= 0xFFFF;
                    if (coin->turnSpeed <= 0x7FFF) {
                        coin->turnSpeed = coin->turnSpeed * 0.9f;
                    } else {
                        coin->turnSpeed = 65536.0f - (0x10000 - coin->turnSpeed) * 0.9f;
                    }
                }
            }
        }
    }
}

/* Draws the coins, and then their shadows. */
void BtlDropCoinsDraw(DropObject *drop) {
    NJS_VECTOR direction;
    EnvLight *light;
    NJS_OBJECT *model;
    DropCoin *coin;
    s32 count;

    njCnkSetGaMultiAmbient(0.2f, 0.2f, 0.2f);
    njCnkSetGaMultiLightNum(1);
    light = &btlLight;
    direction = light->direction;
    njUnitVector(&direction);
    njCnkSetGaMultiLightVector(direction.x, direction.y, direction.z);
    njCnkSetGaMultiLightColor(1, 1.0f, 1.0f, 1.0f);
    njCnkSetGaMultiLightSpecular(1, 1);
    njCnkSetGaMultiLightSpecularIntensity(1, 0.5f);
    njCnkSetGaMultiLightAlpha(1, 0.0f);
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
    coin = drop->coins;
    if (drop->kind == DROP_PURSE) {
        model = btlDropCoinModelKind1;
        njSetTexture(btlDropCoinTexturesKind1);
    } else {
        model = btlDropCoinModel;
        njSetTexture(btlDropCoinTextures);
    }
    count = drop->kind == DROP_COIN ? 1 : DROP_COINS;
    for (; count > 0; count--) {
        model->pos.x = coin->p.x;
        model->ang[0] = coin->tilt;
        model->pos.y = coin->p.y;
        model->ang[1] = coin->turn;
        model->pos.z = coin->p.z;
        coin++;
        njCnkGaMultiDrawObject(model);
    }
    njSetTexture(&btlShadowTexList);
    njPushMatrixEx();
    njMultiMatrix(0, envShadowMatrix);
    njCnkSetEasyLightColor((f32)(envStageParam.shadowRed >> 16) * (1.0f / 256.0f),
                           (f32)(envStageParam.shadowGreen >> 8) * (1.0f / 256.0f),
                           (f32)envStageParam.shadowBlue * (1.0f / 256.0f));
    njCnkSetEasyLightIntensity(0.0f, 1.0f);
    njCnkSetEasyLight(0.0f, 0.5f, 0.5f);
    coin = drop->coins;
    if (drop->kind == DROP_PURSE) {
        model = btlDropCoinModelKind1;
    } else {
        model = btlDropCoinModel;
    }
    count = drop->kind == DROP_COIN ? 1 : DROP_COINS;
    for (; count > 0; count--) {
        model->pos.x = coin->p.x;
        model->ang[0] = coin->tilt;
        model->pos.y = coin->p.y;
        model->ang[1] = coin->turn;
        model->pos.z = coin->p.z;
        coin++;
        njCnkEasyDrawObject(model);
    }
    njPopMatrixEx();
    DrawViewSet(0);
}

/* Lets an item fall and bounce until it lies. */
void BtlDropItemUpdate(DropObject *drop) {
    if (drop->p.y != ITEM_FLOOR || drop->velocity != 0.0f) {
        drop->velocity -= 1.0f;
        drop->p.y += drop->velocity;
        if (drop->p.y <= ITEM_FLOOR) {
            if (drop->bounces == 0) {
                SePlay(9, NULL);
                drop->bounces++;
            }
            drop->velocity *= -0.25f;
            if (drop->velocity <= 1.0f) {
                drop->p.y = ITEM_FLOOR;
                drop->velocity = 0.0f;
            } else {
                drop->p.y = 2 * ITEM_FLOOR - drop->p.y;
            }
        }
    }
}

/* Draws an item and its shadow. */
void BtlDropItemDraw(DropObject *drop) {
    NJS_VECTOR direction;
    NJS_OBJECT *model;

    njSetTexture(btlDropItemTexList);
    njCnkSetSimpleLightColor(btlLight.sun.r, btlLight.sun.g, btlLight.sun.b);
    njCnkSetSimpleLightIntensity(btlLight.sun.intensity * btlLight.level, btlLight.ambient);
    njCalcVector(0, &btlLight.direction, &direction);
    njCnkSetSimpleLight(direction.x, direction.y, direction.z);
    model = btlDropItemModels[drop->kind];
    model->pos.x = drop->p.x;
    model->pos.y = drop->p.y;
    model->pos.z = drop->p.z;
    njCnkSimpleDrawObject(model);
    njSetTexture(&btlShadowTexList);
    njPushMatrixEx();
    njMultiMatrix(0, envShadowMatrix);
    njCnkSetEasyLightColor((f32)(envStageParam.shadowRed >> 16) * (1.0f / 256.0f),
                           (f32)(envStageParam.shadowGreen >> 8) * (1.0f / 256.0f),
                           (f32)envStageParam.shadowBlue * (1.0f / 256.0f));
    njCnkSetEasyLightIntensity(0.0f, 1.0f);
    njCnkSetEasyLight(0.0f, 0.0f, 1.0f);
    njCnkEasyDrawObject(btlDropItemModels[drop->kind]);
    njPopMatrixEx();
    DrawViewSet(0);
}
