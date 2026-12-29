#include "common.h"

typedef struct {
    s32 id;
    s32 unk4[16];
} E;
extern E *njTexMemList;
extern u32 njTexMemCount;

E *thTexMemListFind(s32 id) {
    u32 i;

    if (njTexMemList == 0) {
        return 0;
    }
    for (i = 0; i < njTexMemCount; i++) {
        if (njTexMemList[i].id == id) {
            return &njTexMemList[i];
        }
    }
    return 0;
}
