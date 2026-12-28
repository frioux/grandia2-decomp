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
extern List D_0040B830;
extern E D_0040B838;
extern List *njCurrentTexList;
extern s32 njCurrentTextureNum;
extern s32 func_00273410(void);

s32 njSetTextureNumG(void) {
    s32 entry = func_00273410();

    if (entry == 0) {
        return -1;
    }
    D_0040B830.unk0 = &D_0040B838;
    D_0040B838.unk8 = entry;
    D_0040B830.count = 1;
    njCurrentTextureNum = 0;
    njCurrentTexList = &D_0040B830;
    return 1;
}
