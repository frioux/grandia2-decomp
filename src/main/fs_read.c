/* The disc file system: parsing directory records and fetching sectors. */
/* G: 8 */
#include "fs.h"
#include "common.h"

extern FsHandle sndStrmSlots[];
extern s32 iopCommand(s32 command, s32 a, s32 b, s32 c);
/* a copy is in flight */
extern void iopUpdate(void);
extern void iopDelay(void);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);
extern u8 sndIopRecvData[0x20];
/* the client used to copy from the IOP */
extern s8 sndIopRecvBusy;
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);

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

s32 fsReadSectors(void *destination, s32 lba, s32 sectors) {
    u8 *out = destination;
    s32 done;
    s32 count;

    sndStrmSlots[0].busy = 1;
    do {
    loop:
        if (iopCommand(0x101, 0, lba, sectors) == 0) {
            iopUpdate();
            iopDelay();
            goto loop;
        }
        done = 0;
    } while (0); /* the block has to be a loop's body to be laid out this way */
    while (done < sectors) {
        iopUpdate();
        iopDelay();
        count = fsAvailable(0, 0);
        if (count > 0) {
            if (fsTransfer(0, out, count) < 0) {
                fsClose(0);
                return done;
            }
            out += count << 11;
            done += count;
        }
    }
    fsClose(0);
    iopUpdate();
    iopDelay();
    return done;
}

s32 fsTransferDone(void) {
    if (sndIopRecvBusy != 0 && sceSifCheckStatRpc(sndIopRecvData) != 0) {
        return 0;
    }
    return 1;
}

s32 fsFetch(u8 *source, u8 *destination, s32 size) {
    s32 result;

    if (size <= 0) {
        return -0xD;
    }
    result = sceSifGetOtherData(sndIopRecvData, source, destination, size, 1);
    if (result == 0) {
        sndIopRecvBusy = 1;
    } else {
        sndIopRecvBusy = 0;
    }
    return result;
}

u32 gsFloatToFixed4(f32 v) {
    s32 whole;
    u16 low;
    s32 hi;

    whole = (low = v);
    v -= low;
    v *= 15.0f;
    hi = (whole = (u16)((u16)whole << 4));
    if (v >= 0.0f) {
        return hi | (u16)(s32)(v + 0.5f);
    }
    return (u16)(hi | (s32)(v - 0.5f));
}
