#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Angle3;
typedef struct Node0010D640 Node0010D640;
struct Node0010D640 {
    u8 pad0[8];
    Vec3f position;
    Angle3 angle;
    u8 pad20[0xC];
    Node0010D640 *child;
    Node0010D640 *sibling;
};
typedef struct  {
    Node0010D640 **held;
    s32 index;
    s32 target;
} Walk0010D640;

/* Walks a model tree counting nodes, and at the target one puts the held node in
 * its place, keeping the pose and siblings where they were. */
void func_0010D640(Walk0010D640 *walk, Node0010D640 **slot) {
    if (walk->index == walk->target) {
        Node0010D640 *old = *slot;
        Node0010D640 *node;
        Vec3f position;
        Angle3 angle;
        Node0010D640 *next;

        *slot = *walk->held;
        *walk->held = old;
        node = *slot;
        position.x = node->position.x;
        position.y = node->position.y;
        position.z = node->position.z;
        angle.x = node->angle.x;
        angle.y = node->angle.y;
        angle.z = node->angle.z;
        node->position.x = old->position.x;
        node->position.y = old->position.y;
        node->position.z = old->position.z;
        old->position.x = position.x;
        old->position.y = position.y;
        old->position.z = position.z;
        node->angle.x = old->angle.x;
        node->angle.y = old->angle.y;
        node->angle.z = old->angle.z;
        old->angle.x = angle.x;
        old->angle.y = angle.y;
        old->angle.z = angle.z;
        next = node->sibling;
        node->sibling = old->sibling;
        old->sibling = next;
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
