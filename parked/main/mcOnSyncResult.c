/* score 13245 */
#include "common.h"

s32 mcNotifyComplete();
s32 mcNotifyProgress(s32, s32, s32, s32);
s32 sceMcClose(s32, u32, s32);
s32 sceMcGetInfo(s32, s32, void *, s32 *);
extern s32 mcPollPort;
extern s32 D_002E652C;
extern s32 mcPortStatus;
extern s32 D_002E666C;
extern s32 mcFormatProgress;
extern s32 mcReadSize;
extern s32 mcReadFd;
extern s32 mcCurrentDrive;
extern s32 mcSaveProgress;

s32 mcOnSyncResult(s32 arg0, s32 *arg1, u32 arg2, s32 arg3) {
    s32 var_a1_2;
    s64 var_a2_2;
    u16 var_a2_3;
    s32 var_a2_4;
    s32 var_v1;
    s32 *temp_a3_2;
    s32 *var_a1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_a3_3;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_a0;
    s32 var_a2_5;
    s32 var_a2_6;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 var_a2;
    void *temp_t1;
    void *temp_v0;
    var_a1 = arg1;
    var_a2 = arg2;
    if (var_a1 == ((s32 *) (-1))) {
        var_v0_2 = (*((s32 *) (((s8 *) (&D_002E666C)) + 0))) - 1;
        if ((*((s32 *) (((s8 *) (&D_002E666C)) + 0))) <= 0) {
            temp_v0 = (mcPollPort << 5) + (&mcPortStatus);
            *((s32 *) (((s8 *) temp_v0) + 0x18)) = (s32) (*((s32 *) (((s8 *) temp_v0) + 0xC)));
            if (sceMcGetInfo(mcPollPort, 0, temp_v0 + 0xC, (void *) 0) == 0) {
                var_v0_2 = 8;
                goto block_4;
            }
        } else {
            block_4:
            *((s32 *) (((s8 *) (&D_002E666C)) + 0)) = var_v0_2;
        }
        mcFormatProgress = 0;
        goto block_112;
    }
    if (var_a1 == ((s32 *) 1)) {
        var_a2 -= 1;
        mcFormatProgress = 0;
        *((s32 *) (((s8 *) (&D_002E666C)) + 0)) = 8;
        switch (var_a2) {
            case 4:
                if (arg3 >= 0) {
                var_v0 = 0;
                if (arg3 == mcReadSize) {
                    goto block_79;
                }
                return var_v0;
            }
                switch (arg3) {
                case -2:
                    var_a2_2 = -0xFD;
                    break;
                case -3:
                    var_a2_2 = -0xBF;
                    break;
                case -4:
                    var_a2_2 = -0xF9;
                    break;
                default: {
                    f32 tmp_ = ((arg3 ^ (-5)) == 0) ? (-0xF5) : (-0xFF);
                    var_a2_2 = tmp_;
                }
                    break;
            }
                ;
                goto block_112;
            case 5:
                switch (arg3) {
                default:
                    temp_a3 = mcReadSize;
                    if (arg3 == temp_a3) {
                    sceMcClose(mcReadFd, var_a2, temp_a3);
                }
                    ;
                    goto block_25;
            }
                break;
            case 0:
                temp_t1 = (mcPollPort << 5) + (&mcPortStatus);
                if (arg3 >= (-2)) {
                if (arg3 >= 0)
                    if (arg3 == 0) {
                    if (D_002E652C >= 0) {
                        if ((*((s32 *) (((s8 *) temp_t1) + 0x14))) != 0) {
                            if ((*((s32 *) (((s8 *) temp_t1) + 0xC))) == 2) {
                                mcNotifyComplete(D_002E652C, 0x12, 0x41, 0);
                                mcNotifyComplete(D_002E652C, 1, 0, 0);
                            }
                        } else
                            if ((*((s32 *) (((s8 *) temp_t1) + 0xC))) == 2) {
                            mcNotifyComplete(D_002E652C, 0x12, 0x41, 0);
                            mcNotifyComplete(D_002E652C, 1, -0xFD, 0);
                        }
                        D_002E652C = -1;
                    } else {
                        if (((*((s32 *) (((s8 *) temp_t1) + 0x18))) == 0) && ((*((s32 *) (((s8 *) temp_t1) + 0xC))) == 2)) {
                            sceMcGetInfo(mcPollPort, 0, temp_t1 + 0xC, temp_t1 + 0x10);
                            D_002E652C = mcPollPort;
                            mcPollPort -= 1;
                        }
                    }
                } else {
                    goto block_51;
                } else {
                    if ((*((s32 *) (((s8 *) temp_t1) + 0xC))) == 2) {
                        sceMcGetInfo(mcPollPort, 0, temp_t1 + 0xC, temp_t1 + 0x10);
                        D_002E652C = mcPollPort;
                        mcPollPort -= 1;
                    }
                }
            } else {
                block_51:
                if (((*((s32 *) (((s8 *) temp_t1) + 0x18))) == 2) && ((*((s32 *) (((s8 *) temp_t1) + 0xC))) == 0)) {
                    *((s32 *) (((s8 *) temp_t1) + 0xC)) = 0;
                    *((s32 *) (((s8 *) temp_t1) + 0x10)) = 0;
                    *((s32 *) (((s8 *) temp_t1) + 0x14)) = 0;
                    mcNotifyComplete(mcPollPort, 2, 0, 0);
                }
            }
                temp_v0_2 = mcPollPort + 1;
                mcPollPort = temp_v0_2;
                if (temp_v0_2 >= 2) {
                mcPollPort = 0;
            }
                goto block_112;
            case 15:
                if (arg3 < 0) {
                mcNotifyComplete(mcCurrentDrive, 3, -0xFF, 0, var_a2_6);
            } else {
                temp_a1 = mcCurrentDrive;
                temp_v0_3 = temp_a1 << 5;
                *(temp_v0_3 + ((&mcPortStatus) + 0x14)) = 1;
                temp_a3_2 = temp_v0_3 + ((&mcPortStatus) + 0x10);
                *temp_a3_2 = 0x1F40;
                mcPollPort = temp_a1;
                if (sceMcGetInfo(temp_a1, 0, temp_v0_3 + ((&mcPortStatus) + 0xC), temp_a3_2) == 0) {
                    *((s32 *) (((s8 *) (&D_002E666C)) + 0x666C)) = 8;
                }
                mcNotifyProgress(mcPollPort, 3, 0x64, 0x64);
                mcNotifyComplete(mcPollPort, 3, 0, 0);
            }
                goto block_112;
            case 2:
                var_v0 = 0;
                if (arg3 < 0) {
                if (arg3 != (-2)) {
                    var_v0_3 = arg3 ^ (-4);
                    var_v1 = -0xF9;
                    var_a2_3 = (var_v0_3 == 0) ? (var_v1) : (-0xFF);
                } else {
                    goto block_97;
                }
                goto block_106;
            }
                return var_v0;
        }
    } else {
        var_v0 = 0;
        do {
            if (var_a1 == ((void *) 0)) {
                var_a1 = &mcFormatProgress;
                temp_a0 = mcFormatProgress + 1;
                mcFormatProgress = temp_a0;
                if (var_a2 != 5) {
                    if (((s32) var_a2) < 6) {
                        if (var_a2 != 3) {
                            return 0;
                        }
                        var_v0 = -1;
                        if (arg3 < 0) {
                            if (arg3 == (-2)) {
                                var_a2_4 = -0xFD;
                            } else {
                                var_a2_4 = ((arg3 ^ (-4)) == 0) ? (-0xF9) : (-0xFF);
                            }
                            ;
                            return -1;
                        }
                        return var_v0;
                    }
                    if (var_a2 != 6) {
                        var_v0 = 0;
                        if (var_a2 == 0x10) {
                            if (temp_a0 >= 0x186) {
                                mcFormatProgress = 0x186;
                            }
                            var_a2_5 = mcFormatProgress;
                            var_a0 = mcCurrentDrive;
                            var_a1_2 = 3;
                            var_a3 = 0x186;
                            goto block_93;
                        }
                        return var_v0;
                    }
                    switch (arg3) {
                        default:
                            temp_a3_3 = mcReadSize;
                            if (arg3 != temp_a3_3) {
                            mcSaveProgress = temp_v0_4;
                            mcNotifyProgress(mcCurrentDrive, 0xC, mcSaveProgress, temp_a3_3);
                            temp_a1_2 = mcReadSize;
                            {
                                s32 tmp_ = mcSaveProgress + (temp_a1_2 / 14);
                                temp_v0_4 = tmp_;
                            }
                            if (temp_a1_2 < temp_v0_4) {
                                mcSaveProgress = temp_a1_2;
                            }
                            block_25:
                            return -1;
                        }
                            sceMcClose(mcReadFd, (u32) (&mcFormatProgress), temp_a3_3);
                            var_a3 = mcReadSize;
                            var_a0 = mcCurrentDrive;
                            var_a2_5 = arg3;
                            var_a1_2 = 0xC;
                            block_93:
                        mcNotifyProgress(var_a0, var_a1_2, var_a2_5, var_a3);
                            return -1;
                        case -2:
                            return 0;
                            block_97:
                        var_a2_3 = -0xFD;
                            block_106:
                        ;
                            ;
                            ;
                            ;
                            ;
                            ;
                            ;
                            goto block_112;
                            return 0;
                            return 0;
                            var_a2_3 = -0xFC;
                            goto block_106;
                        case -4:
                            return 0;
                            var_a2_3 = -0xF9;
                            goto block_106;
                            return 0;
                            return 0;
                            var_a2_3 = -0xF5;
                            goto block_106;
                    }
                } else {
                    if (arg3 >= 0) {
                        var_v0 = -1;
                        if (arg3 == mcReadSize) {
                            block_79:
                            sceMcClose(mcReadFd, (u32) var_a1, (s32) var_a2);
                            return -1;
                        }
                        return var_v0;
                    }
                    switch (arg3) {
                        case -2:
                            var_a2_6 = -0xFD;
                            break;
                        case -3:
                            var_a2_6 = -0xBF;
                            break;
                        case -4:
                            var_a2_6 = -0xF9;
                            break;
                        default:
                            var_a2_6 = ((arg3 ^ (-5)) == 0) ? (-0xF5) : (-0xFF);
                            break;
                    }
                    mcNotifyProgress(mcCurrentDrive, 0xB, var_a2_6, 0);
                    ;
                    block_112:
                    var_v0 = 0;
                    return var_v0;
                }
            } else {
                return var_v0;
            }
        }
        while (0);
    }
    var_v0_3 = arg3 ^ (-8);
    var_v1 = -0xC0;
}
