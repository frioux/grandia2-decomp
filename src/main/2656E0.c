#include "common.h"

extern void thEntryDraw(s32, s32);
extern s32 thModifierEntryCount;
extern s32 thModifierEntries;

void thModifierEntriesDraw(void) {
    s32 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    var_s1 = &thModifierEntries;
    var_s0 = 0;
    if (thModifierEntryCount > 0) {
        do {
            temp_a0 = *var_s1;
            var_s0 += 1;
            var_s1 += 1;
            thEntryDraw(temp_a0, 1);
        } while (var_s0 < thModifierEntryCount);
    }
}

typedef struct {
    u8 pad[0x60];
    f32 z;
} E;

void thTransEntriesQuickSort(E **a, s32 low, s32 high) {
    f32 pivot = a[(low + high) >> 1]->z;
    s32 i = low;
    s32 j = high;

    while (i <= j) {
        while (a[i]->z > pivot) {
            i++;
        }
        while (a[j]->z < pivot) {
            j--;
        }
        if (i <= j) {
            E *t = a[i];

            a[i] = a[j];
            a[j] = t;
            i++;
            j--;
        }
    }
    if (low < j) {
        thTransEntriesQuickSort(a, low, j);
    }
    if (i < high) {
        thTransEntriesQuickSort(a, i, high);
    }
}
