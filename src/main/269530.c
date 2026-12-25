#include "common.h"

void func_00269530(s32 *self) {
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
}

typedef struct {
    void *data;
    u32 size;
    s32 kind;
    s32 next;
} Node;

extern Node D_00B322A8[0x578];
extern s32 D_00B37A28;
extern char D_00855800[];
extern char D_00B37A80[];
extern char *D_00B72400;

void func_00269548(void) {
    s32 i;
    Node *node;

    node = D_00B322A8;
    for (i = 0; i < 0x578; i++) {
        func_00269530((s32 *)node);
        node++;
    }
    node = D_00B322A8;
    D_00B37A28 = 0;
    D_00B322A8[0].data = D_00855800;
    node->kind = 2;
    node->size = 0x2DCAA8;
    node->next = 0;
    D_00B72400 = D_00B37A80;
}
