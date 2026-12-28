/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern volatile s32 D_003F9F5C;
void _sceCdSemaInit(void);
s32 CreateSema(SemaParam *);

void _sceCdSemaInit(void) {
    SemaParam a;

    if (D_003F9F50 == -1 || D_003F9F54 == -1) {
        a.option = 0;
        a.initCount = 1;
        a.maxCount = 1;
        D_003F9F50 = CreateSema(&a);
        D_003F9F54 = CreateSema(&a);
        a.initCount = 0;
        D_003F9F58 = CreateSema(&a);
        D_003F9F5C = 0;
    }
}
