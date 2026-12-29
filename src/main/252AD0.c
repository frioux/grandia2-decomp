#include "common.h"

void func_00252AD0(void) {
}

typedef struct  {
    s32 type;
    s32 free;
    s32 format;
} CardState;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    CardState state;
    s32 last;
    s32 unk1C;
} Card;
typedef struct  {
    u8 unk0;
    u8 pad1[0x1F];
    u16 total;
    u16 max;
    u16 space;
    u16 maxSpace;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
} Info;
extern Card mcPortStatus[];
extern s32 mcGetDiskInfoBusy;
extern s32 sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);
extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 mcPortOfDrive(s32);
extern void mcSyncWait(void);
extern void mcNotifyComplete();
extern void *memset(void *, s32, u32);

inline static void Fill(Info *info, s32 free) {
    info->unk0 = 0;
    info->total = 0x3E7C;
    if (free >= 3) {
        info->space = (free - 2) * 2;
    } else {
        info->space = 0;
    }
    info->max = info->total;
    info->maxSpace = info->space;
    info->unk28 = 0;
    info->unk2A = 0;
    info->unk2C = 0x200;
    info->unk2E = 0;
    info->unk30 = 0x7D1;
    info->unk32 = 1;
    info->unk33 = 1;
    info->unk34 = 0;
    info->unk35 = 0;
    info->unk36 = 0;
    info->unk37 = 0;
}

s32 mcGetDiskInfo(s32 slot, Info *info) {
    s32 type, free, format, cmd, result;
    Card *card;
    s32 port;
    s32 changed;
    s32 r;
    s32 ret;
    s32 space;
    if (mcGetDiskInfoBusy == 0) {
        mcGetDiskInfoBusy = 1;
        port = mcPortOfDrive(slot);
        changed = 0;
        memset(info, 0, 0x38);
        cmd = 1;
        type = mcPortStatus[port].state.type;
        free = mcPortStatus[port].state.free;
        format = mcPortStatus[port].state.format;
        if ((type != 2) || (mcPortStatus[port].unk8 != 0)) {
            mcPortStatus[port].unk8 = 0;
            mcSyncWait();
            while (1) {
                r = sceMcGetInfo(port, 0, &type, &free, &format);
                if (r == (-1)) {
                    mcGetDiskInfoBusy = 0;
                    return -0xFF;
                }
                if (r == 0) {
                    break;
                }
                if (r > 0) {
                    mcGetDiskInfoBusy = 0;
                    return -1;
                }
            }
            if (sceMcSync(0, &cmd, &result) == 1) {
                switch (result) {
                    case -2:
                    case -1:
                        changed = 1;
                    case 0:
                        if (mcPortStatus[port].state.type == 0) {
                            if (type == 2) {
                                changed = 1;
                            }
                        }
                        break;
                    default:
                        if (mcPortStatus[port].last == 2) {
                            if (type == 0) {
                                mcNotifyComplete(slot, 2, 0, 0);
                            }
                        }
                        break;
                }
                mcPortStatus[port].last = type;
                mcPortStatus[port].state.type = type;
                mcPortStatus[port].state.free = free;
                mcPortStatus[port].state.format = format;
                if (type == 2) {
                    mcNotifyComplete(slot, 0x12, 0x41, 0);
                }
                if (changed) {
                    if (format != 0) {
                        mcNotifyComplete(slot, 0x12, 0x41, 0);
                        mcNotifyComplete(slot, 1, 0, 0);
                    } else {
                        mcNotifyComplete(slot, 0x12, 0x41, 0);
                        mcNotifyComplete(slot, 1, -0xFD, 0);
                    }
                }
            }
        }
        if (cmd == 1) {
            if (type == 2) {
                info->unk0 = 0;
                info->total = 0x3E7C;
                space = (free >= 3) ? (free - 2) * 2 : 0;
                info->space = space;
                info->max = info->total;
                info->maxSpace = space;
                info->unk28 = 0;
                info->unk2A = 0;
                info->unk2C = 0x200;
                info->unk2E = 0;
                info->unk30 = 0x7D1;
                info->unk32 = 1;
                info->unk33 = 1;
                info->unk34 = 0;
                info->unk35 = 0;
                info->unk36 = 0;
                info->unk37 = 0;
                if (type == 2) {
                    ret = (format != 0) ? 0 : -0xFD;
                } else {
                    ret = -0xFF;
                }
            } else {
                ret = -0xFF;
            }
        } else {
            ret = -0xFF;
        }
        mcGetDiskInfoBusy = 0;
        return ret;
    }
    {
        s32 type;
        s32 free;
        s32 format;
        s32 port = mcPortOfDrive(slot);
        memset(info, 0, 0x38);
        type = mcPortStatus[port].state.type;
        free = mcPortStatus[port].state.free;
        format = mcPortStatus[port].state.format;
        if (type == 2) {
            Fill(info, free);
            return (format != 0) ? (0) : (-0xFD);
        }
    }
    return -0xFF;
}
