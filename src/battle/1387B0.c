#include "common.h"

typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

extern void *func_0010F410(s32 size);
extern Unk1702E0 *D_00170310[];

void func_001387B0(s32 *index, void *data) {
    Unk1702E0 *p = D_00170310[*index];

    if (data != 0) {
        if (p == 0) {
            p = D_00170310[*index] = func_0010F410(sizeof(Unk1702E0));
        }
        p->data = data;
        p->timer = 0;
        p->state = 0;
    }
}
