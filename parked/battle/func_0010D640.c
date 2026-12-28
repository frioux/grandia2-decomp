/* Parked: score 852. */
#include "common.h"
#include "battle.h"

typedef struct Node0010D640 Node0010D640;

struct Node0010D640 {
    u8 pad0[8];
    Vec3f position;                 /* +0x8 */
    s32 angle[3];                   /* +0x14 */
    u8 pad20[0xC];
    Node0010D640 *child;            /* +0x2C */
    Node0010D640 *sibling;          /* +0x30 */
};

typedef struct {
    Node0010D640 **held;
    s32 index;
    s32 target;
} Walk0010D640;

/* Exchanges what two nodes show: the held one and the one at `target`,
 * counted depth first. */
void func_0010D640(Walk0010D640 *walk, Node0010D640 **slot) {
    if (walk->index == walk->target) {
        Node0010D640 *old = *slot;
        Node0010D640 *node;
        Node0010D640 *next;
        Vec3f position;
        s32 angle[3];

        *slot = *walk->held;
        *walk->held = old;
        node = *slot;
        position.x = node->position.x;
        angle[0] = node->angle[0];
        position.y = node->position.y;
        angle[1] = node->angle[1];
        position.z = node->position.z;
        angle[2] = node->angle[2];
        node->position.x = old->position.x;
        node->angle[0] = old->angle[0];
        node->position.y = old->position.y;
        node->angle[1] = old->angle[1];
        node->position.z = old->position.z;
        node->angle[2] = old->angle[2];
        old->position.x = position.x;
        old->position.y = position.y;
        old->position.z = position.z;
        next = node->sibling;
        node->sibling = old->sibling;
        old->angle[0] = angle[0];
        old->sibling = next;
        old->angle[1] = angle[1];
        old->angle[2] = angle[2];
    }
    if (++walk->index <= walk->target) {
        if ((*slot)->child != NULL) {
            func_0010D640(walk, &(*slot)->child);
        }
        if (walk->index <= walk->target && (*slot)->sibling != NULL) {
            func_0010D640(walk, &(*slot)->sibling);
        }
    }
}
