#include "fs.h"

/* One ISO 9660 directory record into an entry of the tree. */
void fsParseRecord(u8 *record, FsEntry *entry);

void fsParseRecord(u8 *record, FsEntry *entry) {
    s32 i;
    char *p;
    for (i = 13, p = &entry->name[13]; i >= 0; i--, p--) {
        *p = 0;
    }
    for (i = 0; i < (s8) record[0x20]; i++) {
        entry->name[i] = *(i + (s8 *) &record[0x21]);
        if (entry->name[i] == 0) {
            break;
        }
        if (entry->name[i] == ';') {
            entry->name[i] = 0;
            break;
        }
    }
    i = (s8) record[6] << 24;
    i += record[7] << 16;
    i += record[8] << 8;
    i += record[9];
    entry->lba = i;
    i = (s8) record[0xE] << 24;
    i += record[0xF] << 16;
    i += record[0x10] << 8;
    i += record[0x11];
    entry->size = i;
    entry->type = (s8) record[0x19];
    entry->children = 0;
    entry->unk1C = 0;
}
