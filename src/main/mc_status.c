/*
 * The memory card layer's per-frame side: the callbacks and what each finished
 * libmc command means, including the watch on the two ports.
 */
#include "mc.h"

extern s32 mcStatusInsertedPort; /* the port whose card has just gone in, or -1 */
extern s32 mcStatusPollWait; /* frames to the next look at a port */
extern s32 mcStatusBusyFrames; /* frames the running command has taken */

void func_002544A8(void) {
}

void mcSetCompleteCallback(McCallback callback) {
    mcCompleteCallback = callback;
}

void func_002544C0(void) {
}

void func_002544C8(void) {
}

void mcSetProgressCallback(McCallback callback) {
    mcProgressCallback = callback;
}

void func_002544E0(void) {
}

/* Once a frame: the save's next step, or what the last command did. */
s32 mcStat(s32 drive) {
    s32 sync[2]; /* command and result */

    if (mcScreenState != 0) {
        mcSaveStep();
        return -1;
    }
    sync[0] = 0;
    {
        s32 r = sceMcSync(1, sync, (s32 *)((u32)sync | 4));
        s32 result = sync[1];

        return mcOnSyncResult(drive, r, sync[0], result);
    }
}


/* Act on what sceMcSync said: status -1 is nothing running, 0 running and 1
 * done, of the command cmd. */
s32 mcOnSyncResult(s32 drive, s32 status, s32 cmd, s32 result) {
    McPortStatus *card;
    s32 error;

    if (status == -1) {
        if (mcStatusPollWait > 0) {
            mcStatusPollWait--;
        } else {
            McPortStatus *card = &mcPortStatus[mcPollPort];

            card->lastType = card->type;
            if (sceMcGetInfo(mcPollPort, 0, &card->type, 0, 0) == 0) {
                mcStatusPollWait = 8;
            }
        }
        mcStatusBusyFrames = 0;
    } else if (status == 1) {
        mcStatusBusyFrames = 0;
        mcStatusPollWait = 8;
        switch (cmd) {
            case 5:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        return -1;
                    }
                } else {
                    if (result == -2) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == -3) {
                        error = -0xBF;
                    } else if (result == -4) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else {
                        error = MC_ERR_NO_CARD;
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
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == -3) {
                        error = MC_ERR_CARD_FULL;
                    } else if (result == -4) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else if (result == -8) {
                        error = -0xC0;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                break;
            case 1:
                card = &mcPortStatus[mcPollPort];
                switch (result) {
                    case 0:
                        if (mcStatusInsertedPort >= 0) {
                            if (card->formatted != 0) {
                                if (card->type == 2) {
                                    mcNotifyComplete(mcStatusInsertedPort, 0x12, 0x41, 0);
                                    mcNotifyComplete(mcStatusInsertedPort, 1, 0, 0);
                                }
                            } else {
                                if (card->type == 2) {
                                    mcNotifyComplete(mcStatusInsertedPort, 0x12, 0x41, 0);
                                    mcNotifyComplete(mcStatusInsertedPort, 1, MC_ERR_UNFORMATTED, 0);
                                }
                            }
                            mcStatusInsertedPort = -1;
                        } else if (card->lastType == 0 && card->type == 2) {
                            sceMcGetInfo(mcPollPort, 0, &card->type, &card->free, &card->formatted);
                            mcStatusInsertedPort = mcPollPort;
                            mcPollPort--;
                        }
                        break;
                    case -1:
                    case -2:
                        if (card->type == 2) {
                            sceMcGetInfo(mcPollPort, 0, &card->type, &card->free, &card->formatted);
                            mcStatusInsertedPort = mcPollPort;
                            mcPollPort--;
                        }
                        break;
                    default:
                        if (card->lastType == 2 && card->type == 0) {
                            card->type = 0;
                            card->free = 0;
                            card->formatted = 0;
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
                    mcNotifyComplete(mcCurrentDrive, 3, MC_ERR_NO_CARD, 0);
                } else {
                    mcPollPort = mcCurrentDrive;
                    mcPortStatus[mcPollPort].formatted = 1;
                    mcPortStatus[mcPollPort].free = 8000;
                    if (sceMcGetInfo(mcPollPort, 0, &mcPortStatus[mcPollPort].type, &mcPortStatus[mcPollPort].free, &mcPortStatus[mcPollPort].formatted) == 0) {
                        mcStatusPollWait = 8;
                    }
                    mcNotifyProgress(mcPollPort, 3, 100, 100);
                    mcNotifyComplete(mcPollPort, 3, 0, 0);
                }
                return 0;
            case 3:
                if (result < 0) {
                    if (result == -2) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == -4) {
                        error = MC_ERR_NO_FILE;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                break;
        }
    } else if (status == 0) {
        mcStatusBusyFrames++;
        switch (cmd) {
            case 16:
                if (mcStatusBusyFrames >= 390) {
                    mcStatusBusyFrames = 390;
                }
                mcNotifyProgress(mcCurrentDrive, 3, mcStatusBusyFrames, 390);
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
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == -3) {
                        error = -0xBF;
                    } else if (result == -4) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else {
                        error = MC_ERR_NO_CARD;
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
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == -3) {
                        error = MC_ERR_CARD_FULL;
                    } else if (result == -4) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == -5) {
                        error = -0xF5;
                    } else if (result == -8) {
                        error = -0xC0;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                break;
            case 3:
                if (result < 0) {
                    if (result == -2) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == -4) {
                        error = MC_ERR_NO_FILE;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, 0xC, error, 0);
                }
                return -1;
        }
    }
    return 0;
}

s32 mcUnmount(void) {
    return 0;
}

void func_00254C18(void) {
}

s32 mcNotifyComplete(s32 drive, s32 what, s32 result, s32 size) {
    if (mcCompleteCallback != 0) {
        mcCompleteCallback(drive, what, result, size);
        return 0;
    }
    return 1;
}

s32 mcNotifyProgress(s32 drive, s32 what, s32 done, s32 size) {
    if (mcProgressCallback != 0) {
        mcProgressCallback(drive, what, done, size);
        return 0;
    }
    return 1;
}

s32 mcNextPollPort(void) {
    if (++mcPollPort >= 2) {
        mcPollPort = 0;
    }
    return mcPollPort;
}

