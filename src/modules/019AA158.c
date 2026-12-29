#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 gSpecialBattlePtr[];
extern u8 D_019AD8C0[];
extern u8 D_019AD940[];
extern s32 BtlMod19AMovePay(s32);
extern s32 BtlMod19AMoveRelease(s32);
extern s32 BtlMod19AMoveFinish(s32);
extern s32 func_019A9A08(s32);
extern s32 func_019AA028(s32);
extern s32 BtlMod19AUnit4Attack1Draw();
extern s32 BtlMod19AMovieCallback();
extern s32 BtlMod19ACameraShot2();

void func_019AA158(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    s32 pad40;
    s32 pad44;
    s32 pad48;
    s32 pad4C;
    s32 pad50;
    s32 pad54;
    s32 pad58;
    s32 pad5C;
    s32 pad60;
    s32 pad64;
    s32 pad68;
    s32 pad6C;
    s32 pad70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    s32 pad80;
    s32 pad84;
    s32 pad88;
    s32 pad8C;
    s32 pad90;
    s32 pad94;
    s32 pad98;
    s32 pad9C;
    s32 padA0;
    s32 padA4;
    s32 padA8;
    s32 padAC;
    s32 padB0;
    s32 padB4;
    s32 padB8;
    s32 padBC;
    s32 padC0;
    s32 padC4;
    s32 padC8;
    s32 padCC;
    s32 padD0;
    s32 padD4;
    s32 padD8;
    s32 padDC;
    s32 padE0;
    s32 padE4;
    s32 padE8;
    s32 padEC;
    s32 padF0;
    s32 padF4;
    s32 padF8;
    s32 padFC;
    s32 pad100;
    s32 pad104;
    s32 pad108;
    s32 pad10C;
    s32 pad110;
    s32 pad114;
    s32 pad118;
    s32 pad11C;
    s32 pad120;
    s32 pad124;
    s32 pad128;
    s32 pad12C;
    s32 pad130;
    s32 pad134;
    s32 pad138;
    s32 pad13C;
    s32 pad140;
    s32 pad144;
    s32 pad148;
    s32 pad14C;
    s32 pad150;
    s32 pad154;
    s32 pad158;
    s32 pad15C;
    s32 pad160;
    s32 pad164;
    s32 pad168;
    s32 pad16C;
    s32 pad170;
    s32 pad174;
    s32 pad178;
    s32 pad17C;
    s32 pad180;
    s32 pad184;
    s32 pad188;
    s32 pad18C;
    s32 pad190;
    s32 pad194;
    s32 pad198;
    s32 pad19C;
    s32 pad1A0;
    s32 pad1A4;
    s32 pad1A8;
    s32 pad1AC;
    s32 pad1B0;
    s32 pad1B4;
    s32 pad1B8;
    s32 pad1BC;
    s32 pad1C0;
    s32 pad1C4;
    s32 pad1C8;
    s32 pad1CC;
    s32 pad1D0;
    s32 pad1D4;
    s32 pad1D8;
    s32 pad1DC;
    s32 pad1E0;
    s32 pad1E4;
    s32 pad1E8;
    s32 pad1EC;
    s32 pad1F0;
    s32 pad1F4;
    s32 pad1F8;
    s32 pad1FC;
    s32 pad200;
    s32 pad204;
    s32 pad208;
    s32 pad20C;
    s32 pad210;
    s32 pad214;
    s32 pad218;
    s32 pad21C;
    s32 pad220;
    s32 pad224;
    s32 pad228;
    s32 pad22C;
    s32 pad230;
    s32 pad234;
    s32 pad238;
    s32 pad23C;
    s32 pad240;
    s32 pad244;
    s32 pad248;
    s32 pad24C;
    s32 pad250;
    s32 pad254;
    s32 pad258;
    s32 pad25C;
    s32 pad260;
    s32 pad264;
    s32 pad268;
    s32 pad26C;
    s32 pad270;
    s32 pad274;
    s32 pad278;
    s32 pad27C;
    s32 pad280;
    s32 pad284;
    s32 pad288;
    s32 pad28C;
    s32 pad290;
    s32 pad294;
    s32 pad298;
    s32 pad29C;
    s32 pad2A0;
    s32 pad2A4;
    s32 pad2A8;
    s32 pad2AC;
    s32 pad2B0;
    s32 pad2B4;
    s32 pad2B8;
    s32 pad2BC;
    s32 pad2C0;
    s32 pad2C4;
    s32 pad2C8;
    s32 pad2CC;
    s32 pad2D0;
    s32 pad2D4;
    s32 pad2D8;
    s32 pad2DC;
    s32 pad2E0;
    s32 pad2E4;
    s32 pad2E8;
    s32 pad2EC;
    s32 pad2F0;
    s32 pad2F4;
    s32 pad2F8;
    s32 pad2FC;
    s32 pad300;
    s32 pad304;
    s32 pad308;
    s32 pad30C;
    s32 pad310;
    s32 pad314;
    s32 pad318;
    s32 pad31C;
    s32 pad320;
    s32 pad324;
    s32 pad328;
    s32 pad32C;
    s32 pad330;
    s32 pad334;
    s32 pad338;
    s32 pad33C;
    s32 pad340;
    s32 pad344;
    s32 pad348;
    s32 pad34C;
    s32 pad350;
    s32 pad354;
    s32 pad358;
    s32 pad35C;
    s32 pad360;
    s32 pad364;
    s32 pad368;
    s32 pad36C;
    s32 pad370;
    s32 pad374;
    s32 pad378;
    s32 pad37C;
    s32 pad380;
    s32 pad384;
    s32 pad388;
    s32 pad38C;
    s32 pad390;
    s32 pad394;
    s32 pad398;
    s32 pad39C;
    s32 pad3A0;
    s32 pad3A4;
    s32 pad3A8;
    s32 pad3AC;
    s32 pad3B0;
    s32 pad3B4;
    s32 pad3B8;
    s32 pad3BC;
    s32 pad3C0;
    s32 pad3C4;
    s32 pad3C8;
    s32 pad3CC;
    s32 pad3D0;
    s32 pad3D4;
    s32 pad3D8;
    s32 pad3DC;
    s32 pad3E0;
    s32 pad3E4;
    s32 pad3E8;
    s32 pad3EC;
    s32 pad3F0;
    s32 pad3F4;
    s32 pad3F8;
    s32 pad3FC;
    s32 pad400;
    s32 pad404;
    s32 pad408;
    s32 pad40C;
    s32 pad410;
    s32 pad414;
    s32 pad418;
    s32 pad41C;
    s32 v420;
    s32 v424;
    f32 v428;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod19AMovePay(a0))) return;
            *(s32 *)D_019AD940 = a0;
            CameraStart(0, 64, a0, BtlMod19ACameraShot2);
            M(s32, a0, 0x118) = BattleAlloc(136);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x5c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_019A9A08(a0);
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(a0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x5c))) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v4, 0x38) = 0;
                M(s32, v4, 0x3c) = 0;
                M(s32, v4, 0x44) = 0;
                M(s32, v4, 0x40) = 0;
                M(s32, a0, 0x104) = BtlMod19AUnit4Attack1Draw;
                M(s32, v4, 0x34) = SePlayHeld(0xb2a, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (1.0f <= M(f32, v4, 0x3c)) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 128);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.5f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 4e+01f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 4e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) - 3.0f);
            if (BtlUnitTop(*(s32 *)a0) <= 0.0f) {
                BtlMovieInit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) == 8) {
                BtlMoviePlay(D_019AD8C0, 4);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod19AMovieCallback, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
            } else if (M(s32, a0, 0x4c) >= 16) {
                v10 = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
                if (v10 == 2) {
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) >= 17) {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
                movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 4);
                v10 = 0;
                while (v10 < 8) {
                    ((struct { s32 e[256]; } *)v20)->e[v10] = 0;
                    v10 = (v10 + 1);
                }
                v10 = 8;
                while (v10 < 16) {
                    ((struct { f32 e[256]; } *)v20)->e[v10] = (((f32)(v10 - 8)) / 8.0f);
                    v10 = (v10 + 1);
                }
                v10 = 16;
                while (v10 < 0x100) {
                    ((struct { f32 e[256]; } *)v20)->e[v10] = 1.0f;
                    v10 = (v10 + 1);
                }
                func_00256A78(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, ((u8 *)v20));
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            break;
        case 1:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) <= 0) {
                M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            }
            break;
        case 3:
            M(s32, a0, 0x84) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 4:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x18), M(s32, v4, 0x1c), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -12.0f, -9.0f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 664.0f, 498.0f);
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                BtlUnitsSetSpeed(a0, 5, 0.0f);
            }
            break;
        case 5:
            BtlCamShakeStart(0, 3.0f, 3.0f, 6.0f, 6.0f, 1);
            BtlCamShakeSetMoviePos(-12.0f, -9.0f);
            M(s32, a0, 0x4c) = 0;
            M(s32, v4, 0x58) = 4;
            M(s32, a0, 0x54)++;
        case 6:
            if (!((M(s32, a0, 0x4c)) & 1)) {
                if (M(s32, v4, 0x58) >= 4) {
                    v10 = 0;
                    while (v10 < 4) {
                        ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = v10;
                        ((struct { f32 e[256]; } *)v20)->e[v10] = (((f32)syRand()) / 32768.0f);
                        v10 = (v10 + 1);
                    }
                    v10 = 0;
                    while (v10 < 3) {
                        v420 = (v10 + 1);
                        while (v420 < 4) {
                            if (((struct { f32 e[256]; } *)v20)->e[v10] < ((struct { f32 e[256]; } *)v20)->e[v420]) {
                                v424 = ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v10].a;
                                ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v420].a;
                                ((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[v420].a = v424;
                                v428 = ((struct { f32 e[256]; } *)v20)->e[v10];
                                ((struct { f32 e[256]; } *)v20)->e[v10] = ((struct { f32 e[256]; } *)v20)->e[v420];
                                ((struct { f32 e[256]; } *)v20)->e[v420] = v428;
                            }
                            v420 = (v420 + 1);
                        }
                        v10 = (v10 + 1);
                    }
                    M(s32, v4, 0x58) = 0;
                }
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[M(s32, v4, 0x58)].a]), 0x48) >= 64) {
                    UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[M(s32, v4, 0x58)].a]), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)), 0.0f, 3);
                }
                M(s32, v4, 0x58)++;
            }
            break;
        case 7:
            BtlCamShakeStart(10, 3.0f, 0.0f, 6.0f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-12.0f, -9.0f);
            M(s32, v4, 0x58) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 8:
            if (!((M(s32, a0, 0x4c)) & 1)) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[M(s32, v4, 0x58)].a]), 0x48) >= 64) {
                    BtlHitResolve(a0, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[((struct { u8 pad[72]; struct { s32 a; } e[1]; } *)v4)->e[M(s32, v4, 0x58)].a]), ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)));
                }
                M(s32, v4, 0x58)++;
                if (M(s32, v4, 0x58) >= 4) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                BtlMovieExit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(a0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            } else {
                BtlUnitsSetSpeed(a0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(s32, a0, 0x4c) >= 4) {
            CameraStart(1, 64, 0, 0);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod19AMoveFinish(a0);
            BtlMod19AMoveRelease(a0);
            func_019AA028(a0);
            return;
        }
        break;
    }
    if (M(s32, a0, 0x104)) {
        M(s32, v4, 0x44) = ((M(s32, v4, 0x44)) - 128);
        switch (M(s32, v4, 0x38)) {
        case 0:
            if (M(f32, v4, 0x3c) < 1.0f) {
                M(f32, v4, 0x3c) = (M(f32, v4, 0x3c) + 0.016666668f);
                if (1.0f < M(f32, v4, 0x3c)) {
                    M(f32, v4, 0x3c) = 1.0f;
                }
                M(f32, v4, 0x40) = M(f32, v4, 0x3c);
            }
            break;
        case 1:
            if (0.0f < M(f32, v4, 0x40)) {
                M(f32, v4, 0x40) = (M(f32, v4, 0x40) - 0.0056818184f);
                if (M(f32, v4, 0x40) <= 0.0f) {
                    sdStop(M(s32, v4, 0x34));
                    M(f32, v4, 0x3c) = M(f32, v4, 0x40) = 0.0f;
                    M(s32, a0, 0x104) = 0;
                }
            }
            break;
        }
    }
}
