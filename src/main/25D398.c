#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} E;
typedef struct {
    E *unk0;
    s32 count;
} List;
extern List njSingleTexList;
extern E njSingleTexName;
extern List *njCurrentTexList;
extern s32 njCurrentTextureNum;
extern s32 thTexMemListFind(void);

s32 njSetTextureNumG(void) {
    s32 entry = thTexMemListFind();

    if (entry == 0) {
        return -1;
    }
    njSingleTexList.unk0 = &njSingleTexName;
    njSingleTexName.unk8 = entry;
    njSingleTexList.count = 1;
    njCurrentTextureNum = 0;
    njCurrentTexList = &njSingleTexList;
    return 1;
}
