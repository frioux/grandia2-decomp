#include "common.h"

extern char D_003FD170[];
extern void scePrintf(char *);
extern char D_003FD188[];

void njTwiddledTexture(void) {
    scePrintf(D_003FD170);
}

void njUnitLightMatrix(void) {
    scePrintf(D_003FD188);
}

#pragma oldas

typedef struct {
    s64 m[8];
} __attribute__((packed)) M;
extern M njIdentityMatrix;
extern M *njCurrentMatrix;

void njUnitMatrix(M *m) {
    if (m == 0) {
        m = njCurrentMatrix;
    }
    *m = njIdentityMatrix;
}
