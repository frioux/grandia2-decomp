/* near: the index is copied to a1 on the disc (an inline accessor?). */
#include "common.h"

typedef struct  {
    u8 data[0x1C];
} Entry;
typedef struct  {
    s32 count;
    Entry entries[1];
} EntryList;
extern EntryList *D_002471A8;

//{
Entry *func_001F3BD0(s16 index) {
    s32 i = index;
    EntryList *list;
//|
Entry *func_001F3BD0(s32 index) {
    s32 i = (s16) index;
    EntryList *list;
//|
Entry *func_001F3BD0(s16 index) {
    s16 i = index;
    EntryList *list;
//}

//{
    if (i < 0 || i >= (list = D_002471A8)->count) {
        return NULL;
    }
    return &list->entries[i];
//|
    if (i >= 0) {
        list = D_002471A8;
        if (i < list->count) {
            return &list->entries[i];
        }
    }
    return NULL;
//|
    if (i < 0) {
        return NULL;
    }
    list = D_002471A8;
    return i < list->count ? &list->entries[i] : NULL;
//}
}
