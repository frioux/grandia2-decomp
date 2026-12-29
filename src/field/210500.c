#include "common.h"
#include "field_camera.h"

/* the camera script interpreter */

extern s32 D_0023AD50;          /* frames the script waits */
extern s32 D_0023AD54[];
extern s32 D_0023AD58[];
extern s32 D_0023ADD0[];
extern s32 *D_0023AE64;         /* the next script word */
extern s32 D_0023AE68;          /* script flags */
extern s8 D_002397FE;
extern s32 D_00248FF4;
extern s32 D_00249064;
extern CamScrInterp D_249078[3];
extern CamScrInterp D_2490A0;
extern CamScrInterp D_2490C8;
extern CamScrInterp D_2490F0[3];
extern CamScrInterp D_249118;
extern CamScrInterp D_249140;
extern CamScrInterp D_249168;
extern CamScrInterp D_249190[3];
extern CamScrInterp D_2491B8;
extern CamScrInterp D_2491E0;
extern CamScrInterp D_249208;
extern CamScrInterp D_249230;
extern CamScrPath D_249258;
extern CamScrPath D_249278;
extern u8 *FldCamConfigGet(void);
extern s16 FieldCamGetZoomMode(void);
extern s32 EvtFlagSetByType(s16, s16, s32);
extern s32 FldMoveCmdGlobalAdd32(s32 *, f32, f32);

static inline s32 TurnAngle(CamScrInterp *interp) {
    double full = 360.0;
    f32 degrees = CamScrInterpStep(interp);

    if (degrees >= full) {
        degrees -= full;
    } else if (degrees < 0.0f) {
        degrees += full;
    }
    return degrees * 65536.0 / 360.0;
}

static inline void SetPath(CamScrPath *path) {
    CamScrPathStart(path, ((s16 *) D_0023AE64)[2]);
    path->x = CamScrArgFloat(D_0023AE64[2]);
    path->y = CamScrArgFloat(D_0023AE64[3]);
    path->z = CamScrArgFloat(D_0023AE64[4]);
    D_0023AE64 += 5;
}

