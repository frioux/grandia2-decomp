#include "common.h"

typedef struct {
    s64 m[8];
} __attribute__((packed)) M;
extern M D_002E6CD8;
extern M *D_002E6BA0;

void func_0025D860(M *m) {
    if (m == 0) {
        m = D_002E6BA0;
    }
    *m = D_002E6CD8;
}
