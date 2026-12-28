#include "common.h"

typedef struct {
    u8 id[0x15];
} Table;

extern Table D_002400C0; /* which file each value of `which` loads */
extern u8 *D_00236E48;
extern u8 D_0023729C;
extern s8 D_002372BC;
extern s32 D_0023A354;
extern u8 *D_0023A358;
extern void *D_0023A398;
extern s32 D_00246840;

void FieldHeapFree(void *p);
void *FieldHeapAlloc(s32 size);
void *FieldReadData(s32 read);
s32 FieldReadFree(s32 read);
s32 FieldReadSectors(s32 read);
s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
s32 FieldReadState(s32 read);
void func_001A1E50(s32);
void func_001A2980(s32);

/* Loads and builds the menu's resources for `which` over several frames,
 * returning 1 when there is nothing left to do. */
s32 MenuLoadResources(u8 which) {
    u8 unused[0x570];
    Table table = D_002400C0;
    s32 i;
    s32 read;

    switch (D_002372BC) {
    case 0:
        (*(s32 (**)(s32))0x1003A4)(D_0023A354);
        if (D_0023729C == 0) {
            D_0023729C = 1;
            *D_00236E48 = 1;
            which = 1;
        } else if ((D_0023A358[0x53E] & 0xF) == 2) {
            D_0023729C = which;
        } else if (D_0023729C != which) {
            D_0023729C = which;
        } else {
            return 1;
        }
        func_001A1E50(4);
        i = 0;
        while (which != table.id[i]) {
            i++;
        }
        D_00246840 = FieldReadStart(0xA2, i, FieldHeapAlloc);
        D_002372BC++;
        break;
    case 1:
        read = D_00246840;
        if (FieldReadState(read) == 2) {
            s32 sectors = FieldReadSectors(read);
            void *data = FieldReadData(read);

            (*(void (**)(void *, void *, s32))0x1007B4)(D_0023A398, data, (sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(read);
            D_002372BC++;
        }
        break;
    case 2:
        if (which != 0x63) {
            func_001A2980(0);
        } else {
            func_001A2980(2);
        }
        D_002372BC++;
        break;
    }
    if (D_002372BC == 3) {
        D_002372BC = 0;
        return 1;
    }
    return 0;
}