u32 CamScrExec(u32 state, FieldCamera *camera, s32 *script) {
    u32 ret;
    s32 v;
    f32 f;

    ret = 2;
    switch (state) {
    case 1:
        D_0023AE64 = script;
        CamScrReset(camera);
        break;
    case 0:
    case 3:
    case 4:
        return state;
    case 16:
        D_0023AE64 = D_0023AD58;
        CamScrReset(camera);
        break;
    case 17:
        D_0023AE64 = D_0023ADD0;
        CamScrReset(camera);
        break;
    case 2:
    default:
        break;
    }

    if (D_0023AE68 & 1) {
        D_0023AD50 = 0;
        D_0023AE64 = D_0023AD54;
    }

    while (D_0023AD50 == 0) {
        if (*D_0023AE64 == 0x1FFFF) {
            s16 kind = FieldCamGetZoomMode();
            s32 flags = *(s32 *) (FldCamConfigGet() + 4);

            if (flags & 1) {
                if (flags & 8) {
                    D_002397FE = 1;
                }
            } else if (kind != 1) {
                D_002397FE = 1;
            }
            CamLockSet(0, 0);
            ret = 0;
            CamLockSet(1, 0);
            D_0023AD50 = 0;
            camera->flags |= 8;
            D_0023AE68 &= ~0xFF;
            break;
        } else if (*D_0023AE64 == 0x1FFFE) {
            D_0023AD50 = 0;
            ret = 0;
            D_0023AE68 &= ~0xFF;
            break;
        } else if (*D_0023AE64 == 0x10011) {
            CamScrSetMove(camera, 0, D_0023AE64[1]);
            CamScrSetMove(camera, 1, D_0023AE64[2]);
            CamScrSetMove(camera, 2, D_0023AE64[3]);
            D_0023AE64 += 4;
        } else if (*D_0023AE64 == 0x10012) {
            CamScrSetPos(camera, 0, D_0023AE64[1]);
            CamScrSetPos(camera, 1, D_0023AE64[2]);
            CamScrSetPos(camera, 2, D_0023AE64[3]);
            D_0023AE64 += 4;
        } else if (*D_0023AE64 == 0x10013) {
            CamScrSetTurn(camera, 0, D_0023AE64[1]);
            CamScrSetTurn(camera, 1, D_0023AE64[2]);
            CamScrSetTurn(camera, 2, D_0023AE64[3]);
            D_0023AE64 += 4;
        } else if (*D_0023AE64 == 0x10014) {
            CamScrSetClip(camera, 0, D_0023AE64[1]);
            CamScrSetClip(camera, 1, D_0023AE64[2]);
            CamScrSetClip(camera, 2, D_0023AE64[3]);
            D_0023AE64 += 4;
        } else if (*D_0023AE64 == 0x10015) {
            v = D_0023AE64[1];
            if (v == CAM_SCR_SAVESTART) {
                camera->zoom = *(f32 *) &D_00248FF4;
            } else if (v == CAM_SCR_SAVEMAP) {
                camera->zoom = *(f32 *) &D_00249064;
            } else {
                camera->zoom = CamScrArgFloat(v);
            }
            D_0023AE64 += 2;
        } else if (*D_0023AE64 == 0x10021) {
            D_0023AD50 = D_0023AE64[1];
            if (D_0023AD50 < 0) {
                D_0023AD50 = 0;
            }
            D_0023AE64 += 2;
        } else if (*D_0023AE64 == 0x10022) {
            EvtFlagSetByType(1, 0xF0, D_0023AE64[1]);
            D_0023AE64 += 2;
        } else if (*D_0023AE64 == 0x10023) {
            FldMoveCmdGlobalAdd32(D_0023AE64 + 1, D_0023AE64[5], D_0023AE64[4]);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10025) {
            FldMoveCmdGlobalAdd32(D_0023AE64 + 1, CamScrArgFloat(D_0023AE64[5]), CamScrArgFloat(D_0023AE64[4]));
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10024) {
            if (!(D_0023AE68 & 2)) {
                ret = 3;
                v = 0;          /* matching quirk: keeps the branch a branch */
            }
            D_0023AE64 += 1;
            break;
        } else if (*D_0023AE64 == 0x10043) {
            CamScrPersInterpStart(&D_249208, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10031) {
            CamScrMoveInterpStart(&D_249078[0], 0, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10032) {
            CamScrMoveInterpStart(&D_2490A0, 1, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10033) {
            CamScrMoveInterpStart(&D_2490C8, 2, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10034) {
            CamScrTurnInterpStart(&D_2490F0[0], 0, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 7;
        } else if (*D_0023AE64 == 0x10035) {
            CamScrTurnInterpStart(&D_249118, 1, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 7;
        } else if (*D_0023AE64 == 0x10036) {
            CamScrTurnInterpStart(&D_249140, 2, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 7;
        } else if (*D_0023AE64 == 0x10037) {
            CamScrZoomInterpStart(&D_249168, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10051) {
            CamScrPosInterpStart(&D_249190[0], 0, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10052) {
            CamScrPosInterpStart(&D_2491B8, 1, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10053) {
            CamScrPosInterpStart(&D_2491E0, 2, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10054) {
            CamScrLengthInterpStart(&D_249230, (CamScrInterpCmd *) D_0023AE64, camera);
            D_0023AE64 += 6;
        } else if (*D_0023AE64 == 0x10061) {
            SetPath(&D_249258);
        } else if (*D_0023AE64 == 0x10062) {
            SetPath(&D_249278);
        } else if (*D_0023AE64 == 0x10046) {
            if (D_0023AE64[1] == 0) {
                camera->flags &= ~2;
            } else {
                camera->flags |= 2;
            }
            D_0023AE64 += 2;
        } else if (*D_0023AE64 == 0x10047) {
            if (D_0023AE64[1] == 0) {
                D_002397FE = 0;
            } else {
                D_002397FE = 1;
            }
            D_0023AE64 += 2;
        } else if (*D_0023AE64 == 0x10048) {
            f32 height = CamScrArgFloat(D_0023AE64[1]);
            u8 *room = FldCamConfigGet();

            *(f32 *) (room + 0x10) = height;
            *(f32 *) (room + 0x14) = height;
            D_0023AE64 += 2;
        } else if (*D_0023AE64 == 0x10001) {
            D_0023AE64 += 1;
        } else {
            camera->flags = 0;
            ret = 4;
            D_0023AD50 = 0;
            break;
        }
    }

    if (D_0023AD50 > 0) {
        D_0023AD50--;
        if (D_249078[0].active) {
            camera->lookAt[0] = CamScrInterpStep(&D_249078[0]);
        }
        if (D_249078[1].active) {
            camera->lookAt[1] = CamScrInterpStep(&D_249078[1]);
        }
        if (D_249078[2].active) {
            camera->lookAt[2] = CamScrInterpStep(&D_249078[2]);
        }
        if (D_2490F0[0].active) {
            camera->pitch = TurnAngle(&D_2490F0[0]);
        }
        if (D_2490F0[1].active) {
            camera->yaw = TurnAngle(&D_2490F0[1]);
        }
        if (D_2490F0[2].active) {
            camera->roll = TurnAngle(&D_2490F0[2]);
        }
        if (D_249168.active) {
            camera->zoom = CamScrInterpStep(&D_249168);
        }
        if (D_249190[0].active) {
            camera->eye[0] = CamScrInterpStep(&D_249190[0]);
        }
        if (D_249190[1].active) {
            camera->eye[1] = CamScrInterpStep(&D_249190[1]);
        }
        if (D_249190[2].active) {
            camera->eye[2] = CamScrInterpStep(&D_249190[2]);
        }
        if (D_249208.active) {
            CamSetFov(camera, CamScrInterpStep(&D_249208));
        }
        if (D_249230.active) {
            camera->dist = CamScrInterpStep(&D_249230);
        }
        if (D_249258.active) {
            if (D_249258.type == 0) {
                camera->lookAt[0] = mapPathWork->small[D_249258.idx].x[D_249258.frame] + D_249258.x;
                camera->lookAt[1] = mapPathWork->small[D_249258.idx].y[D_249258.frame] + D_249258.y;
                camera->lookAt[2] = mapPathWork->small[D_249258.idx].z[D_249258.frame] + D_249258.z;
            } else {
                camera->lookAt[0] = mapPathWork->big[D_249258.idx].x[D_249258.frame] + D_249258.x;
                camera->lookAt[1] = mapPathWork->big[D_249258.idx].y[D_249258.frame] + D_249258.y;
                camera->lookAt[2] = mapPathWork->big[D_249258.idx].z[D_249258.frame] + D_249258.z;
            }
            if (++D_249258.frame >= D_249258.count) {
                D_249258.active = 0;
                if (D_249258.type == 0) {
                    mapPathWork->smallUsed[D_249258.idx] = 0;
                } else {
                    mapPathWork->bigUsed[D_249258.idx] = 0;
                }
            }
        }
        if (D_249278.active) {
            /* the original tests the other path's type here */
            if (D_249258.type == 0) {
                camera->eye[0] = mapPathWork->small[D_249278.idx].x[D_249278.frame] + D_249278.x;
                camera->eye[1] = mapPathWork->small[D_249278.idx].y[D_249278.frame] + D_249278.y;
                camera->eye[2] = mapPathWork->small[D_249278.idx].z[D_249278.frame] + D_249278.z;
            } else {
                camera->eye[0] = mapPathWork->big[D_249278.idx].x[D_249278.frame] + D_249278.x;
                camera->eye[1] = mapPathWork->big[D_249278.idx].y[D_249278.frame] + D_249278.y;
                camera->eye[2] = mapPathWork->big[D_249278.idx].z[D_249278.frame] + D_249278.z;
            }
            if (++D_249278.frame >= D_249278.count) {
                D_249278.active = 0;
                if (D_249278.type == 0) {
                    mapPathWork->smallUsed[D_249278.idx] = 0;
                } else {
                    mapPathWork->bigUsed[D_249278.idx] = 0;
                }
            }
        }
    }
    return ret;
}
