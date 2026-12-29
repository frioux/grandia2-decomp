/* The second list of occasions (Occs): update, waking, conditions and the event flags by type. */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"
#include "field_evtarea.h"
#include "field_occs.h"
#include "field_party.h"
#include "field_heap.h"

/* A condition of op 1 is its first term alone, 2 both, 3 either, 4 one of
 * the two; 5 and up compare the time of day; 0 always holds. */
typedef struct {
    u16 before;     /* the op, or the end of the term before */
    s16 group;      /* OccCondTerm.type */
    s16 number;     /* OccCondTerm.id */
    u16 expected;   /* OccCondTerm.value */
} FlagAt;
extern s32 gOccsBufferBase;
extern s32 gOccsBufferTop;
extern s32 gOccsBufferEnd;
s32 OccIsActive(s32);
f32 FldCalcYaw(f32 *, f32 *);
void NoteLogAdd(s32, s32);
s32 EvtAreaGetResult(s16);
extern u8 *gSaveTimeOfDayPtr;
extern u8 *gScriptVars;

s32 EvtFlagGetByType(s16 type, s16 index);

s32 OccsTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirOccs(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirOccs(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirOccs(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirOccs(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecAddPointOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSubPointOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

/* 1 / sqrt */
void VecSwapXWOccs(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleOccs(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecMidOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

/* 1 / sqrt */
void VecAddOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

/* 1 / sqrt */
void VecSubOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

/* 1 / sqrt */
void VecMulOccs(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Occs(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

/* 1 / sqrt */
void VecCopyOccs(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterOccs(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeOccs(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* 1 / sqrt */
void VecCrossOccs(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotOccs(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisOccs(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

/* Moves the area there and keeps the step it took. */
void EvtAreaSetPosOccs(EvtArea *area, f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];

    f32 dx = x - area->pos[0];
    f32 dy = y - area->pos[1];
    f32 dz = z - area->pos[2];

    area->pos[0] = x;
    area->pos[1] = y;
    area->pos[2] = z;
    area->move[0] = dx;
    area->move[1] = dy;
    area->move[2] = dz;
}

void EvtAreaGetPosOccs(EvtArea *area, f32 *pos) {
    pos[0] = area->pos[0];
    pos[1] = area->pos[1];
    pos[2] = area->pos[2];
}

void EvtAreaMoveOccs(EvtArea *area, f32 *move) {
    f32 x = move[0];
    f32 y = move[1];
    f32 z = move[2];

    area->move[0] = x;
    area->move[1] = y;
    area->pos[0] += x;
    area->pos[1] += y;
    area->move[2] = z;
    area->pos[2] += z;
}

void EvtAreaClearMoveOccs(EvtArea *area) {
    area->move[0] = 0.0f;
    area->move[1] = 0.0f;
    area->move[2] = 0.0f;
}

s32 OccsInit(s32 arg0) {
    gOccsBufferBase = arg0;
    occsTable = arg0;
    gOccsBufferTop = arg0;
    gOccsBufferEnd = arg0 + 0x9800;
    return arg0 + 0x9800;
}

void OccsAlloc(s32 count) {
    occsTable->count = count;
    if (count != 0) {
        OccsEntry *items = FldMemAlloc(count * sizeof(OccsEntry));

        if (items != NULL) {
            occsTable->items = items;
            return;
        }
        occsTable->count = 0;
        occsTable->items = NULL;
    }
}

/* the entry at an index, and the one with an id */
OccsEntry *OccsGet(s32 index) {
    return &occsTable->items[index];
}

OccsEntry *OccsFindById(s32 id) {
    s32 i;

    for (i = 0; i < occsTable->count; i++) {
        if (occsTable->items[i].id == id) {
            return &occsTable->items[i];
        }
    }
    return NULL;
}

void OccsSetCount(s32 count) {
    occsTable->count = count;
}

s32 OccsGetCount(void) {
    return occsTable->count;
}

/* runs the woken objects' commands until one has to wait, and wakes those whose condition or area says so */
void OccsUpdate(void) {
    s32 i;
    s32 j;
    s32 idx;
    s32 a;
    s32 found;
    OccsEntry *it;
    FieldActor *e;
    EvtArea *o;

    for (i = 0; i < occsTable->count; i++) {
        it = &occsTable->items[i];
        if (it->flags & OCC_FLAG_RUNNING) {
            switch (it->state) {
            case OCCS_STATE_ASLEEP:
                break;
            case OCCS_STATE_WOKEN:
                if (OccCondCheck(&it->cond) == 0) {
                    it->state = OCCS_STATE_ASLEEP;
                    it->flags &= ~OCC_FLAG_RUNNING;
                    break;
                }
                it->state = OCCS_STATE_RUNNING;
                it->flags &= ~OCC_FLAG_STOPPING;
            case OCCS_STATE_RUNNING:
                for (idx = it->idx; idx < 32;) {
                    if (it->cmds[idx].op == OCCS_CMD_WAIT) {
                        if (it->cmds[idx].arg < (s16)++it->timer) {
                            idx++;
                            it->timer = 0;
                        }
                        break;
                    } else if (it->cmds[idx].op == OCCS_CMD_WAIT_OCC) {
                        if (OccIsActive(it->cmds[idx].arg) != 0) {
                            break;
                        }
                        idx++;
                    } else if (it->cmds[idx].op == OCCS_CMD_WAIT_WOKEN) {
                        a = it->cmds[idx].arg;
                        if (it->cmds[a].op != OCCS_CMD_WAKE_OCC) {
                            idx++;
                        } else {
                            if (OccIsActive(it->cmds[a].arg) != 0) {
                                break;
                            }
                            idx++;
                        }
                    } else if (it->cmds[idx].op == OCCS_CMD_FACE_AREA) {
                        e = PartyMemberGet(0);
                        o = EvtAreaGet(it->areaId);
                        if (e != 0 && o != 0) {
                            e->direction = (double)FldCalcYaw(o->pos, e->model->pos) * 65536.0 / 360.0;
                            e->vector[0] = 0;
                            e->vector[1] = 0;
                            e->vector[2] = 0;
                        }
                        idx++;
                    } else if (it->cmds[idx].op == OCCS_CMD_WAKE_OCC) {
                        OccWake(it->cmds[idx++].arg);
                    } else if (it->cmds[idx].op == OCCS_CMD_WAKE_OCCS) {
                        OccsWake(it->cmds[idx++].arg);
                    } else if (it->cmds[idx].op == OCCS_CMD_NONE) {
                        idx++;
                    } else {
                        idx++;
                        NoteLogAdd(0x50001, 0);
                    }
                }
                if (idx >= 32) {
                    if ((it->flags & OCC_FLAG_LOOPS) && !(it->flags & OCC_FLAG_STOPPING)) {
                        it->idx = 0;
                        it->timer = 0;
                    } else {
                        it->timer = 0;
                        it->state = OCCS_STATE_ASLEEP;
                        it->idx = 0;
                        it->flags &= ~OCC_FLAG_RUNNING;
                    }
                } else {
                    it->idx = idx;
                }
                break;
            default:
                NoteLogAdd(0x50000, 0);
                break;
            }
        } else {
            if ((it->flags & (OCC_FLAG_CONDITION | OCC_FLAG_SEEN)) == OCC_FLAG_CONDITION && OccCondCheck(&it->cond) == 1) {
                it->flags |= OCC_FLAG_SEEN;
                OccsWake(i);
            }
            a = EvtAreaGetResult(it->areaId);
            found = 0;
            if (a & 1) {
                if (it->flags & OCCS_FLAG_EXCLUSIVE) {
                    for (j = 0; j < occsTable->count; j++) {
                        OccsEntry *p = &occsTable->items[j];
                        if ((p->flags & (OCC_FLAG_RUNNING | OCCS_FLAG_EXCLUSIVE)) == (OCC_FLAG_RUNNING | OCCS_FLAG_EXCLUSIVE) && i != j) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (!found) {
                    OccsWake(i);
                } else {
                    EvtAreaGet(it->areaId)->result &= ~1;
                }
            }
        }
    }
}

/* starts an object's commands, unless it is already under way */
void OccsWake(s16 index) {
    if (index < occsTable->count) {
        if (occsTable->items[index].state == OCCS_STATE_ASLEEP) {
            occsTable->items[index].flags |= OCC_FLAG_RUNNING;
            occsTable->items[index].state = OCCS_STATE_WOKEN;
            occsTable->items[index].timer = 0;
            occsTable->items[index].idx = 0;
        }
    }
}

/* lets a looping object finish this run */
void OccsStopLoop(s16 index) {
    if (index >= 0 && index < occsTable->count) {
        if (occsTable->items[index].flags & OCC_FLAG_RUNNING) {
            occsTable->items[index].flags |= OCC_FLAG_STOPPING;
        }
    }
}

/* stops a running object */
void OccsSleep(s16 index) {
    if (index >= 0 && index < occsTable->count) {
        if (occsTable->items[index].flags & OCC_FLAG_RUNNING) {
            occsTable->items[index].flags &= ~OCC_FLAG_RUNNING;
            occsTable->items[index].state = OCCS_STATE_ASLEEP;
        }
    }
}

void OccsWakeById(s16 id) {
    s32 i;

    for (i = 0; i < occsTable->count; i++) {
        if (occsTable->items[i].id == id) {
            OccsWake(i);
            break;
        }
    }
}

/* whether a condition holds: event flags, combined as its op says, or the time of day */
s32 OccCondCheck(OccCond *condition) {
    s32 results[4];

    if (condition->op == OCCS_CMD_NONE) {
        return 1;
    }
    if (condition->op < 5) {
        s32 i;

        for (i = 0; i < 2; i++) {
            /* matching quirk: indexing condition->terms[i] walks a pointer two
               bytes further on than the game's, and no spelling tried avoids
               that; so a term is read through a pointer two bytes short of it.
               The increment and decrement emit nothing and give the two
               walking pointers the game's registers. */
            FlagAt *test = (FlagAt *)((u8 *)condition + i * sizeof(OccCondTerm));
            u16 expected = test->expected;
            s32 value = EvtFlagGetByType(test->group, test->number);

            if (expected != 0) {
                if (value != 0) {
                    results[i] = 1;
                } else {
                    results[i] = 0;
                }
            } else {
                if (!(value != 0)) {
                    test->expected++;
                    test->expected--;
                    results[i] = 1;
                } else {
                    results[i] = 0;
                }
            }
        }
        switch (condition->op) {
        case 1:
            return results[0];
        case 2:
            return results[0] & results[1];
        case 3:
            return results[0] | results[1];
        case 4:
            return results[0] ^ results[1];
        }
        return 0;
    }
    return *gSaveTimeOfDayPtr == (u8) (*(u8 *) &condition->op - 5);
}

/* an event flag from one of the arrays of script variables */
s32 EvtFlagGetByType(s16 type, s16 index) {
    u8 *flags;
    s32 byte;
    s32 bit;

    byte = index >> 3;
    bit = index & 7;
    switch (type) {
    case 0:
        flags = gScriptVars + (byte + 0x80);
        break;
    case 1:
        flags = gScriptVars + (byte + 0x100);
        break;
    case 2:
        flags = gScriptVars + (byte + 0x140);
        break;
    case 3:
        flags = gScriptVars + (byte + 0x150);
        break;
    case 4:
        flags = gScriptVars + (byte + 0x1F0);
        break;
    case 5:
        flags = gScriptVars + (byte + 0x210);
        break;
    case 6:
        flags = gScriptVars + (byte + 0x218);
        break;
    default:
        return 0;
    }
    switch (bit) {
    case 0:
        bit = 7;
        break;
    case 1:
        bit = 6;
        break;
    case 2:
        bit = 5;
        break;
    case 3:
        bit = 4;
        break;
    case 4:
        bit = 3;
        break;
    case 5:
        bit = 2;
        break;
    case 6:
        bit = 1;
        break;
    case 7:
        bit = 0;
        break;
    }
    return (*flags >> bit) & 1;
}

/* sets or clears one */
s32 EvtFlagSetByType(s16 type, s16 id, s32 on) {
    s32 idx = id >> 3;
    s32 bit = (u16)id & 7;
    u8 *p;
    u8 m;

    switch (type) {
    case 0:
        p = &gScriptVars[idx + 0x80];
        break;
    case 1:
        p = &gScriptVars[idx + 0x100];
        break;
    case 2:
        p = &gScriptVars[idx + 0x140];
        break;
    case 3:
        p = &gScriptVars[idx + 0x150];
        break;
    case 4:
        p = &gScriptVars[idx + 0x1F0];
        break;
    case 5:
        p = &gScriptVars[idx + 0x210];
        break;
    case 6:
        p = &gScriptVars[idx + 0x218];
        break;
    default:
        return 0;
    }
    switch (bit) {
    case 0:
        bit = 7;
        break;
    case 1:
        bit = 6;
        break;
    case 2:
        bit = 5;
        break;
    case 3:
        bit = 4;
        break;
    case 4:
        bit = 3;
        break;
    case 5:
        bit = 2;
        break;
    case 6:
        bit = 1;
        break;
    case 7:
        bit = 0;
        break;
    }
    m = 1 << bit;
    if (on == 0) {
        *p &= ~m;
    } else {
        *p |= m;
    }
    return 1;
}
