#include "common.h"

extern s32 mcScreenState;
extern s32 sceMcSync(s32, s32 *, void *);
extern s32 mcSaveStep(s32);
extern s32 mcOnSyncResult(s32, s32, s32, s32);

void func_002544E0(void) {
}

s32 mcStat(s32 a) {
    s32 s[2];

    if (mcScreenState != 0) {
        mcSaveStep(a);
        return -1;
    }
    s[0] = 0;
    {
        s32 r = sceMcSync(1, s, (void *)((u32)s | 4));
        s32 y = s[1];

        return mcOnSyncResult(a, r, s[0], y);
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 type;
    s32 free;
    s32 format;
    s32 last;
    s32 unk1C;
} Card;
extern Card mcPortStatus[];
extern s32 mcPollPort;
extern s32 D_002E652C;
extern s32 D_002E666C;
extern s32 mcFormatProgress;
extern s32 mcReadSize;
extern s32 mcReadFd;
extern s32 mcCurrentDrive;
extern s32 mcSaveProgress;
extern s32 (*mcCompleteCallback)(s32 drive, s32 what, s32 result, s32 size);
extern s32 (*mcProgressCallback)(s32 drive, s32 what, s32 done, s32 size);
extern s32 mcNotifyComplete(s32 drive, s32 what, s32 result, s32 size);
extern s32 mcNotifyProgress(s32 drive, s32 what, s32 done, s32 size);
extern s32 sceMcClose(s32);
extern s32 sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);

/* Act on what sceMcSync said: status -1 is nothing running, 0 running and 1
 * done, of the command cmd. */
s32 mcOnSyncResult(s32 arg0, s32 status, s32 cmd, s32 result) {
    Card *card;
    s32 error;

    if (status == -1) {
        if (D_002E666C > 0) {
            D_002E666C--;
        } else {
            Card *card = &mcPortStatus[mcPollPort];

            card->last = card->type;
            if (sceMcGetInfo(mcPollPort, 0, &card->type, 0, 0) == 0) {
                D_002E666C = 8;
            }
        }
        mcFormatProgress = 0;
    } else if (status == 1) {
        mcFormatProgress = 0;
        D_002E666C = 8;
        switch (cmd) {
            case 5:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        return -1;
                    }
                } else {
                    if (result == -2) {
                        error = -0xFD;
                    } else if (result == -3) {
                        error = -0xBF;
                    } else if (result == -4) {
                        error = -0xF9;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else {
                        error = -0xFF;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xB, error, 0);
                }
                break;
            case 6:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        mcProgressCallback(mcCurrentDrive, 0xC, result, mcReadSize);
                        return -1;
                    } else {
                        mcProgressCallback(mcCurrentDrive, 0xC, result, mcReadSize);
                    }
                    return -1;
                } else {
                    if (result == -2) {
                        error = -0xFD;
                    } else if (result == -3) {
                        error = -0xFC;
                    } else if (result == -4) {
                        error = -0xF9;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else if (result == -8) {
                        error = -0xC0;
                    } else {
                        error = -0xFF;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                break;
            case 1:
                card = &mcPortStatus[mcPollPort];
                switch (result) {
                    case 0:
                        if (D_002E652C >= 0) {
                            if (card->format != 0) {
                                if (card->type == 2) {
                                    mcNotifyComplete(D_002E652C, 0x12, 0x41, 0);
                                    mcNotifyComplete(D_002E652C, 1, 0, 0);
                                }
                            } else {
                                if (card->type == 2) {
                                    mcNotifyComplete(D_002E652C, 0x12, 0x41, 0);
                                    mcNotifyComplete(D_002E652C, 1, -0xFD, 0);
                                }
                            }
                            D_002E652C = -1;
                        } else if (card->last == 0 && card->type == 2) {
                            sceMcGetInfo(mcPollPort, 0, &card->type, &card->free, &card->format);
                            D_002E652C = mcPollPort;
                            mcPollPort--;
                        }
                        break;
                    case -1:
                    case -2:
                        if (card->type == 2) {
                            sceMcGetInfo(mcPollPort, 0, &card->type, &card->free, &card->format);
                            D_002E652C = mcPollPort;
                            mcPollPort--;
                        }
                        break;
                    default:
                        if (card->last == 2 && card->type == 0) {
                            card->type = 0;
                            card->free = 0;
                            card->format = 0;
                            mcNotifyComplete(mcPollPort, 2, 0, 0);
                        }
                        break;
                }
                mcPollPort++;
                if (mcPollPort >= 2) {
                    mcPollPort = 0;
                }
                break;
            case 16:
                if (result < 0) {
                    mcNotifyComplete(mcCurrentDrive, 3, -0xFF, 0);
                } else {
                    mcPollPort = mcCurrentDrive;
                    mcPortStatus[mcPollPort].format = 1;
                    mcPortStatus[mcPollPort].free = 8000;
                    if (sceMcGetInfo(mcPollPort, 0, &mcPortStatus[mcPollPort].type, &mcPortStatus[mcPollPort].free, &mcPortStatus[mcPollPort].format) == 0) {
                        D_002E666C = 8;
                    }
                    mcNotifyProgress(mcPollPort, 3, 100, 100);
                    mcNotifyComplete(mcPollPort, 3, 0, 0);
                }
                return 0;
            case 3:
                if (result < 0) {
                    if (result == -2) {
                        error = -0xFD;
                    } else if (result == -4) {
                        error = -0xF9;
                    } else {
                        error = -0xFF;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                break;
        }
    } else if (status == 0) {
        mcFormatProgress++;
        switch (cmd) {
            case 16:
                if (mcFormatProgress >= 390) {
                    mcFormatProgress = 390;
                }
                mcNotifyProgress(mcCurrentDrive, 3, mcFormatProgress, 390);
                return -1;
            case 5:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        return -1;
                    }
                    return -1;
                } else {
                    if (result == -2) {
                        error = -0xFD;
                    } else if (result == -3) {
                        error = -0xBF;
                    } else if (result == -4) {
                        error = -0xF9;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else {
                        error = -0xFF;
                    }
                    mcNotifyProgress(mcCurrentDrive, 0xB, error, 0);
                }
                break;
            case 6:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        mcNotifyProgress(mcCurrentDrive, 0xC, result, mcReadSize);
                        return -1;
                    } else {
                        mcNotifyProgress(mcCurrentDrive, 0xC, mcSaveProgress, mcReadSize);
                        mcSaveProgress += mcReadSize / 14;
                        if (mcReadSize < mcSaveProgress) {
                            mcSaveProgress = mcReadSize;
                        }
                    }
                    return -1;
                } else {
                    if (result == -2) {
                        error = -0xFD;
                    } else if (result == -3) {
                        error = -0xFC;
                    } else if (result == -4) {
                        error = -0xF9;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else if (result == -8) {
                        error = -0xC0;
                    } else {
                        error = -0xFF;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                break;
            case 3:
                if (result < 0) {
                    if (result == -2) {
                        error = -0xFD;
                    } else if (result == -4) {
                        error = -0xF9;
                    } else {
                        error = -0xFF;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                return -1;
        }
    }
    return 0;
}
