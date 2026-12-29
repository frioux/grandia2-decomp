#include "common.h"

extern s32 thTransEntryCount;
extern u8 thTransEntries[];
extern void thTransEntriesQuickSort(u8 *, s32, s32);

void thTransEntriesSort(void) {
    s32 n = thTransEntryCount;

    if (n >= 2) {
        thTransEntriesQuickSort(thTransEntries, 0, n - 1);
    }
}
