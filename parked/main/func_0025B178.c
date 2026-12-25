/* permuter best, score 10 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    s64 m[8];
} __attribute__((packed)) M;
extern M *D_002E6BA0;
extern s32 D_002E6CCC;
extern s32 D_002E6CD0;
extern char D_003FCB98[];
extern void func_002A6A80(char *);

s32 func_0025B178(M *m) {
    M *src;
    if (D_002E6CD0 >= D_002E6CCC) {
        func_002A6A80(D_003FCB98);
        return 0;
    }
    src = m;
    if (src == 0) {
        if (D_002E6CCC || D_002E6CD0) {
            src = D_002E6BA0;
        } else {
            src = D_002E6BA0;
        }
    }
    D_002E6BA0++;
    *D_002E6BA0 = *src;
    D_002E6CD0++;
    return 1;
}
