/* levers best, score 225. */
#include "common.h"

typedef struct  {
    u8 pad[0x60];
    f32 z;
} E;

void thTransEntriesQuickSort(E **a, s32 low, s32 high) {
    s32 i;
    do {
        f32 pivot = a[(low + high) >> 1]->z;
        s32 j = high;
        i = low;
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
        do {
            low = i;
        }
        while (0);
    }
    while (i < high);
}
