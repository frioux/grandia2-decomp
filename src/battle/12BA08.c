#include "common.h"

typedef struct Node12BA08 Node12BA08;

struct Node12BA08 {
    u8 pad0[0x2C];
    Node12BA08 *child;
    Node12BA08 *sibling;
};

typedef struct {
    s32 flags;
    Node12BA08 *model;          /* +0x4 */
    Node12BA08 *root;           /* +0x8 */
    u8 motionA[8];              /* +0xC */
    u8 motionB[0xC];            /* +0x14 */
    void *data;                 /* +0x20 */
    s32 unk24;
    s32 indexA;                 /* +0x28 */
    s32 unk2C;
    s32 indexB;                 /* +0x30 */
} Stage12BA08;

extern Stage12BA08 D_0016D8E8;
extern u32 D_00108040;
extern s32 D_00165D48;
extern u8 D_0016548D;
extern char D_00167BF8[];
extern void func_001224C8(void);
extern void func_0012B4E8(Node12BA08 *, void *);
extern void func_0012B570(Node12BA08 *, s32);
extern void func_0012B768(Node12BA08 *, s32);
extern void func_00129240(void);
extern void DrawViewSet(s32);

/* Draws the battle's stage. */
void func_0012BA08(void) {
    Stage12BA08 *stage = &D_0016D8E8;

    if (stage->flags & 1) {
        (*(s32 (**)(void))0x10087C)();
        (*(void (**)(s32, f32, f32, f32))0x100A74)(0, 0.0f, -5.0f, 0.0f);
        func_001224C8();
        (*(s32 (**)(void *))0x100A14)(stage->motionA);
        func_0012B4E8(stage->model->child, stage->data);
        (*(s32 (**)(void *))0x100A14)(stage->motionB);
        if (stage->root->child->sibling->child != NULL) {
            func_0012B570(stage->root->child->sibling->child, stage->indexB);
        }
        if (stage->root->child->child != NULL) {
            func_0012B768(stage->root->child->child, stage->indexA);
        }
        (*(void (**)(void))0x10080C)();
        if (D_00108040 & 0x80000) {
            func_00129240();
        }
        DrawViewSet(0);
        if (D_00165D48 > 0 && (D_0016548D & 0x40)) {
            (*(s32 (**)(s32, const char *, ...))0x100810)(0x1E0007, D_00167BF8, D_00165D48);
        }
    }
}
