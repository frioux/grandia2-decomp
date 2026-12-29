/*
 * The memory card layer's per-frame side: the callbacks and what each finished
 * libmc command means, including the watch on the two ports.
 */
#include "mc.h"

#define MC_POLL_FRAMES 8          /* between two looks at the ports */
#define MC_FORMATTED_CLUSTERS 8000 /* free on a freshly formatted card */
#define MC_FORMAT_FRAMES 390      /* what formatting is shown to take */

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

    if (mcScreenState != MC_SAVE_IDLE) {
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

    if (status == sceMcExecIdle) {
        if (mcStatusPollWait > 0) {
            mcStatusPollWait--;
        } else {
            McPortStatus *card = &mcPortStatus[mcPollPort];

            card->lastType = card->type;
            if (sceMcGetInfo(mcPollPort, 0, &card->type, 0, 0) == 0) {
                mcStatusPollWait = MC_POLL_FRAMES;
            }
        }
        mcStatusBusyFrames = 0;
    } else if (status == sceMcExecFinish) {
        mcStatusBusyFrames = 0;
        mcStatusPollWait = MC_POLL_FRAMES;
        switch (cmd) {
            case sceMcFuncNoRead:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        return -1;
                    }
                } else {
                    if (result == sceMcResNoFormat) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == sceMcResFullDevice) {
                        error = MC_ERR_READ_SPACE;
                    } else if (result == sceMcResNoEntry) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == sceMcResDeniedPermit) {
                        error = MC_ERR_DENIED;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, MC_DONE_READ, error, 0);
                }
                break;
            case sceMcFuncNoWrite:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        mcProgressCallback(mcCurrentDrive, MC_DONE_SAVE, result, mcReadSize);
                        return -1;
                    } else {
                        mcProgressCallback(mcCurrentDrive, MC_DONE_SAVE, result, mcReadSize);
                    }
                    return -1;
                } else {
                    if (result == sceMcResNoFormat) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == sceMcResFullDevice) {
                        error = MC_ERR_CARD_FULL;
                    } else if (result == sceMcResNoEntry) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == sceMcResDeniedPermit) {
                        error = MC_ERR_DENIED;
                    } else if (result == sceMcResFailReplace) {
                        error = MC_ERR_REPLACE;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, MC_DONE_SAVE, error, 0);
                }
                break;
            case sceMcFuncNoCardInfo:
                card = &mcPortStatus[mcPollPort];
                switch (result) {
                    case sceMcResSucceed:
                        if (mcStatusInsertedPort >= 0) {
                            if (card->formatted != 0) {
                                if (card->type == sceMcTypePS2) {
                                    mcNotifyComplete(mcStatusInsertedPort, MC_DONE_DETECT, MC_DETECT, 0);
                                    mcNotifyComplete(mcStatusInsertedPort, MC_DONE_MOUNT, 0, 0);
                                }
                            } else {
                                if (card->type == sceMcTypePS2) {
                                    mcNotifyComplete(mcStatusInsertedPort, MC_DONE_DETECT, MC_DETECT, 0);
                                    mcNotifyComplete(mcStatusInsertedPort, MC_DONE_MOUNT, MC_ERR_UNFORMATTED, 0);
                                }
                            }
                            mcStatusInsertedPort = -1;
                        } else if (card->lastType == sceMcTypeNoCard && card->type == sceMcTypePS2) {
                            sceMcGetInfo(mcPollPort, 0, &card->type, &card->free, &card->formatted);
                            mcStatusInsertedPort = mcPollPort;
                            mcPollPort--;
                        }
                        break;
                    case sceMcResChangedCard:
                    case sceMcResNoFormat:
                        if (card->type == sceMcTypePS2) {
                            sceMcGetInfo(mcPollPort, 0, &card->type, &card->free, &card->formatted);
                            mcStatusInsertedPort = mcPollPort;
                            mcPollPort--;
                        }
                        break;
                    default:
                        if (card->lastType == sceMcTypePS2 && card->type == sceMcTypeNoCard) {
                            card->type = 0;
                            card->free = 0;
                            card->formatted = 0;
                            mcNotifyComplete(mcPollPort, MC_DONE_REMOVED, 0, 0);
                        }
                        break;
                }
                mcPollPort++;
                if (mcPollPort >= CARD_PORTS) {
                    mcPollPort = 0;
                }
                break;
            case sceMcFuncNoFormat:
                if (result < 0) {
                    mcNotifyComplete(mcCurrentDrive, MC_DONE_FORMAT, MC_ERR_NO_CARD, 0);
                } else {
                    mcPollPort = mcCurrentDrive;
                    mcPortStatus[mcPollPort].formatted = 1;
                    mcPortStatus[mcPollPort].free = MC_FORMATTED_CLUSTERS;
                    if (sceMcGetInfo(mcPollPort, 0, &mcPortStatus[mcPollPort].type, &mcPortStatus[mcPollPort].free, &mcPortStatus[mcPollPort].formatted) == 0) {
                        mcStatusPollWait = MC_POLL_FRAMES;
                    }
                    mcNotifyProgress(mcPollPort, MC_DONE_FORMAT, 100, 100);
                    mcNotifyComplete(mcPollPort, MC_DONE_FORMAT, 0, 0);
                }
                return 0;
            case sceMcFuncNoClose:
                if (result < 0) {
                    if (result == sceMcResNoFormat) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == sceMcResNoEntry) {
                        error = MC_ERR_NO_FILE;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, MC_DONE_SAVE, error, 0);
                }
                break;
        }
    } else if (status == sceMcExecRun) {
        mcStatusBusyFrames++;
        switch (cmd) {
            case sceMcFuncNoFormat:
                if (mcStatusBusyFrames >= MC_FORMAT_FRAMES) {
                    mcStatusBusyFrames = MC_FORMAT_FRAMES;
                }
                mcNotifyProgress(mcCurrentDrive, MC_DONE_FORMAT, mcStatusBusyFrames, MC_FORMAT_FRAMES);
                return -1;
            case sceMcFuncNoRead:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        return -1;
                    }
                    return -1;
                } else {
                    if (result == sceMcResNoFormat) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == sceMcResFullDevice) {
                        error = MC_ERR_READ_SPACE;
                    } else if (result == sceMcResNoEntry) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == sceMcResDeniedPermit) {
                        error = MC_ERR_DENIED;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcNotifyProgress(mcCurrentDrive, MC_DONE_READ, error, 0);
                }
                break;
            case sceMcFuncNoWrite:
                if (result >= 0) {
                    if (result == mcReadSize) {
                        sceMcClose(mcReadFd);
                        mcNotifyProgress(mcCurrentDrive, MC_DONE_SAVE, result, mcReadSize);
                        return -1;
                    } else {
                        mcNotifyProgress(mcCurrentDrive, MC_DONE_SAVE, mcSaveProgress, mcReadSize);
                        mcSaveProgress += mcReadSize / 14;
                        if (mcReadSize < mcSaveProgress) {
                            mcSaveProgress = mcReadSize;
                        }
                    }
                    return -1;
                } else {
                    if (result == sceMcResNoFormat) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == sceMcResFullDevice) {
                        error = MC_ERR_CARD_FULL;
                    } else if (result == sceMcResNoEntry) {
                        error = MC_ERR_NO_FILE;
                    } else if (result == sceMcResDeniedPermit) {
                        error = MC_ERR_DENIED;
                    } else if (result == sceMcResFailReplace) {
                        error = MC_ERR_REPLACE;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, MC_DONE_SAVE, error, 0);
                }
                break;
            case sceMcFuncNoClose:
                if (result < 0) {
                    if (result == sceMcResNoFormat) {
                        error = MC_ERR_UNFORMATTED;
                    } else if (result == sceMcResNoEntry) {
                        error = MC_ERR_NO_FILE;
                    } else {
                        error = MC_ERR_NO_CARD;
                    }
                    mcCompleteCallback(mcCurrentDrive, MC_DONE_SAVE, error, 0);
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
    if (++mcPollPort >= CARD_PORTS) {
        mcPollPort = 0;
    }
    return mcPollPort;
}

