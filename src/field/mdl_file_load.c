/* Loading a map file's models into their tables; built without the scheduler. */
#pragma nosched
#include "common.h"
#include "field_mdlpool.h"
#include "field_party.h"

#define TAG(a, b, c, d) ((a) | (b) << 8 | (c) << 16 | (d) << 24)

typedef struct Chunk {
    s32 tag;
    s32 size;
    s32 id;
} Chunk;

PoolModel *MdlPoolGetModel(s32);

#define NEXT(c) ((Chunk *)((u8 *)(c) + (c)->size + 8))

/* Takes the motions of one map's chunks into the second motion lists of the
 * models they are for. */
void MdlFileLoadTables(s32 id, u8 *data, s32 size, s32 shared) {
    Chunk *c = (Chunk *)data;
    u8 *end = (u8 *)c + size;
    PoolModel *table;
    ChrMotionEntry *e;
    u8 *index;
    s32 n;

    while (c->tag != TAG('G', 'P', 'H', 'D') || c->id != id) {
        c = NEXT(c);
        if (!((u8 *)c < end)) {
            return;
        }
    }
    c = NEXT(c);
    if (!((u8 *)c < end)) {
        return;
    }
    while (c->tag != TAG('G', 'P', 'H', 'D')) {

        if (c->tag == TAG('M', 'I', 'X', 'L')) {
            s32 which = *(u8 *)&c->id;

            index = (u8 *)c + 0xA;
            n = 0;
            table = 0;
            if (shared && (which & 0x80)) {
                FieldActor *h = PartyGetMemberById(which & 0x7F);

                if (h != 0) {
                    table = h->model->source;
                }
            } else {
                table = MdlPoolGetModel(which);
            }
        } else {
            if (c->tag == TAG('N', 'M', 'D', 'M')) {
                e = 0;
                if (table != 0) {
                    u8 *entries = (u8 *)table->motions2;
                    s32 offset = n * sizeof(ChrMotionEntry);
                    u8 *from = index + n;
                    s32 which;

                    e = (ChrMotionEntry *)(entries + offset);
                    which = *from;
                    e->shape = 0;
                    n++;
                    e->number = which;
                    e->motion = (ChrMotion *)((u8 *)c + 8);
                }
                c = NEXT(c);
            }
            if (c->tag == TAG('P', 'O', 'F', '0')) {
                c = NEXT(c);
            }
            if (c->tag == TAG('N', 'S', 'S', 'M')) {
                if (e != 0) {
                    e->shape = (ChrMotion *)((u8 *)c + 8);
                }
                c = NEXT(c);
            }
            if (e != 0) {
                e[1].number = 0;
                e[1].motion = 0;
                e[1].shape = 0;
            }
            if (c->tag != TAG('P', 'O', 'F', '0') && c->tag != TAG('G', 'A', 'M', 'T')) {
                goto next; /* matching quirk: the step is the MIXL branch's */
            }
        }
        c = NEXT(c);
        next:
        if (!((u8 *)c < end)) {
            break;
        }
    }
}
