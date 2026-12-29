#include "common.h"

typedef struct {
    s32 character;
    u8 unk4[0x34];
    void *unk38;
    void *unk3C[14];
    void *unk74[13];
} Party;

extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern s32 *btlWorkBuffer;

s32 BtlChrMotionsLoadAsync(Party *member) {
    u8 *stream;
    s32 i;

    if (ArchiveReadAsync(4, (member->character - 1) * 16 | 1, btlWorkBuffer) != 0) {
        for (i = 1; i < 14; i++) {
            stream = PackEntry(btlWorkBuffer, i);
            if (stream != (u8 *)btlWorkBuffer) {
                member->unk3C[i - 1] = BtlChunkUnpackAlloc(&stream);
            } else if (i != 9) {
                member->unk3C[i - 1] = member->unk38;
            }
        }
        for (i = 15; i < 28; i++) {
            if (i != 23) {
                member->unk74[i - 15] = PackEntryCopy(btlWorkBuffer, i);
            }
        }
        return 1;
    }
    return 0;
}
