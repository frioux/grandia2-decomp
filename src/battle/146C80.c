#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 character;
    u8 unk4[0xDC];
} Party;

typedef struct {
    s32 kind;
    u8 unk4[0x204];
} Enemy;

extern s32 btlLoadUnit;
extern s32 btlPictureStage;
extern void *btlWorkBuffer;
extern Party btlParty[];
extern Enemy D_00163268[];
extern s32 BtlChrMotionsLoadAsync(Party *member);
extern s32 BtlEnemyMotionsLoadAsync(Enemy *enemy);
extern void BtlLoadCommonPictures(void);
extern void BtlScreenTexRelease(void);

s32 BtlLoadAsyncStep(void) {
    if (btlLoadUnit < 4) {
        if (btlParty[btlLoadUnit].character != 0) {
            if (BtlChrMotionsLoadAsync(&btlParty[btlLoadUnit]) != 0) {
                btlLoadUnit++;
            }
        } else {
            btlLoadUnit++;
        }
    } else if (btlLoadUnit < 12) {
        if (D_00163268[btlLoadUnit].kind != 0) {
            if (BtlEnemyMotionsLoadAsync(&D_00163268[btlLoadUnit]) != 0) {
                btlLoadUnit++;
            }
        } else {
            btlLoadUnit++;
        }
    } else if (btlLoadUnit == 12) {
        BtlLoadCommonPictures();
        if (btlPictureStage == 0) {
            btlLoadUnit++;
            memFree(btlWorkBuffer);
            btlWorkBuffer = 0;
            BtlScreenTexRelease();
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}
