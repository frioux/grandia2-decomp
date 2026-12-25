#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[0x12];
    s8 unk12;
    u8 pad13;
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s8 unk4C;
    s8 unk4D[6];
    s8 unk53[6];
    s8 unk59;
    s8 unk5A;
    s8 unk5B;
    s8 unk5C;
    s8 unk5D;
    u8 unk5E;
    s8 unk5F;
    s8 unk60;
    s8 unk61;
    s8 unk62;
    s8 unk63;
    s8 unk64;
    s8 unk65;
    s8 unk66;
    u8 unk67;
    s8 unk68;
    u8 pad69[3];
} Member;

extern s32 D_00246630; /* member shown */
extern Member *D_0023A360;

/* prints one party member's saved data */
void func_001884D0(void) {
    Member *member = D_0023A360;
    s32 line = 0x14;
    s32 i;

    member += D_00246630;

    DebugPrintf(0x30004, STR_0023E5D0, member->unk12);
    DebugPrintf(0x170004, STR_0023E5E0, member->unk68);
    DebugPrintf(0x30005, STR_0023E5F8, member->unk14);
    DebugPrintf(0x170005, STR_0023E608, member->unk18);
    DebugPrintf(0x30006, STR_0023E618);
    (*(void (**)(s32, u32, s32))0x100814)(0xF0006, member->unk67, 8);
    DebugPrintf(0x30007, STR_0023E628, member->unk1C);
    DebugPrintf(0x170007, STR_0023E638, member->unk1E);
    DebugPrintf(0x30008, STR_0023E648, member->unk20);
    DebugPrintf(0x170008, STR_0023E658, member->unk22);
    DebugPrintf(0x30009, STR_0023E668, member->unk24);
    DebugPrintf(0x170009, STR_0023E678, member->unk26);
    DebugColor(0xFFC0C000);
    DebugPrintf(0x3000A, STR_0023E688, member->unk28);
    DebugPrintf(0x3000B, STR_0023E698, member->unk2A);
    DebugPrintf(0x3000C, STR_0023E6A8, member->unk2C);
    DebugPrintf(0x3000D, STR_0023E6B8, member->unk2E);
    DebugPrintf(0x3000E, STR_0023E6C8, member->unk30);
    DebugPrintf(0x3000F, STR_0023E6D8, member->unk32);
    DebugPrintf(0x17000A, STR_0023E6E8, member->unk34);
    DebugPrintf(0x17000B, STR_0023E6F8, member->unk36);
    DebugPrintf(0x17000C, STR_0023E708, member->unk38);
    DebugPrintf(0x17000D, STR_0023E718, member->unk3A);
    DebugPrintf(0x17000E, STR_0023E728, member->unk3C);
    DebugPrintf(0x17000F, STR_0023E738, member->unk3E);
    DebugColor(0xFFC0C0C0);
    DebugPrintf(0x30010, STR_0023E748, member->unk40);
    DebugPrintf(0x30011, STR_0023E760, member->unk42);
    DebugPrintf(0x30012, STR_0023E778, member->unk44);
    DebugPrintf(0x170010, STR_0023E790, member->unk46);
    DebugPrintf(0x170011, STR_0023E7A8, member->unk48);
    DebugPrintf(0x170012, STR_0023E7C0, member->unk4A);
    DebugColor(0xFFC0C000);
    DebugPrintf(0x30013, STR_0023E7D8, member->unk4C);
    for (i = 0; i < 5; i++) {
        DebugPrintf(line | 0x30000, STR_0023E7F0, i, member->unk4D[i]);
        DebugPrintf(line++ | 0x170000, STR_0023E808, i, member->unk53[i]);
    }
    DebugColor(0xFFC0C0C0);
    DebugPrintf(line++ | 0x30000, STR_0023E820, member->unk59);
    DebugPrintf(line++ | 0x30000, STR_0023E838, member->unk5A);
    DebugPrintf(line++ | 0x30000, STR_0023E850, member->unk5B);
    DebugPrintf(line++ | 0x30000, STR_0023E868, member->unk5C);
    DebugPrintf(line++ | 0x30000, STR_0023E880, member->unk5D);
    DebugPrintf(line | 0x30000, STR_0023E898);
    (*(void (**)(s32, u32, s32))0x100814)(line++ | 0xF0000, member->unk5E, 8);
    line -= 6;
    DebugPrintf(line++ | 0x170000, STR_0023E8A8, member->unk5F);
    DebugPrintf(line++ | 0x170000, STR_0023E8C0, member->unk60);
    DebugPrintf(line++ | 0x170000, STR_0023E8D8, member->unk61);
    DebugPrintf(line++ | 0x170000, STR_0023E8F0, member->unk62);
    DebugPrintf(line++ | 0x170000, STR_0023E908, member->unk63);
    DebugPrintf(line++ | 0x170000, STR_0023E920, member->unk64);
    DebugPrintf(line++ | 0x170000, STR_0023E938, member->unk65);
    DebugPrintf(line++ | 0x170000, STR_0023E950, member->unk66);
    DebugColor(0xFFC0C000);
    DebugColor(0xFFC0C0C0);
}
