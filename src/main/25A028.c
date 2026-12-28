#include "common.h"

typedef struct {
    u8 *unk0;
    u32 count;
} List;
extern s32 njTexMemList;
extern void thTex_Load_TEXNAME(void *);

s32 njLoadTexture(List *list) {
    u8 *p = list->unk0;
    u32 i;

    if (njTexMemList == 0) {
        return -1;
    }
    for (i = 0; i < list->count; i++) {
        thTex_Load_TEXNAME(p);
        p += 0xC;
    }
    return 1;
}
