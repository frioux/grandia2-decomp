#ifndef SLOTS_H
#define SLOTS_H

/* The main executable's functions as the overlays call them: through the
 * tables of pointers it copies to 0x100000 (docs/binaries.md). NameSlot is the
 * slot of the function Name; where a file declares the pointer with another
 * type than the macro Name does, it casts NameSlot itself. tools/slots.py
 * puts these names into files that write the addresses. */

/* The macros read the tables as integers, which keeps the reads in order with
 * stores of s32 around them. A few functions have it otherwise:
 * SLOT_AS_POINTER(njPushMatrixEx)(). SLOT_AS_INT is the default spelled out. */
#define SLOT_AS_INT(name) ((__typeof__(name)) *(s32 *) name##Slot)
#define SLOT_AS_POINTER(name) (*(__typeof__(name) *) name##Slot)

#define func_00251F68Slot 0x100000
#define afsCloseSlot 0x100004
#define afsClose ((void (*)(void *))*(s32 *)afsCloseSlot)
#define func_00251FB8Slot 0x100008
#define func_00251FC0Slot 0x10000C
#define func_00251FC8Slot 0x100010
#define afsGetSizeSlot 0x100014
#define afsGetSectorsSlot 0x100018
#define afsGetSectors ((s32 (*)(void *))*(s32 *)afsGetSectorsSlot)
#define func_00251FE0Slot 0x10001C
#define func_00251FE8Slot 0x100020
#define afsGetPartitionStateSlot 0x100024
#define afsGetPartitionState ((s32 (*)(s32))*(s32 *)afsGetPartitionStateSlot)
#define afsGetStateSlot 0x100028
#define afsGetState ((s32 (*)(void *))*(s32 *)afsGetStateSlot)
#define afsResetSlot 0x10002C
#define afsLoadPartitionSlot 0x100030
#define afsLoadPartition ((s32 (*)(s32, s32, s32, s32))*(s32 *)afsLoadPartitionSlot)
#define afsOpenByNameSlot 0x100034
#define afsOpenByName ((void * (*)(s32 *, s32))*(s32 *)afsOpenByNameSlot)
#define afsOpenSlot 0x100038
#define afsOpen ((s32 (*)(s32, s32))*(s32 *)afsOpenSlot)
#define afsReadSlot 0x10003C
#define afsRead ((void (*)(void *, s32, void *))*(s32 *)afsReadSlot)
#define func_00252678Slot 0x100040
#define func_00252680Slot 0x100044
#define afsStopSlot 0x100048
#define func_002526D0Slot 0x10004C
#define func_002526D8Slot 0x100050
#define func_002526E0Slot 0x100054
#define func_002526E8Slot 0x100058
#define func_002526F0Slot 0x10005C
#define func_002526F8Slot 0x100060
#define func_00252700Slot 0x100064
#define func_00252708Slot 0x100068
#define func_00252710Slot 0x10006C
#define func_00252718Slot 0x100070
#define func_00252720Slot 0x100074
#define func_00252728Slot 0x100078
#define func_00252730Slot 0x10007C
#define func_00252738Slot 0x100080
#define func_00252740Slot 0x100084
#define func_00252748Slot 0x100088
#define func_00252750Slot 0x10008C
#define func_00252758Slot 0x100090
#define func_00252760Slot 0x100094
#define func_00252768Slot 0x100098
#define func_00252770Slot 0x10009C
#define func_00252778Slot 0x1000A0
#define func_00252780Slot 0x1000A4
#define func_00252788Slot 0x1000A8
#define func_00252790Slot 0x1000AC
#define func_00252798Slot 0x1000B0
#define func_002527A0Slot 0x1000B4
#define func_002527A8Slot 0x1000B8
#define func_002527B0Slot 0x1000BC
#define func_002527B8Slot 0x1000C0
#define func_002527C0Slot 0x1000C4
#define func_002527C8Slot 0x1000C8
#define func_002527D0Slot 0x1000CC
#define func_002527D8Slot 0x1000D0
#define func_002527E0Slot 0x1000D4
#define func_002527E8Slot 0x1000D8
#define func_002527F0Slot 0x1000DC
#define func_002527F8Slot 0x1000E0
#define func_00252800Slot 0x1000E4
#define func_00252808Slot 0x1000E8
#define func_00252810Slot 0x1000EC
#define func_00252818Slot 0x1000F0
#define func_00252820Slot 0x1000F4
#define func_00252828Slot 0x1000F8
#define func_00252830Slot 0x1000FC
#define func_00252838Slot 0x100100
#define func_00252840Slot 0x100104
#define func_00252848Slot 0x100108
#define func_00252850Slot 0x10010C
#define func_00252858Slot 0x100110
#define func_00252860Slot 0x100114
#define func_00252868Slot 0x100118
#define func_00252870Slot 0x10011C
#define func_00252878Slot 0x100120
#define func_00252880Slot 0x100124
#define func_00252918_2Slot 0x100128
#define mcCalcSaveSizeSlot 0x10012C
#define func_002529E8Slot 0x100130
#define func_002529F0Slot 0x100134
#define func_002529F8_2Slot 0x100138
#define func_00252A00Slot 0x10013C
#define func_00252A08Slot 0x100140
#define func_00252A10_2Slot 0x100144
#define func_00252A40Slot 0x100148
#define func_00252A48Slot 0x10014C
#define func_00252A50Slot 0x100150
#define func_00252A58Slot 0x100154
#define func_00252A60Slot 0x100158
#define func_00252A68_2Slot 0x10015C
#define func_00252AD0Slot 0x100160
#define func_00252AD8_2Slot 0x100164
#define func_00252EE0_2Slot 0x100168
#define func_00253088_2Slot 0x10016C
#define func_002530D0Slot 0x100170
#define func_002530D8Slot 0x100174
#define func_002530E0_2Slot 0x100178
#define mcFindFileSlot 0x10017C
#define func_00253258Slot 0x100180
#define func_00253260Slot 0x100184
#define func_00253268_2Slot 0x100188
#define func_00253378Slot 0x10018C
#define mcMakeSaveImageSlot 0x100190
#define func_00253470Slot 0x100194
#define func_00253478_2Slot 0x100198
#define func_00253520Slot 0x10019C
#define func_00253528Slot 0x1001A0
#define func_00253530Slot 0x1001A4
#define func_00253538_2Slot 0x1001A8
#define func_00253540_2Slot 0x1001AC
#define func_002544A8Slot 0x1001B0
#define func_002544B0_2Slot 0x1001B4
#define func_002544C0Slot 0x1001B8
#define func_002544C8Slot 0x1001BC
#define func_002544D0_2Slot 0x1001C0
#define func_002544E0Slot 0x1001C4
#define func_002544E8_2Slot 0x1001C8
#define func_00254C10_2Slot 0x1001CC
#define func_00254C18Slot 0x1001D0
#define func_00254CD0_2Slot 0x1001D4
#define func_00254D88Slot 0x1001D8
#define func_00254D90_2Slot 0x1001DC
#define func_00254E40_2Slot 0x1001E0
#define func_00254E50Slot 0x1001E4
#define func_00254E58Slot 0x1001E8
#define func_00254E60Slot 0x1001EC
#define func_00254E68Slot 0x1001F0
#define func_00254E70Slot 0x1001F4
#define func_00254E78Slot 0x1001F8
#define func_00254E80Slot 0x1001FC
#define mcAnalyzeSaveImageSlot 0x100200
#define mcAnalyzeSaveImage ((s32 (*)(SaveImageInfo *, void *))*(s32 *)mcAnalyzeSaveImageSlot)
#define buCalcBackupFileSizeSlot 0x100204
#define func_002529E8_2Slot 0x100208
#define func_002529F0_2Slot 0x10020C
#define mcDeleteFileSlot 0x100210
#define mcDeleteFile ((void (*)(void))*(s32 *)mcDeleteFileSlot)
#define func_00252A00_2Slot 0x100214
#define func_00252A08_2Slot 0x100218
#define mcCheckSyncSlot 0x10021C
#define mcCheckSync ((s32 (*)())*(s32 *)mcCheckSyncSlot)
#define func_00252A40_2Slot 0x100220
#define func_00252A48_2Slot 0x100224
#define func_00252A50_2Slot 0x100228
#define func_00252A58_2Slot 0x10022C
#define func_00252A60_2Slot 0x100230
#define mcFormatStartSlot 0x100234
#define mcFormatStart ((void (*)(s32, s32, s32, s32, s32))*(s32 *)mcFormatStartSlot)
#define func_00252AD0_2Slot 0x100238
#define mcGetDiskInfoSlot 0x10023C
#define mcGetDiskInfo ((s32 (*)())*(s32 *)mcGetDiskInfoSlot)
#define mcGetFileInfoSlot 0x100240
#define mcGetFileInfo ((s32 (*)(s32, u8 *, u8 *))*(s32 *)mcGetFileInfoSlot)
#define mcGetFileSizeSlot 0x100244
#define mcGetFileSize ((s32 (*)(s32, char *))*(s32 *)mcGetFileSizeSlot)
#define func_002530D0_2Slot 0x100248
#define func_002530D8_2Slot 0x10024C
#define mcInitSlot 0x100250
#define mcInit ((s32 (*)(s32, s32, s32, s32))*(s32 *)mcInitSlot)
#define func_002531C8_2Slot 0x100254
#define func_00253258_2Slot 0x100258
#define func_00253260_2Slot 0x10025C
#define mcReadStartSlot 0x100260
#define mcReadStart ((s32 (*)(s32, s32, s32, s32))*(s32 *)mcReadStartSlot)
#define func_00253378_2Slot 0x100264
#define buMakeBackupFileImageSlot 0x100268
#define func_00253470_2Slot 0x10026C
#define mcMountSlot 0x100270
#define mcMount ((s32 (*)(s32, s32, s32))*(s32 *)mcMountSlot)
#define func_00253520_2Slot 0x100274
#define func_00253528_2Slot 0x100278
#define func_00253530_2Slot 0x10027C
#define func_00253538Slot 0x100280
#define func_00253538 ((s32 (*)(s32, char *, s32, s32, CardDate *, u32))*(s32 *)func_00253538Slot)
#define mcSaveStartSlot 0x100284
#define mcSaveStart ((s32 (*)(s32, s32, s32, s32, Stamp *, u32))*(s32 *)mcSaveStartSlot)
#define func_002544A8_2Slot 0x100288
#define mcSetCompleteCallbackSlot 0x10028C
#define mcSetCompleteCallback ((s32 (*)(s32 *))*(s32 *)mcSetCompleteCallbackSlot)
#define func_002544C0_2Slot 0x100290
#define func_002544C8_2Slot 0x100294
#define mcSetProgressCallbackSlot 0x100298
#define mcSetProgressCallback ((s32 (*)(s32 *))*(s32 *)mcSetProgressCallbackSlot)
#define func_002544E0_2Slot 0x10029C
#define mcStatSlot 0x1002A0
#define mcStat ((s32 (*)(s32))*(s32 *)mcStatSlot)
#define mcUnmountSlot 0x1002A4
#define mcUnmount ((s32 (*)(s32))*(s32 *)mcUnmountSlot)
#define func_00254C18_2Slot 0x1002A8
#define func_00254CD0_3Slot 0x1002AC
#define func_00254D88_2Slot 0x1002B0
#define func_00254D90_3Slot 0x1002B4
#define func_00254E40_3Slot 0x1002B8
#define func_00254E50_2Slot 0x1002BC
#define func_00254E58_2Slot 0x1002C0
#define func_00254E60_2Slot 0x1002C4
#define func_00254E68_2Slot 0x1002C8
#define func_00254E70_2Slot 0x1002CC
#define func_00254E78_2Slot 0x1002D0
#define func_00254E80_2Slot 0x1002D4
#define func_00254E88_2Slot 0x1002D8
#define func_00254E90Slot 0x1002DC
#define func_00254E98Slot 0x1002E0
#define gdFsExecServerSlot 0x1002E4
#define func_00254EA8_2Slot 0x1002E8
#define func_00254EB0Slot 0x1002EC
#define func_00254EB8_2Slot 0x1002F0
#define func_00254F50Slot 0x1002F4
#define func_00254F58Slot 0x1002F8
#define func_00254F60_2Slot 0x1002FC
#define gdFsChangeDirSlot 0x100300
#define gdFsChangeDir ((s32 (*)(char *))*(s32 *)gdFsChangeDirSlot)
#define func_00254D88_3Slot 0x100304
#define gdFsCloseSlot 0x100308
#define gdFsClose ((void (*)(s32))*(s32 *)gdFsCloseSlot)
#define gdFsCreateDirhnSlot 0x10030C
#define gdFsCreateDirhn ((s32 (*)(s32, s32))*(s32 *)gdFsCreateDirhnSlot)
#define func_00254E50_3Slot 0x100310
#define func_00254E58_3Slot 0x100314
#define func_00254E60_3Slot 0x100318
#define func_00254E68_3Slot 0x10031C
#define func_00254E70_3Slot 0x100320
#define func_00254E78_3Slot 0x100324
#define func_00254E80_3Slot 0x100328
#define gdFsEntryErrFuncSlot 0x10032C
#define gdFsEntryErrFunc ((void (*)(s32, s32))*(s32 *)gdFsEntryErrFuncSlot)
#define func_00254E90_2Slot 0x100330
#define func_00254E98_2Slot 0x100334
#define func_00254EA0_2Slot 0x100338
#define gdFsFinishSlot 0x10033C
#define gdFsFinish ((s32 (*)(void))*(s32 *)gdFsFinishSlot)
#define func_00254EB0_2Slot 0x100340
#define gdFsGetDrvStatSlot 0x100344
#define gdFsGetDrvStat ((s32 (*)(void))*(s32 *)gdFsGetDrvStatSlot)
#define func_00254F50_2Slot 0x100348
#define func_00254F58_2Slot 0x10034C
#define gdFsGetFileSctSizeSlot 0x100350
#define gdFsGetFileSctSize ((s32 (*)(s32, s32 *))*(s32 *)gdFsGetFileSctSizeSlot)
#define gdFsGetFileSizeSlot 0x100354
#define gdFsGetFileSize ((s32 (*)(s32, s32 *))*(s32 *)gdFsGetFileSizeSlot)
#define gdFsGetNumRdSlot 0x100358
#define gdFsGetNumRd ((s32 (*)(s32))*(s32 *)gdFsGetNumRdSlot)
#define gdFsGetStatSlot 0x10035C
#define gdFsGetStat ((s32 (*)(s32))*(s32 *)gdFsGetStatSlot)
#define gdFsGetSysHnSlot 0x100360
#define gdFsGetSysHn ((s32 (*)(void))*(s32 *)gdFsGetSysHnSlot)
#define func_00255090Slot 0x100364
#define gdFsGetTransStatSlot 0x100368
#define gdFsGetTransStat ((s32 (*)(s32))*(s32 *)gdFsGetTransStatSlot)
#define gdFsGetReadingFileSlot 0x10036C
#define gdFsGetReadingFile ((s32 (*)(void))*(s32 *)gdFsGetReadingFileSlot)
#define gdFsInitSlot 0x100370
#define func_00255230Slot 0x100374
#define func_00255238Slot 0x100378
#define gdFsLoadDirSlot 0x10037C
#define gdFsLoadDir ((void (*)(char *, void *))*(s32 *)gdFsLoadDirSlot)
#define func_00255328Slot 0x100380
#define gdFsOpenSlot 0x100384
#define gdFsOpen ((void (*)(void))*(s32 *)gdFsOpenSlot)
#define func_00255530Slot 0x100388
#define gdFsReadSlot 0x10038C
#define gdFsRead ((s32 (*)(s32, s32, s32))*(s32 *)gdFsReadSlot)
#define func_00255670Slot 0x100390
#define func_00255678Slot 0x100394
#define func_00255678 ((void (*)(s32))*(s32 *)func_00255678Slot)
#define gdFsReqDrvReadSlot 0x100398
#define gdFsReqRd32Slot 0x10039C
#define gdFsReqRd32 ((void (*)(s32, s32, s32))*(s32 *)gdFsReqRd32Slot)
#define gdFsSeekSlot 0x1003A0
#define gdFsSetDirSlot 0x1003A4
#define gdFsSetDir ((s32 (*)(s32))*(s32 *)gdFsSetDirSlot)
#define gdFsStopSlot 0x1003A8
#define func_00255868Slot 0x1003AC
#define func_00255870Slot 0x1003B0
#define njAddMatrixSlot 0x1003B4
#define njAddVector_2Slot 0x1003B8
#define func_00256C38_2Slot 0x1003BC
#define njAlphaModeSlot 0x1003C0
#define njBezierSplineSlot 0x1003C4
#define njCalcPoint_2Slot 0x1003C8
#define njCalcPointsSlot 0x1003CC
#define njCalcScreenSlot 0x1003D0
#define func_00256D48_2Slot 0x1003D4
#define njCalcTextureSizeSlot 0x1003D8
#define njCalcVector_2Slot 0x1003DC
#define njCalcVectorsSlot 0x1003E0
#define njCameraActionSlot 0x1003E4
#define njCameraMotionSlot 0x1003E8
#define njCardinalSplineSlot 0x1003EC
#define func_00257068_2Slot 0x1003F0
#define njChangeTextureMemorySizeSlot 0x1003F4
#define njClearMatrixSlot 0x1003F8
#define njClip2DSlot 0x1003FC
#define njAddMatrix_2Slot 0x100400
#define njAddVectorSlot 0x100404
#define njAdjustDisplaySlot 0x100408
#define njAdjustDisplay ((void (*)(s32, s32))*(s32 *)njAdjustDisplaySlot)
#define njAlphaMode_2Slot 0x10040C
#define njBezierSpline_2Slot 0x100410
#define njCalcPointSlot 0x100414
#define njCalcPoint ((void (*)(s32, f32 *, f32 *))*(s32 *)njCalcPointSlot)
#define njCalcPoints_2Slot 0x100418
#define njCalcScreen_2Slot 0x10041C
#define njCalcTextureSlot 0x100420
#define njCalcTexture ((s32 (*)(s32))*(s32 *)njCalcTextureSlot)
#define njCalcTextureSize_2Slot 0x100424
#define njCalcVectorSlot 0x100428
#define njCalcVector ((void (*)(s32, u8 *, f32 *))*(s32 *)njCalcVectorSlot)
#define njCalcVectors_2Slot 0x10042C
#define njCameraAction_2Slot 0x100430
#define njCameraMotion_2Slot 0x100434
#define njCardinalSpline_2Slot 0x100438
#define njChangeSystemSlot 0x10043C
#define njChangeSystem ((void (*)(s32, s32, s32))*(s32 *)njChangeSystemSlot)
#define njChangeTextureMemorySize_2Slot 0x100440
#define njClearMatrix_2Slot 0x100444
#define njClip2D_2Slot 0x100448
#define njClipZSlot 0x10044C
#define njCloseBinarySlot 0x100450
#define njCnkDrawModelSlot 0x100454
#define njCnkDrawMotionSlot 0x100458
#define njCnkDrawMotionLinkSlot 0x10045C
#define njCnkDrawObjectSlot 0x100460
#define njCnkDrawShapeMotionSlot 0x100464
#define njCnkDrawShapeMotionLinkSlot 0x100468
#define njCnkEasyDrawModelSlot 0x10046C
#define njCnkEasyDrawModel ((void (*)(void *))*(s32 *)njCnkEasyDrawModelSlot)
#define njCnkEasyDrawMotionSlot 0x100470
#define njCnkEasyDrawMotion ((void (*)(void *, s32, f32))*(s32 *)njCnkEasyDrawMotionSlot)
#define njCnkEasyDrawMotionLinkSlot 0x100474
#define njCnkEasyDrawObjectSlot 0x100478
#define njCnkEasyDrawObject ((void (*)(void *))*(s32 *)njCnkEasyDrawObjectSlot)
#define njCnkEasyDrawShapeMotionSlot 0x10047C
#define njCnkEasyDrawShapeMotion ((void (*)(void *, void *, void *, f32))*(s32 *)njCnkEasyDrawShapeMotionSlot)
#define njCnkEasyDrawShapeMotionLinkSlot 0x100480
#define njCnkEasyMultiDrawModelSlot 0x100484
#define njCnkEasyMultiDrawModel ((void (*)(void *))*(s32 *)njCnkEasyMultiDrawModelSlot)
#define njCnkEasyMultiDrawMotionSlot 0x100488
#define njCnkEasyMultiDrawMotion ((void (*)(void *, s32, f32))*(s32 *)njCnkEasyMultiDrawMotionSlot)
#define njCnkEasyMultiDrawMotionLinkSlot 0x10048C
#define njCnkEasyMultiDrawObjectSlot 0x100490
#define njCnkEasyMultiDrawObject ((s32 (*)(void *))*(s32 *)njCnkEasyMultiDrawObjectSlot)
#define njCnkEasyMultiDrawShapeMotionSlot 0x100494
#define njCnkEasyMultiDrawShapeMotion ((void (*)(void *, void *, void *, f32))*(s32 *)njCnkEasyMultiDrawShapeMotionSlot)
#define njCnkEasyMultiDrawShapeMotionLinkSlot 0x100498
#define func_00257398Slot 0x10049C
#define func_00257398 ((s32 (*)(void *, s32, s32))*(s32 *)func_00257398Slot)
#define njCnkModDrawModelSlot 0x1004A0
#define njCnkModDrawObjectSlot 0x1004A4
#define njCnkModDrawObject ((void (*)(void *))*(s32 *)njCnkModDrawObjectSlot)
#define njCnkMotionQuaternionSlot 0x1004A8
#define njCnkMotionRotateXYZSlot 0x1004AC
#define njCnkMotionRotateZXYSlot 0x1004B0
#define njCnkMotionScaleSlot 0x1004B4
#define njCnkMotionTransformSlot 0x1004B8
#define njCnkMotionTransformXYZSlot 0x1004BC
#define njCnkMotionTransformXYZ ((void (*)(s32, void *, s32))*(s32 *)njCnkMotionTransformXYZSlot)
#define njCnkMotionTransformZXYSlot 0x1004C0
#define njCnkMotionTranslateSlot 0x1004C4
#define njCnkPreLightModelSlot 0x1004C8
#define njCnkPreLightObjectSlot 0x1004CC
#define func_002574C8Slot 0x1004D0
#define func_002574C8 ((void (*)(f32, f32, f32))*(s32 *)func_002574C8Slot)
#define njCnkSetShapeMotionSlot 0x1004D4
#define njCnkSetEasyLightSlot 0x1004D8
#define njCnkSetEasyLight ((void (*)(f32, f32, f32))*(s32 *)njCnkSetEasyLightSlot)
#define njCnkSetEasyLightColorSlot 0x1004DC
#define njCnkSetEasyLightColor ((void (*)(f32, f32, f32))*(s32 *)njCnkSetEasyLightColorSlot)
#define njCnkSetEasyLightIntensitySlot 0x1004E0
#define njCnkSetEasyLightIntensity ((void (*)(f32, f32))*(s32 *)njCnkSetEasyLightIntensitySlot)
#define njCnkSetEasyMultiAmbientSlot 0x1004E4
#define njCnkSetEasyMultiAmbient ((void (*)(f32, f32, f32))*(s32 *)njCnkSetEasyMultiAmbientSlot)
#define njCnkSetEasyMultiLightSlot 0x1004E8
#define njCnkSetEasyMultiLight ((void (*)(s32))*(s32 *)njCnkSetEasyMultiLightSlot)
#define njCnkSetEasyMultiLightColorSlot 0x1004EC
#define njCnkSetEasyMultiLightColor ((void (*)(s32, f32, f32, f32))*(s32 *)njCnkSetEasyMultiLightColorSlot)
#define njCnkSetEasyMultiLightMatricesSlot 0x1004F0
#define njCnkSetEasyMultiLightMatrices ((void (*)(void))*(s32 *)njCnkSetEasyMultiLightMatricesSlot)
#define njCnkSetEasyMultiLightPointSlot 0x1004F4
#define njCnkSetEasyMultiLightPoint ((void (*)(s32, f32, f32, f32))*(s32 *)njCnkSetEasyMultiLightPointSlot)
#define njCnkSetEasyMultiLightRangeSlot 0x1004F8
#define njCnkSetEasyMultiLightRange ((void (*)(s32, f32, f32))*(s32 *)njCnkSetEasyMultiLightRangeSlot)
#define njCnkSetEasyMultiLightSwitchSlot 0x1004FC
#define njCnkSetEasyMultiLightSwitch ((void (*)(s32, s32))*(s32 *)njCnkSetEasyMultiLightSwitchSlot)
#define njCnkSetEasyMultiLightVectorSlot 0x100500
#define njCnkSetEasyMultiLightVector ((void (*)(f32, f32, f32))*(s32 *)njCnkSetEasyMultiLightVectorSlot)
#define func_002578D0Slot 0x100504
#define njCnkSetMotionCallbackSlot 0x100508
#define njCnkSetSimpleLightSlot 0x10050C
#define njCnkSetSimpleLight ((void (*)(f32, f32, f32))*(s32 *)njCnkSetSimpleLightSlot)
#define njCnkSetSimpleLightColorSlot 0x100510
#define njCnkSetSimpleLightColor ((void (*)(f32, f32, f32))*(s32 *)njCnkSetSimpleLightColorSlot)
#define njCnkSetSimpleLightIntensitySlot 0x100514
#define njCnkSetSimpleLightIntensity ((void (*)(f32, f32))*(s32 *)njCnkSetSimpleLightIntensitySlot)
#define njCnkSetSimpleMultiAmbientSlot 0x100518
#define njCnkSetSimpleMultiAmbient ((void (*)(f32, f32, f32))*(s32 *)njCnkSetSimpleMultiAmbientSlot)
#define njCnkSetSimpleMultiLightSlot 0x10051C
#define njCnkSetSimpleMultiLight ((void (*)(s32))*(s32 *)njCnkSetSimpleMultiLightSlot)
#define njCnkSetSimpleMultiLightColorSlot 0x100520
#define njCnkSetSimpleMultiLightColor ((void (*)(s32, f32, f32, f32))*(s32 *)njCnkSetSimpleMultiLightColorSlot)
#define njCnkSetSimpleMultiLightMatricesSlot 0x100524
#define njCnkSetSimpleMultiLightMatrices ((void (*)(void))*(s32 *)njCnkSetSimpleMultiLightMatricesSlot)
#define njCnkSetSimpleMultiLightPointSlot 0x100528
#define njCnkSetSimpleMultiLightPoint ((void (*)(s32, f32, f32, f32))*(s32 *)njCnkSetSimpleMultiLightPointSlot)
#define njCnkSetSimpleMultiLightRangeSlot 0x10052C
#define njCnkSetSimpleMultiLightRange ((void (*)(s32, f32, f32))*(s32 *)njCnkSetSimpleMultiLightRangeSlot)
#define njCnkSetSimpleMultiLightSwitchSlot 0x100530
#define njCnkSetSimpleMultiLightSwitch ((void (*)(s32, s32))*(s32 *)njCnkSetSimpleMultiLightSwitchSlot)
#define njCnkSetSimpleMultiLightVectorSlot 0x100534
#define njCnkSetSimpleMultiLightVector ((void (*)(f32, f32, f32))*(s32 *)njCnkSetSimpleMultiLightVectorSlot)
#define func_00257B88Slot 0x100538
#define njCnkSetUvScrollSlot 0x10053C
#define njCnkSimpleDrawModelSlot 0x100540
#define njCnkSimpleDrawMotionSlot 0x100544
#define njCnkSimpleDrawMotionLinkSlot 0x100548
#define njCnkSimpleDrawObjectSlot 0x10054C
#define njCnkSimpleDrawObject ((void (*)(void *))*(s32 *)njCnkSimpleDrawObjectSlot)
#define njCnkSimpleDrawShapeMotionSlot 0x100550
#define njCnkSimpleDrawShapeMotionLinkSlot 0x100554
#define njCnkSimpleMultiDrawModelSlot 0x100558
#define njCnkSimpleMultiDrawMotionSlot 0x10055C
#define njCnkSimpleMultiDrawMotionLinkSlot 0x100560
#define njCnkSimpleMultiDrawObjectSlot 0x100564
#define njCnkSimpleMultiDrawShapeMotionSlot 0x100568
#define njCnkSimpleMultiDrawShapeMotionLinkSlot 0x10056C
#define njCollisionCheckBBSlot 0x100570
#define njCollisionCheckBCSlot 0x100574
#define njCollisionCheckBSSlot 0x100578
#define njCollisionCheckCCSlot 0x10057C
#define njCollisionCheckSCSlot 0x100580
#define njCollisionCheckSSSlot 0x100584
#define njColorBlendingModeSlot 0x100588
#define njColorBlendingMode ((void (*)(s32, s32))*(s32 *)njColorBlendingModeSlot)
#define njColorClampModeSlot 0x10058C
#define njCombinationSlot 0x100590
#define njControl3DSlot 0x100594
#define njControl3D ((void (*)(s32))*(s32 *)njControl3DSlot)
#define njCosSlot 0x100598
#define njCos ((f32 (*)(s32))*(s32 *)njCosSlot)
#define njCosecSlot 0x10059C
#define njCotSlot 0x1005A0
#define njCreateLightSlot 0x1005A4
#define njCubicBezierSplineSlot 0x1005A8
#define njDeleteAllLightSlot 0x1005AC
#define njDeleteLightSlot 0x1005B0
#define njDetMatrixSlot 0x1005B4
#define njDistanceL2LSlot 0x1005B8
#define njDistanceL2PLSlot 0x1005BC
#define njDistanceP2LSlot 0x1005C0
#define njDistanceP2L ((f32 (*)(void *, void *, void *))*(s32 *)njDistanceP2LSlot)
#define njDistanceP2PSlot 0x1005C4
#define njDistanceP2P ((f32 (*)(void *, void *))*(s32 *)njDistanceP2PSlot)
#define njDistanceP2PLSlot 0x1005C8
#define njDistancePL2PLSlot 0x1005CC
#define njDrawCircle2DSlot 0x1005D0
#define njDrawLine2DSlot 0x1005D4
#define njDrawLine3DSlot 0x1005D8
#define njDrawLine3D ((void (*)(u8 *, s32, s32))*(s32 *)njDrawLine3DSlot)
#define njDrawPoint2DSlot 0x1005DC
#define njDrawPoint3DSlot 0x1005E0
#define njDrawPolygonSlot 0x1005E4
#define njDrawPolygon ((void (*)(void *, s32, s32))*(s32 *)njDrawPolygonSlot)
#define njDrawPolygon2DSlot 0x1005E8
#define njDrawPolygon2D ((void (*)(void *, s32, f32, u32))*(s32 *)njDrawPolygon2DSlot)
#define njDrawPolygon3DSlot 0x1005EC
#define njDrawPolygon3DExSlot 0x1005F0
#define njDrawPolygon3DExEndSlot 0x1005F4
#define njDrawPolygon3DExEnd ((void (*)(void))*(s32 *)njDrawPolygon3DExEndSlot)
#define njDrawPolygon3DExSetDataSlot 0x1005F8
#define njDrawPolygon3DExSetData ((void (*)(void *, s32))*(s32 *)njDrawPolygon3DExSetDataSlot)
#define njDrawPolygon3DExStartSlot 0x1005FC
#define njDrawPolygon3DExStart ((void (*)(s32))*(s32 *)njDrawPolygon3DExStartSlot)
#define njDrawQuadTextureSlot 0x100600
#define njDrawQuadTexture ((void (*)(void *, f32))*(s32 *)njDrawQuadTextureSlot)
#define njDrawQuadTextureExSlot 0x100604
#define njDrawQuadTextureEx ((void (*)(void *))*(s32 *)njDrawQuadTextureExSlot)
#define njDrawScrollSlot 0x100608
#define njDrawScroll ((void (*)(void *))*(s32 *)njDrawScrollSlot)
#define njDrawShapeMotionSlot 0x10060C
#define njDrawShapeMotionLinkSlot 0x100610
#define njDrawSprite2DSlot 0x100614
#define njDrawSprite2D ((void (*)(void *, s32, f32, u32))*(s32 *)njDrawSprite2DSlot)
#define njDrawSprite3DSlot 0x100618
#define njDrawSprite3D ((void (*)(void *, s32, s32))*(s32 *)njDrawSprite3DSlot)
#define njDrawTextureSlot 0x10061C
#define njDrawTexture ((void (*)(void *, s32, s32, s32))*(s32 *)njDrawTextureSlot)
#define njDrawTexture3DSlot 0x100620
#define njDrawTexture3D ((void (*)(void *, s32, s32))*(s32 *)njDrawTexture3DSlot)
#define njDrawTexture3DExEndSlot 0x100624
#define njDrawTexture3DExEnd ((void (*)(void))*(s32 *)njDrawTexture3DExEndSlot)
#define njDrawTexture3DExSetDataSlot 0x100628
#define njDrawTexture3DExSetData ((void (*)(void *, s32))*(s32 *)njDrawTexture3DExSetDataSlot)
#define njDrawTexture3DExStartSlot 0x10062C
#define njDrawTexture3DExStart ((void (*)(s32))*(s32 *)njDrawTexture3DExStartSlot)
#define njDrawTexture3DHSlot 0x100630
#define njDrawTexture3DHExEndSlot 0x100634
#define njDrawTexture3DHExSetDataSlot 0x100638
#define njDrawTexture3DHExStartSlot 0x10063C
#define thDrawPolygonByGbixSlot 0x100640
#define thDrawPolygonByGbix ((void (*)(void *, s32, s32, s32))*(s32 *)thDrawPolygonByGbixSlot)
#define njDrawTextureNumSlot 0x100644
#define njDrawTriangle2DSlot 0x100648
#define njDrawTriangle2D ((void (*)(void *, s32, f32, u32))*(s32 *)njDrawTriangle2DSlot)
#define njDrawTriangle3DSlot 0x10064C
#define njDrawTriangle3D ((void (*)(void *, s32, u32))*(s32 *)njDrawTriangle3DSlot)
#define thSetFadeAlphaSlot 0x100650
#define thSetFadeAlpha ((void (*)(f32))*(s32 *)thSetFadeAlphaSlot)
#define func_00258FB8Slot 0x100654
#define func_00258FB8 ((void (*)(void))*(s32 *)func_00258FB8Slot)
#define njExitSystemSlot 0x100658
#define njExitSystem ((void (*)(void))*(s32 *)njExitSystemSlot)
#define IpPanelUpdateSlot 0x10065C
#define IpPanelUpdate ((void (*)(void))*(s32 *)IpPanelUpdateSlot)
#define njFadeDisableSlot 0x100660
#define njFadeDisable ((void (*)(void))*(s32 *)njFadeDisableSlot)
#define njFadeEnableSlot 0x100664
#define njFadeEnable ((s32 (*)(s8))*(s32 *)njFadeEnableSlot)
#define njFlipFrameBufferSlot 0x100668
#define njFogDisableSlot 0x10066C
#define njFogDisable ((void (*)(void))*(s32 *)njFogDisableSlot)
#define njFogEnableSlot 0x100670
#define njFogEnable ((void (*)(void))*(s32 *)njFogEnableSlot)
#define njForwardCameraPositionSlot 0x100674
#define njFractionSlot 0x100678
#define njFraction ((f32 (*)(f32))*(s32 *)njFractionSlot)
#define njFrameBufferBmpSlot 0x10067C
#define njFreeSlot 0x100680
#define njGarbageTextureSlot 0x100684
#define njGarbageTexture ((void (*)(s32, s32))*(s32 *)njGarbageTextureSlot)
#define thFogDensityFromDepthSlot 0x100688
#define thFogDensityFromDepth ((s32 (*)(f32))*(s32 *)thFogDensityFromDepthSlot)
#define njGenerateFogTableSlot 0x10068C
#define njGenerateFogTable2Slot 0x100690
#define njGenerateFogTable3Slot 0x100694
#define njGenerateFogTable3 ((void (*)(s32 *, f32, f32))*(s32 *)njGenerateFogTable3Slot)
#define njGetActionSlot 0x100698
#define njGetCameraActionSlot 0x10069C
#define njGetCameraMotionSlot 0x1006A0
#define njGetCnkMotionQuaternionSlot 0x1006A4
#define njGetCnkMotionQuaternion ((void (*)(u8 *, s32))*(s32 *)njGetCnkMotionQuaternionSlot)
#define njGetCnkMotionRotateSlot 0x1006A8
#define njGetCnkMotionRotate ((void (*)(s32 *, s32))*(s32 *)njGetCnkMotionRotateSlot)
#define njGetCnkMotionScaleSlot 0x1006AC
#define njGetCnkMotionScale ((void (*)(s32 *, s32))*(s32 *)njGetCnkMotionScaleSlot)
#define njGetCnkMotionPositionSlot 0x1006B0
#define njGetCnkMotionPosition ((void (*)(s32 *, s32))*(s32 *)njGetCnkMotionPositionSlot)
#define njGetDrawMotionSlot 0x1006B4
#define njGetLightActionSlot 0x1006B8
#define njGetLightMotionSlot 0x1006BC
#define njGetMatrixSlot 0x1006C0
#define njGetMatrix ((void (*)(u8 *))*(s32 *)njGetMatrixSlot)
#define njGetMotionRotateSlot 0x1006C4
#define njGetMotionScaleSlot 0x1006C8
#define njGetMotionTranslateSlot 0x1006CC
#define njGetPaletteDataSlot 0x1006D0
#define njGetPaletteModeSlot 0x1006D4
#define njGetPeripheralSlot 0x1006D8
#define njGetPlaneNormalSlot 0x1006DC
#define njGetPlaneNormal2Slot 0x1006E0
#define njGetSystemAttrSlot 0x1006E4
#define sysPerfStatsGetSlot 0x1006E8
#define sysPerfStatsGet ((void (*)(void *))*(s32 *)sysPerfStatsGetSlot)
#define thTexSlotSetFormatSlot 0x1006EC
#define thTexSlotSetFormat ((s32 (*)(void *, void *))*(s32 *)thTexSlotSetFormatSlot)
#define njGetTextureLoadStatusSlot 0x1006F0
#define njGetTextureLoadStatus ((Status17FC98 * (*)(void))*(s32 *)njGetTextureLoadStatusSlot)
#define njGetTextureNumSlot 0x1006F4
#define njGetTextureNum ((s32 (*)(void))*(s32 *)njGetTextureNumSlot)
#define njGetTranslationSlot 0x1006F8
#define njHermiteSplineSlot 0x1006FC
#define func_002594B0Slot 0x100700
#define njInit3DSlot 0x100704
#define njInit3D ((void (*)(void *, s32))*(s32 *)njInit3DSlot)
#define njInitCacheTextureBufferSlot 0x100708
#define njInitCameraSlot 0x10070C
#define njInitCamera ((void (*)(void *))*(s32 *)njInitCameraSlot)
#define njInitMatrixSlot 0x100710
#define njInitMatrix ((void (*)(s32, s32, s32))*(s32 *)njInitMatrixSlot)
#define njInitPrintSlot 0x100714
#define njInitPrint ((void (*)(s32, s32, s32))*(s32 *)njInitPrintSlot)
#define njCnkSetMorphVerticesSlot 0x100718
#define njCnkSetMorphVertices ((void (*)(void *))*(s32 *)njCnkSetMorphVerticesSlot)
#define njInitSystemSlot 0x10071C
#define njInitTextureSlot 0x100720
#define njInitTexture ((void (*)(s32, s32))*(s32 *)njInitTextureSlot)
#define njInitTextureBufferSlot 0x100724
#define njInitTextureBuffer ((void (*)(void *, s32))*(s32 *)njInitTextureBufferSlot)
#define thSetTexAutoGbixSlot 0x100728
#define njInitVertexBufferSlot 0x10072C
#define njInitVertexBuffer ((void (*)(s32, s32, s32, s32, s32))*(s32 *)njInitVertexBufferSlot)
#define njInnerProductSlot 0x100730
#define njInnerProduct ((f32 (*)(f32 *, f32 *))*(s32 *)njInnerProductSlot)
#define njInvertMatrixSlot 0x100734
#define njInvertMatrix ((s32 (*)(u8 *))*(s32 *)njInvertMatrixSlot)
#define njInvertSqrtSlot 0x100738
#define njIsParalellL2LSlot 0x10073C
#define njIsParalellL2PLSlot 0x100740
#define njIsParalellPL2PLSlot 0x100744
#define njKochanekSplineSlot 0x100748
#define njLightActionSlot 0x10074C
#define njLightAllOffSlot 0x100750
#define njLightAllOnSlot 0x100754
#define njLightMotionSlot 0x100758
#define njLightOffSlot 0x10075C
#define njLightOnSlot 0x100760
#define njLinearSlot 0x100764
#define njLoadCacheTextureSlot 0x100768
#define njLoadCacheTextureNumSlot 0x10076C
#define njLoadCacheTextureNumGSlot 0x100770
#define njLoadPaletteFileSlot 0x100774
#define njLoadPvrHeaderSlot 0x100778
#define njLoadPvrHeader ((s32 *(*)(void *, u32 *, void *))*(s32 *)njLoadPvrHeaderSlot)
#define njLoadTextureSlot 0x10077C
#define njLoadTexture ((s32 (*)(void *))*(s32 *)njLoadTextureSlot)
#define thTexLoadIsDoneSlot 0x100780
#define thTexLoadIsDone ((s32 (*)(void))*(s32 *)thTexLoadIsDoneSlot)
#define njLoadTextureNumSlot 0x100784
#define njLoadTexturePartLowSlot 0x100788
#define njLoadTexturePartLow ((s32 (*)(void *, void *, s32, s32))*(s32 *)njLoadTexturePartLowSlot)
#define njLoadTexturePvmFileSlot 0x10078C
#define njLoadTexturePvmMemorySlot 0x100790
#define njLoadTextureReqSlot 0x100794
#define njLoadTextureReqStopSlot 0x100798
#define njLoadTextureYUV420NumSlot 0x10079C
#define njLoadTextureYUV420NumGSlot 0x1007A0
#define njMallocSlot 0x1007A4
#define njMemCopySlot 0x1007A8
#define njMemCopy ((void (*)(void *, void *, s32))*(s32 *)njMemCopySlot)
#define njMemCopy16Slot 0x1007AC
#define njMemCopy2Slot 0x1007B0
#define njMemCopy2 ((s32 (*)(s32, s32, s32))*(s32 *)njMemCopy2Slot)
#define njMemCopy32Slot 0x1007B4
#define njMemCopy32 ((void (*)(void *, void *, s32))*(s32 *)njMemCopy32Slot)
#define njMemCopy4Slot 0x1007B8
#define njMemCopy4 ((s32 (*)(s32, s32, s32))*(s32 *)njMemCopy4Slot)
#define njMemCopy8Slot 0x1007BC
#define njMemCopySQSlot 0x1007C0
#define njMemCopySQ ((s32 (*)(void *, void *, s32))*(s32 *)njMemCopySQSlot)
#define njMipmapAdjustSlot 0x1007C4
#define njMirrorSlot 0x1007C8
#define njMotionRotateXYZSlot 0x1007CC
#define njMotionRotateZXYSlot 0x1007D0
#define njMotionScaleSlot 0x1007D4
#define njMotionTransformSlot 0x1007D8
#define njMotionTransformZXYSlot 0x1007DC
#define njMotionTranslateSlot 0x1007E0
#define njMultiLightMatrixSlot 0x1007E4
#define njMultiMatrixSlot 0x1007E8
#define njMultiMatrix ((void (*)(s32, f32 *))*(s32 *)njMultiMatrixSlot)
#define njOpenBinarySlot 0x1007EC
#define njOuterProductSlot 0x1007F0
#define njOverhauserSplineSlot 0x1007F4
#define njPitchCameraInterestSlot 0x1007F8
#define njPointCameraInterestSlot 0x1007FC
#define njPointCameraInterest ((void (*)(void *, f32, f32, f32))*(s32 *)njPointCameraInterestSlot)
#define njPolygonCullingSlot 0x100800
#define njPolygonCullingSizeSlot 0x100804
#define njPopMatrixSlot 0x100808
#define njPopMatrixExSlot 0x10080C
#define njPopMatrixEx ((s32 (*)(void))*(s32 *)njPopMatrixExSlot)
#define njPrintSlot 0x100810
#define njPrint ((void (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define njPrintBSlot 0x100814
#define njPrintB ((void (*)(s32, u32, s32))*(s32 *)njPrintBSlot)
#define njPrintCSlot 0x100818
#define njPrintC ((void (*)(s32, const char *))*(s32 *)njPrintCSlot)
#define njPrintColorSlot 0x10081C
#define njPrintColor ((void (*)(u32))*(s32 *)njPrintColorSlot)
#define njPrintDSlot 0x100820
#define njPrintD ((void (*)(s32, s32, s32))*(s32 *)njPrintDSlot)
#define njPrintFSlot 0x100824
#define njPrintHSlot 0x100828
#define njPrintH ((void (*)(s32, u32, s32))*(s32 *)njPrintHSlot)
#define njPrintPeripheralInfoSlot 0x10082C
#define njPrintSizeSlot 0x100830
#define njPrintSize ((void (*)(u16))*(s32 *)njPrintSizeSlot)
#define njProjectSlot 0x100834
#define njProject2Slot 0x100838
#define njProjectScreenSlot 0x10083C
#define njProjectScreen ((void (*)(s32, void *, f32 *))*(s32 *)njProjectScreenSlot)
#define njPtclDrawModelSlot 0x100840
#define njPtclDrawMotionSlot 0x100844
#define njPtclDrawObjectSlot 0x100848
#define njPtclDrawPolygonSlot 0x10084C
#define njPtclDrawPolygon2Slot 0x100850
#define njPtclDrawShapeMotionSlot 0x100854
#define njPtclDrawSpriteSlot 0x100858
#define njPtclPolygonEndSlot 0x10085C
#define njPtclPolygonStartSlot 0x100860
#define njPtclSpriteEndSlot 0x100864
#define njPtclSpriteStartSlot 0x100868
#define njPtclStripSlot 0x10086C
#define njPtclStripEndSlot 0x100870
#define njPtclStripStartSlot 0x100874
#define njPushMatrixSlot 0x100878
#define njPushMatrixExSlot 0x10087C
#define njPushMatrixEx ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)
#define njQuadTextureEndSlot 0x100880
#define njQuadTextureEnd ((void (*)(void))*(s32 *)njQuadTextureEndSlot)
#define njQuadTextureStartSlot 0x100884
#define njQuadTextureStart ((void (*)(s32))*(s32 *)njQuadTextureStartSlot)
#define njQuaternionSlot 0x100888
#define njQuaternion ((void (*)(u8 *))*(s32 *)njQuaternionSlot)
#define njReadBinarySlot 0x10088C
#define njReadRectangleTexturePartNumSlot 0x100890
#define func_0025B5D8Slot 0x100894
#define njReadTextureNumSlot 0x100898
#define njReadTextureNumGSlot 0x10089C
#define njReleaseCacheTextureAllSlot 0x1008A0
#define njReleaseCacheTextureNumSlot 0x1008A4
#define njReleaseCacheTextureNumGSlot 0x1008A8
#define njReleaseTextureSlot 0x1008AC
#define njReleaseTexture ((s32 (*)(void *))*(s32 *)njReleaseTextureSlot)
#define njReleaseTextureAllSlot 0x1008B0
#define njReleaseTextureAll ((void (*)(void))*(s32 *)njReleaseTextureAllSlot)
#define njReleaseTextureNumSlot 0x1008B4
#define njReleaseTextureNum ((s32 (*)(void *))*(s32 *)njReleaseTextureNumSlot)
#define njReleaseTextureListNumSlot 0x1008B8
#define njReleaseTextureNumGSlot 0x1008BC
#define njReleaseTextureNumG ((void (*)(void))*(s32 *)njReleaseTextureNumGSlot)
#define njReLoadRectangleTexturePartNumSlot 0x1008C0
#define njReLoadRectangleTexturePartNum ((void (*)(s32, void *, s32, void *))*(s32 *)njReLoadRectangleTexturePartNumSlot)
#define func_0025B508Slot 0x1008C4
#define njReLoadTextureNumSlot 0x1008C8
#define njReLoadTextureNum ((s32 (*)())*(s32 *)njReLoadTextureNumSlot)
#define njReLoadTextureNumGSlot 0x1008CC
#define njReLoadTexturePartNumSlot 0x1008D0
#define njReLoadTexturePartNumGSlot 0x1008D4
#define njReLoadVQCodebookNumSlot 0x1008D8
#define njReLoadVQCodebookNumGSlot 0x1008DC
#define njRenderStartSlot 0x1008E0
#define njRenderTextureNumSlot 0x1008E4
#define njRenderTextureNum ((void (*)(s32))*(s32 *)njRenderTextureNumSlot)
#define func_0025B770Slot 0x1008E8
#define njResMatrixSlot 0x1008EC
#define njRollCameraInterestSlot 0x1008F0
#define njRollCameraInterest ((void (*)(void *, s32))*(s32 *)njRollCameraInterestSlot)
#define njRotateSlot 0x1008F4
#define njRotateCameraPositionXSlot 0x1008F8
#define njRotateCameraPositionX ((void (*)(void *, s32))*(s32 *)njRotateCameraPositionXSlot)
#define njRotateCameraPositionXYZSlot 0x1008FC
#define njRotateCameraPositionYSlot 0x100900
#define njRotateCameraPositionY ((void (*)(void *, s32))*(s32 *)njRotateCameraPositionYSlot)
#define njRotateCameraPositionZSlot 0x100904
#define njRotateExSlot 0x100908
#define njRotateLightXSlot 0x10090C
#define njRotateLightXYZSlot 0x100910
#define njRotateLightYSlot 0x100914
#define njRotateLightZSlot 0x100918
#define njRotateXSlot 0x10091C
#define njRotateX ((void (*)(s32, s32))*(s32 *)njRotateXSlot)
#define njRotateXYZSlot 0x100920
#define njRotateXYZ ((void (*)(s32, s32, s32, s32))*(s32 *)njRotateXYZSlot)
#define njRotateYSlot 0x100924
#define njRotateY ((void (*)(s32, s32))*(s32 *)njRotateYSlot)
#define njRotateZSlot 0x100928
#define njRotateZXYSlot 0x10092C
#define njRoundOffSlot 0x100930
#define njRoundOff ((f32 (*)(f32))*(s32 *)njRoundOffSlot)
#define njRoundUpSlot 0x100934
#define njScaleSlot 0x100938
#define njScale ((void (*)(s32, f32, f32, f32))*(s32 *)njScaleSlot)
#define njScaleVSlot 0x10093C
#define njScaleV ((void (*)(f32 *))*(s32 *)njScaleVSlot)
#define njScaleExSlot 0x100940
#define njScalorSlot 0x100944
#define njScalor2Slot 0x100948
#define njSecSlot 0x10094C
#define njSetAspectSlot 0x100950
#define njSetAspect ((void (*)(f32, f32))*(s32 *)njSetAspectSlot)
#define njSetBackColorSlot 0x100954
#define njSetBackColor ((void (*)(s32, s32, s32))*(s32 *)njSetBackColorSlot)
#define njSetBorderColorSlot 0x100958
#define njSetBorderColor ((void (*)(s32))*(s32 *)njSetBorderColorSlot)
#define njSetCameraSlot 0x10095C
#define njSetCamera ((void (*)(void *))*(s32 *)njSetCameraSlot)
#define njSetCameraAngleSlot 0x100960
#define njSetCameraAngle ((void (*)(void *, s32))*(s32 *)njSetCameraAngleSlot)
#define njSetCameraDepthSlot 0x100964
#define njSetCameraDepth ((void (*)(void *, f32, f32))*(s32 *)njSetCameraDepthSlot)
#define CamFollowRequestSlot 0x100968
#define CamFollowRequest ((void (*)(s32))*(s32 *)CamFollowRequestSlot)
#define njSetCnkBlendModeSlot 0x10096C
#define njSetCnkMotionSlot 0x100970
#define njSetCnkMotion ((void (*)(void *, f32))*(s32 *)njSetCnkMotionSlot)
#define njCnkNextMotionNodeSlot 0x100974
#define njCnkNextMotionNode ((void (*)(void))*(s32 *)njCnkNextMotionNodeSlot)
#define njSetColorClampSlot 0x100978
#define njSetConstantAttrSlot 0x10097C
#define njSetConstantAttr ((void (*)(u32, s32))*(s32 *)njSetConstantAttrSlot)
#define njSetConstantMaterialSlot 0x100980
#define njSetConstantMaterial ((void (*)(f32 *))*(s32 *)njSetConstantMaterialSlot)
#define njSetCurrentMotionSlot 0x100984
#define njSetDepthQueueSlot 0x100988
#define njSetEasyLightSlot 0x10098C
#define njSetEasyLightColorSlot 0x100990
#define njSetEasyLightIntensitySlot 0x100994
#define njSetEORCallBackFunctionSlot 0x100998
#define thSetDrawFrameCallbackSlot 0x10099C
#define thSetDrawFrameCallback ((void (*)(s32))*(s32 *)thSetDrawFrameCallbackSlot)
#define thSetFadeColorSlot 0x1009A0
#define thSetFadeColor ((s32 (*)(s32))*(s32 *)thSetFadeColorSlot)
#define njSetFogColorSlot 0x1009A4
#define njSetFogColor ((void (*)(s32))*(s32 *)njSetFogColorSlot)
#define njSetFogDensitySlot 0x1009A8
#define njSetFogDensity ((void (*)(s32))*(s32 *)njSetFogDensitySlot)
#define njSetFogTableSlot 0x1009AC
#define njSetFogTable ((void (*)(s32 *))*(s32 *)njSetFogTableSlot)
#define njSetLightSlot 0x1009B0
#define njSetLightAlphaSlot 0x1009B4
#define njSetLightAngleSlot 0x1009B8
#define njSetLightColorSlot 0x1009BC
#define njSetLightDirectionSlot 0x1009C0
#define njSetLightIntensitySlot 0x1009C4
#define njSetLightLocationSlot 0x1009C8
#define njSetLightRangeSlot 0x1009CC
#define njSetMatrixSlot 0x1009D0
#define njSetMatrix ((void (*)(u8 *, u8 *))*(s32 *)njSetMatrixSlot)
#define njSetMotionCallbackSlot 0x1009D4
#define njSetNextMotionNodeSlot 0x1009D8
#define njSetPaletteBankNumSlot 0x1009DC
#define njSetPaletteBankNumGSlot 0x1009E0
#define njSetPaletteBankNumG ((void (*)(u32, s32))*(s32 *)njSetPaletteBankNumGSlot)
#define njSetPaletteDataSlot 0x1009E4
#define njSetPaletteData ((s32 (*)(s32, s32, void *))*(s32 *)njSetPaletteDataSlot)
#define njSetPaletteModeSlot 0x1009E8
#define njSetPaletteMode ((void (*)(s32))*(s32 *)njSetPaletteModeSlot)
#define func_0025D020Slot 0x1009EC
#define func_0025D020 ((void (*)(s32))*(s32 *)func_0025D020Slot)
#define njSetPvmTextureListSlot 0x1009F0
#define njSetQuadTextureSlot 0x1009F4
#define njSetQuadTexture ((void (*)(s32, u32))*(s32 *)njSetQuadTextureSlot)
#define njSetQuadTextureColorSlot 0x1009F8
#define njSetQuadTextureColor ((void (*)(u32))*(s32 *)njSetQuadTextureColorSlot)
#define njSetQuadTextureGSlot 0x1009FC
#define func_0025D158Slot 0x100A00
#define njSetScreenSlot 0x100A04
#define njSetScreen ((void (*)(void *))*(s32 *)njSetScreenSlot)
#define njSetScreenDistSlot 0x100A08
#define njSetScreenDist ((void (*)(f32))*(s32 *)njSetScreenDistSlot)
#define njSetSizeYUV420Slot 0x100A0C
#define njSetSystemAttrSlot 0x100A10
#define njSetTextureSlot 0x100A14
#define njSetTexture ((s32 (*)(void *))*(s32 *)njSetTextureSlot)
#define njSetTextureInfoSlot 0x100A18
#define njSetTextureInfo ((void (*)(void *, void *, s32, s32, s32))*(s32 *)njSetTextureInfoSlot)
#define func_0025D260Slot 0x100A1C
#define njSetTextureNameSlot 0x100A20
#define njSetTextureName ((void (*)(void *, void *, s32, s32))*(s32 *)njSetTextureNameSlot)
#define njSetTextureNumSlot 0x100A24
#define njSetTextureNum ((s32 (*)(s32))*(s32 *)njSetTextureNumSlot)
#define njSetTextureNumGSlot 0x100A28
#define njSetTextureNumG ((void (*)(s32))*(s32 *)njSetTextureNumGSlot)
#define func_0025D3F8Slot 0x100A2C
#define func_0025D3F8 ((void (*)(void *))*(s32 *)func_0025D3F8Slot)
#define njSetTexturePathSlot 0x100A30
#define njSetUserLightSlot 0x100A34
#define njSetVertexBufferSlot 0x100A38
#define njSetVSyncFunctionSlot 0x100A3C
#define njSetVSyncFunction ((void (*)(s32))*(s32 *)njSetVSyncFunctionSlot)
#define njSetWaitVsyncCountSlot 0x100A40
#define njSinSlot 0x100A44
#define njSin ((f32 (*)(s32))*(s32 *)njSinSlot)
#define njSpecularModeSlot 0x100A48
#define njSqrtSlot 0x100A4C
#define njSqrt ((f32 (*)(f32))*(s32 *)njSqrtSlot)
#define njStopDisplaySlot 0x100A50
#define njStopDisplay ((void (*)(void))*(s32 *)njStopDisplaySlot)
#define njSubMatrixSlot 0x100A54
#define njSubVectorSlot 0x100A58
#define njSuperSampleModeSlot 0x100A5C
#define njTanSlot 0x100A60
#define njTan ((f32 (*)(s32))*(s32 *)njTanSlot)
#define njTextureClampSlot 0x100A64
#define njTextureClamp ((void (*)(s32))*(s32 *)njTextureClampSlot)
#define njTextureFilterModeSlot 0x100A68
#define njTextureFilterMode ((void (*)(s32))*(s32 *)njTextureFilterModeSlot)
#define njTextureFlipSlot 0x100A6C
#define njTextureShadingModeSlot 0x100A70
#define njTranslateSlot 0x100A74
#define njTranslate ((void (*)(s32, f32, f32, f32))*(s32 *)njTranslateSlot)
#define njTranslateCameraPositionSlot 0x100A78
#define njTranslateCameraPosition ((void (*)(void *, f32, f32, f32))*(s32 *)njTranslateCameraPositionSlot)
#define njTranslateVSlot 0x100A7C
#define njTranslateLightSlot 0x100A80
#define njTranslateLightVSlot 0x100A84
#define njTranslateExSlot 0x100A88
#define njTranslateEx ((void (*)(s32, void *))*(s32 *)njTranslateExSlot)
#define njTransposeMatrixSlot 0x100A8C
#define njTwiddledTextureSlot 0x100A90
#define njUnitLightMatrixSlot 0x100A94
#define njUnitMatrixSlot 0x100A98
#define njUnitMatrix ((void (*)(s32))*(s32 *)njUnitMatrixSlot)
#define njUnitRotPortionSlot 0x100A9C
#define njUnitTransPortionSlot 0x100AA0
#define njUnitVectorSlot 0x100AA4
#define njUnitVector ((void (*)(void *))*(s32 *)njUnitVectorSlot)
#define njUserClippingSlot 0x100AA8
#define njVersionSlot 0x100AAC
#define njWaitVSyncSlot 0x100AB0
#define njWaitVSync ((void (*)(void))*(s32 *)njWaitVSyncSlot)
#define njYawCameraInterestSlot 0x100AB4
#define thSetPolygonSortEnabledSlot 0x100AB8
#define thDrawQuadTextureProjectedSlot 0x100ABC
#define func_0025E170Slot 0x100AC0
#define func_0025E178Slot 0x100AC4
#define func_0025E180Slot 0x100AC8
#define func_0025E188Slot 0x100ACC
#define func_0025E190Slot 0x100AD0
#define func_0025E198Slot 0x100AD4
#define func_0025E1A0Slot 0x100AD8
#define func_0025E1A8Slot 0x100ADC
#define func_0025E1B0Slot 0x100AE0
#define func_0025E1B8Slot 0x100AE4
#define func_0025E1C0Slot 0x100AE8
#define func_0025E1C8Slot 0x100AEC
#define func_0025E1D0Slot 0x100AF0
#define func_0025E1D8Slot 0x100AF4
#define func_0025E1E0Slot 0x100AF8
#define func_0025E1E8Slot 0x100AFC
#define func_0025E1F0Slot 0x100B00
#define func_0025E1F8_2Slot 0x100B04
#define func_0025E200Slot 0x100B08
#define func_0025E208Slot 0x100B0C
#define func_0025E210Slot 0x100B10
#define func_0025E218Slot 0x100B14
#define func_0025E220Slot 0x100B18
#define func_0025E228Slot 0x100B1C
#define func_0025E230Slot 0x100B20
#define func_0025E238Slot 0x100B24
#define func_0025E240Slot 0x100B28
#define func_0025E248Slot 0x100B2C
#define func_0025E250Slot 0x100B30
#define func_0025E258Slot 0x100B34
#define func_0025E260Slot 0x100B38
#define func_0025E268Slot 0x100B3C
#define func_0025E270_2Slot 0x100B40
#define func_0025E278Slot 0x100B44
#define func_0025E280Slot 0x100B48
#define func_0025E288Slot 0x100B4C
#define func_0025E290Slot 0x100B50
#define func_0025E298Slot 0x100B54
#define func_0025E2A0_2Slot 0x100B58
#define func_0025E2A8Slot 0x100B5C
#define func_0025E2B0Slot 0x100B60
#define func_0025E2B8Slot 0x100B64
#define func_0025E2C0Slot 0x100B68
#define func_0025E2C8Slot 0x100B6C
#define func_0025E2D0Slot 0x100B70
#define func_0025E2D8Slot 0x100B74
#define func_0025E2E0Slot 0x100B78
#define func_0025E2E8Slot 0x100B7C
#define func_0025E2F0Slot 0x100B80
#define func_0025E2F8Slot 0x100B84
#define func_0025E300Slot 0x100B88
#define func_0025E308Slot 0x100B8C
#define func_0025E310Slot 0x100B90
#define func_0025E318Slot 0x100B94
#define func_0025E320Slot 0x100B98
#define func_0025E328Slot 0x100B9C
#define func_0025E330Slot 0x100BA0
#define func_0025E338Slot 0x100BA4
#define func_0025E340Slot 0x100BA8
#define func_002564C8Slot 0x100BAC
#define func_002564D0Slot 0x100BB0
#define func_002564D8Slot 0x100BB4
#define func_002564E0Slot 0x100BB8
#define func_002564E8Slot 0x100BBC
#define func_002564F0Slot 0x100BC0
#define func_002564F8Slot 0x100BC4
#define movCreateSlot 0x100BC8
#define func_00256750Slot 0x100BCC
#define func_00256758_2Slot 0x100BD0
#define func_00256778Slot 0x100BD4
#define func_00256810_2Slot 0x100BD8
#define func_00256900Slot 0x100BDC
#define func_00256908Slot 0x100BE0
#define func_00256910_2Slot 0x100BE4
#define func_00256958Slot 0x100BE8
#define func_00256960Slot 0x100BEC
#define func_00256968Slot 0x100BF0
#define func_00256970Slot 0x100BF4
#define func_00256978Slot 0x100BF8
#define func_00256980Slot 0x100BFC
#define func_00256988Slot 0x100C00
#define func_00256990Slot 0x100C04
#define func_00256998Slot 0x100C08
#define func_002569A0Slot 0x100C0C
#define func_002569A8Slot 0x100C10
#define func_002569B0Slot 0x100C14
#define func_002569B8Slot 0x100C18
#define func_002569C0Slot 0x100C1C
#define func_002569C8Slot 0x100C20
#define func_002569D0Slot 0x100C24
#define func_002569D8Slot 0x100C28
#define func_002569E0Slot 0x100C2C
#define func_002569E8Slot 0x100C30
#define func_002569F0Slot 0x100C34
#define func_002569F8Slot 0x100C38
#define movIsVisibleSlot 0x100C3C
#define func_00256A10Slot 0x100C40
#define func_00256A18Slot 0x100C44
#define movPlayerInitSlot 0x100C48
#define func_00256A50Slot 0x100C4C
#define movResetSlot 0x100C50
#define func_00256A70Slot 0x100C54
#define func_00256A78_2Slot 0x100C58
#define func_00256A80Slot 0x100C5C
#define func_00256A88Slot 0x100C60
#define func_00256A90_2Slot 0x100C64
#define func_00256AB8_2Slot 0x100C68
#define func_00256AE8_2Slot 0x100C6C
#define func_00256AF8Slot 0x100C70
#define func_00256B00_2Slot 0x100C74
#define func_00256B08_2Slot 0x100C78
#define func_00256B10_2Slot 0x100C7C
#define func_00256B20Slot 0x100C80
#define func_00256B28Slot 0x100C84
#define func_00256B30Slot 0x100C88
#define func_00256B38_2Slot 0x100C8C
#define movSetVertexColorScaleSlot 0x100C90
#define func_00256B98Slot 0x100C94
#define func_00256BA0Slot 0x100C98
#define func_00256BA8Slot 0x100C9C
#define func_00256BB0_2Slot 0x100CA0
#define func_00256BB8_2Slot 0x100CA4
#define pdExecServerSlot 0x100CA8
#define func_0025EAB0Slot 0x100CAC
#define func_0025EAB8_2Slot 0x100CB0
#define func_0025EAC0Slot 0x100CB4
#define func_0025EAC8Slot 0x100CB8
#define func_0025EAD0_2Slot 0x100CBC
#define func_0025EB38Slot 0x100CC0
#define func_0025EB40Slot 0x100CC4
#define func_0025EB48Slot 0x100CC8
#define func_0025EB50Slot 0x100CCC
#define func_0025EB58Slot 0x100CD0
#define func_0025EB60Slot 0x100CD4
#define func_0025EB68Slot 0x100CD8
#define func_0025EB70Slot 0x100CDC
#define func_0025EB78Slot 0x100CE0
#define func_0025EB80Slot 0x100CE4
#define func_0025EB88Slot 0x100CE8
#define func_0025EB90Slot 0x100CEC
#define pdInitPeripheralSlot 0x100CF0
#define func_0025EC90Slot 0x100CF4
#define func_0025EC98Slot 0x100CF8
#define func_0025ECA0Slot 0x100CFC
#define func_0025ECA8Slot 0x100D00
#define func_0025ECB0Slot 0x100D04
#define func_0025ECB8Slot 0x100D08
#define func_0025ECC0Slot 0x100D0C
#define func_0025ECC8Slot 0x100D10
#define func_0025ECD0Slot 0x100D14
#define func_0025ECD8Slot 0x100D18
#define func_0025ECE0Slot 0x100D1C
#define func_0025ECE8Slot 0x100D20
#define func_0025ECF0Slot 0x100D24
#define func_0025ECF8_2Slot 0x100D28
#define func_0025ED00Slot 0x100D2C
#define func_0025ED08Slot 0x100D30
#define func_0025ED10Slot 0x100D34
#define func_0025ED18Slot 0x100D38
#define func_0025ED20Slot 0x100D3C
#define func_0025ED28Slot 0x100D40
#define func_0025ED30Slot 0x100D44
#define func_0025ED38Slot 0x100D48
#define func_0025ED40Slot 0x100D4C
#define func_0025ED48Slot 0x100D50
#define func_0025ED50Slot 0x100D54
#define func_0025ED58Slot 0x100D58
#define func_0025ED60Slot 0x100D5C
#define pdVmsLcdIsReadySlot 0x100D60
#define func_0025ED70Slot 0x100D64
#define pdVmsLcdWriteSlot 0x100D68
#define abs_2Slot 0x100D6C
#define acosf_2Slot 0x100D70
#define asinf_2Slot 0x100D74
#define atan2f_2Slot 0x100D78
#define atanf_2Slot 0x100D7C
#define atofSlot 0x100D80
#define atoiSlot 0x100D84
#define atolSlot 0x100D88
#define bsearchSlot 0x100D8C
#define callocSlot 0x100D90
#define ceilfSlot 0x100D94
#define cosf_2Slot 0x100D98
#define coshfSlot 0x100D9C
#define divSlot 0x100DA0
#define expfSlot 0x100DA4
#define floorf_2Slot 0x100DA8
#define fmodfSlot 0x100DAC
#define func_0029A410Slot 0x100DB0
#define frexpfSlot 0x100DB4
#define labsSlot 0x100DB8
#define ldexpfSlot 0x100DBC
#define ldivSlot 0x100DC0
#define log10fSlot 0x100DC4
#define logf_2Slot 0x100DC8
#define mallocSlot 0x100DCC
#define modffSlot 0x100DD0
#define powf_2Slot 0x100DD4
#define qsortSlot 0x100DD8
#define syRand_2Slot 0x100DDC
#define reallocSlot 0x100DE0
#define sinf_2Slot 0x100DE4
#define sinhfSlot 0x100DE8
#define srandSlot 0x100DEC
#define strtodSlot 0x100DF0
#define strtolSlot 0x100DF4
#define tanfSlot 0x100DF8
#define tanhfSlot 0x100DFC
#define sqrtf_2Slot 0x100E00
#define sprintf_2Slot 0x100E04
#define memset_2Slot 0x100E08
#define memcpy_2Slot 0x100E0C
#define toupper_2Slot 0x100E10
#define func_0029C1D0_2Slot 0x100E14
#define strcpy_2Slot 0x100E18
#define strncmp_2Slot 0x100E1C
#define strncpy_2Slot 0x100E20
#define strncat_2Slot 0x100E24
#define isdigit_2Slot 0x100E28
#define func_0029A2F8_2Slot 0x100E2C
#define isxdigit_2Slot 0x100E30
#define strcmpSlot 0x100E34
#define func_0025FB98_2Slot 0x100E38
#define func_0025EE10Slot 0x100E3C
#define func_0025EE18Slot 0x100E40
#define func_0025EE20_2Slot 0x100E44
#define sysBiosFontLockSlot 0x100E48
#define sysBiosFontUnlockSlot 0x100E4C
#define sysBiosFontGetDataSlot 0x100E50
#define sysBiosFontGetCharOffsetSlot 0x100E54
#define sysBiosFontGetCharSizeSlot 0x100E58
#define func_0025EE68Slot 0x100E5C
#define func_0025EE70Slot 0x100E60
#define func_0025EE78Slot 0x100E64
#define func_0025EE80Slot 0x100E68
#define func_0025EE88Slot 0x100E6C
#define syCacheInvalidateDataSlot 0x100E70
#define func_0025EE98Slot 0x100E74
#define func_0025EEA0Slot 0x100E78
#define syCacheWriteBackRangeSlot 0x100E7C
#define syCacheFlushRangeSlot 0x100E80
#define func_0025EEF0Slot 0x100E84
#define func_0025EEF8Slot 0x100E88
#define func_0025EF00Slot 0x100E8C
#define func_0025EF08Slot 0x100E90
#define syCallocSlot 0x100E94
#define func_0025EF30_2Slot 0x100E98
#define func_0025EF38Slot 0x100E9C
#define syCblCheckCableSlot 0x100EA0
#define func_0025EF48_2Slot 0x100EA4
#define func_0025EF50Slot 0x100EA8
#define func_0025EF58Slot 0x100EAC
#define func_0025EF60Slot 0x100EB0
#define func_0025EF68Slot 0x100EB4
#define func_0025EF70Slot 0x100EB8
#define func_0025EF78_2Slot 0x100EBC
#define func_0025EF90_2Slot 0x100EC0
#define func_0025EFA0_2Slot 0x100EC4
#define func_0025EFE8Slot 0x100EC8
#define func_0025EFF0Slot 0x100ECC
#define func_0025EFF8Slot 0x100ED0
#define memFree_2Slot 0x100ED4
#define func_0025F078_2Slot 0x100ED8
#define syHwInitSlot 0x100EDC
#define syHwInit2Slot 0x100EE0
#define memAlloc_2Slot 0x100EE4
#define func_0025F280Slot 0x100EE8
#define func_0025F288_2Slot 0x100EEC
#define syMallocInitSlot 0x100EF0
#define func_0025F2C8_2Slot 0x100EF4
#define syReallocSlot 0x100EF8
#define func_0025F2F0Slot 0x100EFC
#define func_0025F2F8Slot 0x100F00
#define func_0025F300_2Slot 0x100F04
#define syRtcReadClockSlot 0x100F08
#define func_0025F458_2Slot 0x100F0C
#define func_0025F480_2Slot 0x100F10
#define func_0025F508Slot 0x100F14
#define syRtcInitSlot 0x100F18
#define func_0025F518Slot 0x100F1C
#define func_0025F520Slot 0x100F20
#define func_0025F528Slot 0x100F24
#define func_0025F530Slot 0x100F28
#define func_0025F538Slot 0x100F2C
#define func_0025F540Slot 0x100F30
#define func_0025F548_2Slot 0x100F34
#define func_0025F5A0_2Slot 0x100F38
#define func_0025F5A8Slot 0x100F3C
#define func_0025F5B0Slot 0x100F40
#define func_0025F5B8Slot 0x100F44
#define func_0025F5C0Slot 0x100F48
#define func_0025F5C8Slot 0x100F4C
#define func_0025F5D0Slot 0x100F50
#define func_0025F5D8Slot 0x100F54
#define func_0025F5E0Slot 0x100F58
#define func_0025F5E8Slot 0x100F5C
#define func_0025F5F0Slot 0x100F60
#define func_0025F5F8_2Slot 0x100F64
#define func_0025F608Slot 0x100F68
#define func_0025F610Slot 0x100F6C
#define njCurrentTexListSlot 0x101050
#define njCnkGaMultiDrawModel_2Slot 0x101098
#define njCnkGaMultiDrawObject_2Slot 0x10109C
#define func_0025DC70_2Slot 0x1010A0
#define func_0025DC78Slot 0x1010A4
#define func_0025DC80Slot 0x1010A8
#define func_0025DC88Slot 0x1010AC
#define func_0025DC90Slot 0x1010B0
#define func_0025DC98Slot 0x1010B4
#define func_0025DCA0Slot 0x1010B8
#define func_0025DCA8Slot 0x1010BC
#define func_0025DCB0Slot 0x1010C0
#define func_0025DCB8Slot 0x1010C4
#define func_0025DCC0Slot 0x1010C8
#define func_0025DCC8Slot 0x1010CC
#define func_0025DCD0Slot 0x1010D0
#define func_0025DCD8Slot 0x1010D4
#define func_0025DCE0Slot 0x1010D8
#define func_0025DCE8Slot 0x1010DC
#define njCnkGaMultiVertexVNSlot 0x1010E0
#define njCnkSetGaMultiAmbient_2Slot 0x1010E4
#define func_0025DD20_2Slot 0x1010E8
#define func_0025DD30_2Slot 0x1010EC
#define func_0025DD50_2Slot 0x1010F0
#define func_0025DD60_2Slot 0x1010F4
#define func_0025DD80_2Slot 0x1010F8
#define func_0025DD90_2Slot 0x1010FC
#define func_0025DDA0_2Slot 0x101100
#define func_0025DDC0_2Slot 0x101104
#define func_0025DE00_2Slot 0x101108
#define func_0025DF40_2Slot 0x10110C
#define func_0025DF70_2Slot 0x101110
#define func_0025DFA0_2Slot 0x101114
#define func_0025DFF8_2Slot 0x101118
#define func_0025E018_2Slot 0x10111C
#define func_0025E030_2Slot 0x101120
#define func_0025E048_2Slot 0x101124
#define func_0025E0A0_2Slot 0x101128
#define func_0025E0B8_2Slot 0x10112C
#define njCnkSetGaMultiSpotLightSlot 0x101130
#define njCnkSetGaMultiSpotLightAlphaSlot 0x101134
#define njCnkSetGaMultiSpotLightAngleSlot 0x101138
#define njCnkSetGaMultiSpotLightColorSlot 0x10113C
#define njCnkSetGaMultiSpotLightMatricesSlot 0x101140
#define njCnkSetGaMultiSpotLightPointSlot 0x101144
#define njCnkSetGaMultiSpotLightRangeSlot 0x101148
#define njCnkSetGaMultiSpotLightSpecularIntensitySlot 0x10114C
#define func_0025E0C8_2Slot 0x101150
#define njCnkSetGaMultiSpotLightVectorSlot 0x101154
#define sdUnused1Slot 0x101158
#define sdSetDistanceScaleSlot 0x10115C
#define SndCheckFadeParamsSlot 0x101160
#define func_0025F628Slot 0x101164
#define sdControl_2Slot 0x101168
#define SndDriverInitSlot 0x10116C
#define SndDriverInit_2Slot 0x101170
#define sdSetVolume_2Slot 0x101174
#define sdPrepareSlot 0x101178
#define sdPauseSlot 0x10117C
#define sdSetListenerSlot 0x101180
#define sdGetStatus_2Slot 0x101184
#define sdUpdate_2Slot 0x101188
#define sdUnused2Slot 0x10118C
#define sdPlay_2Slot 0x101190
#define sdPlayAtSlot 0x101194
#define sdStop_2Slot 0x101198
#define func_0025F630_2Slot 0x10119C
#define sdLoadBank_2Slot 0x1011A0
#define sdLoadingSlot 0x1011A4
#define sdFlush_2Slot 0x1011A8
#define sysInputInitSlot 0x1011D8
#define func_00250720_2Slot 0x1011DC
#define padRepeatSetSlot 0x1011F8
#define func_002510F8_2Slot 0x1011FC
#define func_00251D88_2Slot 0x101208
#define func_00250730_2Slot 0x10120C
#define printfSlot 0x101214
#define scePrintf_2Slot 0x101218
#define sceVu0UnitMatrixSlot 0x10121C
#define sceVu0MulMatrixSlot 0x101220
#define sceVu0InnerProductSlot 0x101224
#define sceVu0ApplyMatrixSlot 0x101228
#define sceVu0TransMatrixSlot 0x10122C
#define sceVu0RotMatrixXSlot 0x101230
#define sceVu0RotMatrixYSlot 0x101234
#define sceVu0RotMatrixZSlot 0x101238
#define FlushCache_2Slot 0x10123C
#define func_0025E170_2Slot 0x101400
#define func_0025E178_2Slot 0x101404
#define func_0025E180_2Slot 0x101408
#define func_0025E188_2Slot 0x10140C
#define func_0025E190_2Slot 0x101410
#define func_0025E198_2Slot 0x101414
#define func_0025E1A0_2Slot 0x101418
#define func_0025E1A8_2Slot 0x10141C
#define func_0025E1B0_2Slot 0x101420
#define func_0025E1B8_2Slot 0x101424
#define func_0025E1C0_2Slot 0x101428
#define func_0025E1C8_2Slot 0x10142C
#define func_0025E1D0_2Slot 0x101430
#define func_0025E1D8_2Slot 0x101434
#define func_0025E1E0_2Slot 0x101438
#define func_0025E1E8_2Slot 0x10143C
#define func_0025E1F0_2Slot 0x101440
#define func_0025E1F8Slot 0x101444
#define func_0025E1F8 ((void (*)(void))*(s32 *)func_0025E1F8Slot)
#define func_0025E200_2Slot 0x101448
#define func_0025E208_2Slot 0x10144C
#define func_0025E210_2Slot 0x101450
#define func_0025E218_2Slot 0x101454
#define func_0025E220_2Slot 0x101458
#define func_0025E228_2Slot 0x10145C
#define func_0025E230_2Slot 0x101460
#define func_0025E238_2Slot 0x101464
#define func_0025E240_2Slot 0x101468
#define func_0025E248_2Slot 0x10146C
#define func_0025E250_2Slot 0x101470
#define func_0025E258_2Slot 0x101474
#define func_0025E260_2Slot 0x101478
#define func_0025E268_2Slot 0x10147C
#define func_0025E270Slot 0x101480
#define func_0025E270 ((void (*)(void))*(s32 *)func_0025E270Slot)
#define func_0025E278_2Slot 0x101484
#define func_0025E280_2Slot 0x101488
#define func_0025E288_2Slot 0x10148C
#define func_0025E290_2Slot 0x101490
#define func_0025E298_2Slot 0x101494
#define func_0025E2A0Slot 0x101498
#define func_0025E2A0 ((void (*)(s32))*(s32 *)func_0025E2A0Slot)
#define func_0025E2A8_2Slot 0x10149C
#define func_0025E2B0_2Slot 0x1014A0
#define func_0025E2B8_2Slot 0x1014A4
#define func_0025E2C0_2Slot 0x1014A8
#define func_0025E2C8_2Slot 0x1014AC
#define func_0025E2D0_2Slot 0x1014B0
#define func_0025E2D8_2Slot 0x1014B4
#define func_0025E2E0_2Slot 0x1014B8
#define func_0025E2E8_2Slot 0x1014BC
#define func_0025E2F0_2Slot 0x1014C0
#define func_0025E2F8_2Slot 0x1014C4
#define func_0025E300_2Slot 0x1014C8
#define func_0025E308_2Slot 0x1014CC
#define func_0025E310_2Slot 0x1014D0
#define func_0025E318_2Slot 0x1014D4
#define func_0025E320_2Slot 0x1014D8
#define func_0025E328_2Slot 0x1014DC
#define func_0025E330_2Slot 0x1014E0
#define func_0025E338_2Slot 0x1014E4
#define func_0025E340_2Slot 0x1014E8
#define func_002564C8_2Slot 0x1014EC
#define func_002564D0_2Slot 0x1014F0
#define func_002564D8_2Slot 0x1014F4
#define func_002564E0_2Slot 0x1014F8
#define func_002564E8_2Slot 0x1014FC
#define func_002564C8_3Slot 0x101500
#define func_002564D0_3Slot 0x101504
#define func_002564D8_3Slot 0x101508
#define func_002564E0_3Slot 0x10150C
#define func_002564E8_3Slot 0x101510
#define func_002564F0_2Slot 0x101514
#define func_002564F8_2Slot 0x101518
#define func_00256558_2Slot 0x10151C
#define func_00256750_2Slot 0x101520
#define movSetSizeCallbackSlot 0x101524
#define func_00256778_2Slot 0x101528
#define movUpdateSlot 0x10152C
#define movUpdate ((void (*)(void))*(s32 *)movUpdateSlot)
#define func_00256900_2Slot 0x101530
#define func_00256908_2Slot 0x101534
#define movDestroySlot 0x101538
#define movDestroy ((void (*)(void))*(s32 *)movDestroySlot)
#define func_00256958_2Slot 0x10153C
#define func_00256960_2Slot 0x101540
#define func_00256968_2Slot 0x101544
#define func_00256970_2Slot 0x101548
#define func_00256978_2Slot 0x10154C
#define func_00256980_2Slot 0x101550
#define func_00256988_2Slot 0x101554
#define func_00256990_2Slot 0x101558
#define func_00256998_2Slot 0x10155C
#define func_002569A0_2Slot 0x101560
#define func_002569A8_2Slot 0x101564
#define func_002569B0_2Slot 0x101568
#define func_002569B8_2Slot 0x10156C
#define func_002569C0_2Slot 0x101570
#define func_002569C8_2Slot 0x101574
#define func_002569D0_2Slot 0x101578
#define func_002569D8_2Slot 0x10157C
#define func_002569E0_2Slot 0x101580
#define func_002569E8_2Slot 0x101584
#define func_002569F0_2Slot 0x101588
#define func_002569F8_2Slot 0x10158C
#define func_00256A00_2Slot 0x101590
#define func_00256A10_2Slot 0x101594
#define func_00256A18_2Slot 0x101598
#define func_00256A20_2Slot 0x10159C
#define func_00256A50_2Slot 0x1015A0
#define func_00256A58_2Slot 0x1015A4
#define func_00256A70_2Slot 0x1015A8
#define func_00256A78Slot 0x1015AC
#define func_00256A80_2Slot 0x1015B0
#define func_00256A88_2Slot 0x1015B4
#define movSetBrightnessSlot 0x1015B8
#define movSetDarknessSlot 0x1015BC
#define movSetBlendModeSlot 0x1015C0
#define func_00256AF8_2Slot 0x1015C4
#define movSetPositionSlot 0x1015C8
#define movSetPosition ((void (*)(s32, f32, f32))*(s32 *)movSetPositionSlot)
#define movSetSizeSlot 0x1015CC
#define movSetDepthSlot 0x1015D0
#define func_00256B20_2Slot 0x1015D4
#define func_00256B28_2Slot 0x1015D8
#define func_00256B30_2Slot 0x1015DC
#define movSetVertexColorSlot 0x1015E0
#define func_00256B68_2Slot 0x1015E4
#define func_00256B98_2Slot 0x1015E8
#define func_00256BA0_2Slot 0x1015EC
#define func_00256BA8_2Slot 0x1015F0
#define movSetVisibleSlot 0x1015F4
#define func_00256BB8Slot 0x1015F8
#define func_00256BB8 ((void (*)(void))*(s32 *)func_00256BB8Slot)
#define func_0025E810_2Slot 0x1015FC
#define func_0025E810_3Slot 0x101600
#define func_0025EAB0_2Slot 0x101604
#define pdExitPeripheralSlot 0x101608
#define pdExitPeripheral ((s32 (*)(void))*(s32 *)pdExitPeripheralSlot)
#define func_0025EAC0_2Slot 0x10160C
#define func_0025EAC8_2Slot 0x101610
#define pdGetPeripheralSlot 0x101614
#define pdGetPeripheral ((void * (*)(s32))*(s32 *)pdGetPeripheralSlot)
#define func_0025EB38_2Slot 0x101618
#define func_0025EB40_2Slot 0x10161C
#define func_0025EB48_2Slot 0x101620
#define func_0025EB50_2Slot 0x101624
#define func_0025EB58_2Slot 0x101628
#define func_0025EB60_2Slot 0x10162C
#define func_0025EB68_2Slot 0x101630
#define func_0025EB70_2Slot 0x101634
#define func_0025EB78_2Slot 0x101638
#define func_0025EB80_2Slot 0x10163C
#define func_0025EB88_2Slot 0x101640
#define func_0025EB90_2Slot 0x101644
#define func_0025EB98_2Slot 0x101648
#define func_0025EC90_2Slot 0x10164C
#define func_0025EC98_2Slot 0x101650
#define func_0025ECA0_2Slot 0x101654
#define func_0025ECA8_2Slot 0x101658
#define func_0025ECB0_2Slot 0x10165C
#define func_0025ECB8_2Slot 0x101660
#define func_0025ECC0_2Slot 0x101664
#define func_0025ECC8_2Slot 0x101668
#define func_0025ECD0_2Slot 0x10166C
#define func_0025ECD8_2Slot 0x101670
#define func_0025ECE0_2Slot 0x101674
#define func_0025ECE8_2Slot 0x101678
#define func_0025ECF0_2Slot 0x10167C
#define func_0025ECF8Slot 0x101680
#define func_0025ECF8 ((s32 (*)(s32, u8 *))*(s32 *)func_0025ECF8Slot)
#define func_0025ED00_2Slot 0x101684
#define func_0025ED08_2Slot 0x101688
#define func_0025ED10_2Slot 0x10168C
#define func_0025ED18_2Slot 0x101690
#define func_0025ED20_2Slot 0x101694
#define func_0025ED28_2Slot 0x101698
#define func_0025ED30_2Slot 0x10169C
#define func_0025ED38_2Slot 0x1016A0
#define func_0025ED40_2Slot 0x1016A4
#define func_0025ED48_2Slot 0x1016A8
#define func_0025ED50_2Slot 0x1016AC
#define func_0025ED58_2Slot 0x1016B0
#define func_0025ED60_2Slot 0x1016B4
#define func_0025ED68_2Slot 0x1016B8
#define func_0025ED70_2Slot 0x1016BC
#define func_0025ED78_2Slot 0x1016C0
#define abs_3Slot 0x1016C4
#define acosf_3Slot 0x1016C8
#define asinf_3Slot 0x1016CC
#define atan2f_3Slot 0x1016D0
#define atanf_3Slot 0x1016D4
#define atof_2Slot 0x1016D8
#define atoi_2Slot 0x1016DC
#define func_0029A030_2Slot 0x1016E0
#define bsearch_2Slot 0x1016E4
#define func_0029A128_2Slot 0x1016E8
#define ceilf_2Slot 0x1016EC
#define cosf_3Slot 0x1016F0
#define coshf_2Slot 0x1016F4
#define div_2Slot 0x1016F8
#define expf_2Slot 0x1016FC
#define func_0025EE10_2Slot 0x101700
#define func_0025EE18_2Slot 0x101704
#define syBtExitSlot 0x101708
#define syBtExit ((void (*)(void))*(s32 *)syBtExitSlot)
#define func_0025EE40_2Slot 0x10170C
#define func_0025EE48_2Slot 0x101710
#define func_0025EE50_2Slot 0x101714
#define func_0025EE58_2Slot 0x101718
#define func_0025EE60_2Slot 0x10171C
#define func_0025EE68_2Slot 0x101720
#define func_0025EE70_2Slot 0x101724
#define func_0025EE78_2Slot 0x101728
#define func_0025EE80_2Slot 0x10172C
#define func_0025EE88_2Slot 0x101730
#define func_0025EE90_2Slot 0x101734
#define func_0025EE98_2Slot 0x101738
#define func_0025EEA0_2Slot 0x10173C
#define func_0025EEA8_2Slot 0x101740
#define func_0025EEB0_2Slot 0x101744
#define func_0025EEF0_2Slot 0x101748
#define func_0025EEF8_2Slot 0x10174C
#define func_0025EF00_2Slot 0x101750
#define func_0025EF08_2Slot 0x101754
#define func_0025EF10_2Slot 0x101758
#define syCblCheckBroadcastSlot 0x10175C
#define syCblCheckBroadcast ((u32 (*)(void))*(s32 *)syCblCheckBroadcastSlot)
#define func_0025EF38_2Slot 0x101760
#define func_0025EF40_2Slot 0x101764
#define syCfgExitSlot 0x101768
#define syCfgExit ((void (*)(void))*(s32 *)syCfgExitSlot)
#define func_0025EF50_2Slot 0x10176C
#define func_0025EF58_2Slot 0x101770
#define func_0025EF60_2Slot 0x101774
#define func_0025EF68_2Slot 0x101778
#define func_0025EF70_2Slot 0x10177C
#define syCfgGetSoundModeSlot 0x101780
#define syCfgGetSoundMode ((s32 (*)(s32 *))*(s32 *)syCfgGetSoundModeSlot)
#define syCfgInitSlot 0x101784
#define syCfgInit ((void (*)(u8 *))*(s32 *)syCfgInitSlot)
#define syCfgSetSoundModeSlot 0x101788
#define syCfgSetSoundMode ((void (*)(s32))*(s32 *)syCfgSetSoundModeSlot)
#define func_0025EFE8_2Slot 0x10178C
#define func_0025EFF0_2Slot 0x101790
#define func_0025EFF8_2Slot 0x101794
#define memFreeSlot 0x101798
#define memFree ((void (*)(void *))*(s32 *)memFreeSlot)
#define syHwFinishSlot 0x10179C
#define syHwFinish ((void (*)(void))*(s32 *)syHwFinishSlot)
#define func_0025F080_2Slot 0x1017A0
#define func_0025F088_2Slot 0x1017A4
#define memAllocSlot 0x1017A8
#define memAlloc ((s32 (*)(s32))*(s32 *)memAllocSlot)
#define func_0025F280_2Slot 0x1017AC
#define syMallocFinishSlot 0x1017B0
#define syMallocFinish ((void (*)(void))*(s32 *)syMallocFinishSlot)
#define func_0025F290_2Slot 0x1017B4
#define syMallocStatSlot 0x1017B8
#define syMallocStat ((void (*)(s32 *, s32 *))*(s32 *)syMallocStatSlot)
#define func_0025F2D0_2Slot 0x1017BC
#define func_0025F2F0_2Slot 0x1017C0
#define func_0025F2F8_2Slot 0x1017C4
#define syRtcDateToCountSlot 0x1017C8
#define syRtcDateToCount ((void (*)(void *, s32 *))*(s32 *)syRtcDateToCountSlot)
#define func_0025F378_2Slot 0x1017CC
#define syRtcFinishSlot 0x1017D0
#define syRtcFinish ((void (*)(void))*(s32 *)syRtcFinishSlot)
#define syRtcGetDateSlot 0x1017D4
#define syRtcGetDate ((void (*)(CardDate *))*(s32 *)syRtcGetDateSlot)
#define func_0025F508_2Slot 0x1017D8
#define func_0025F510_2Slot 0x1017DC
#define func_0025F518_2Slot 0x1017E0
#define func_0025F520_2Slot 0x1017E4
#define func_0025F528_2Slot 0x1017E8
#define func_0025F530_2Slot 0x1017EC
#define func_0025F538_2Slot 0x1017F0
#define func_0025F540_2Slot 0x1017F4
#define syTmrCountToMicroSlot 0x1017F8
#define syTmrCountToMicro ((u32 (*)(u32))*(s32 *)syTmrCountToMicroSlot)
#define syTmrDiffCountSlot 0x1017FC
#define syTmrDiffCount ((s32 (*)(s32, s32))*(s32 *)syTmrDiffCountSlot)
#define func_0025F5A8_2Slot 0x101800
#define func_0025F5B0_2Slot 0x101804
#define func_0025F5B8_2Slot 0x101808
#define func_0025F5C0_2Slot 0x10180C
#define func_0025F5C8_2Slot 0x101810
#define func_0025F5D0_2Slot 0x101814
#define func_0025F5D8_2Slot 0x101818
#define func_0025F5E0_2Slot 0x10181C
#define func_0025F5E8_2Slot 0x101820
#define func_0025F5F0_2Slot 0x101824
#define syTmrGetCountSlot 0x101828
#define syTmrGetCount ((s32 (*)(void))*(s32 *)syTmrGetCountSlot)
#define func_0025F608_2Slot 0x10182C
#define func_0025F610_2Slot 0x101830
#define absSlot 0x101900
#define abs ((s32 (*)(s32))*(s32 *)absSlot)
#define acosfSlot 0x101904
#define acosf ((f32 (*)(f32))*(s32 *)acosfSlot)
#define asinfSlot 0x101908
#define asinf ((f32 (*)(f32))*(s32 *)asinfSlot)
#define atan2fSlot 0x10190C
#define atan2f ((f32 (*)(f32, f32))*(s32 *)atan2fSlot)
#define atanfSlot 0x101910
#define atanf ((f32 (*)(f32))*(s32 *)atanfSlot)
#define atof_3Slot 0x101914
#define atoi_3Slot 0x101918
#define func_0029A030_3Slot 0x10191C
#define bsearch_3Slot 0x101920
#define func_0029A128_3Slot 0x101924
#define ceilf_3Slot 0x101928
#define ceilf_3 ((f32 (*)(f32))*(s32 *)ceilf_3Slot)
#define cosfSlot 0x10192C
#define cosf ((f32 (*)(f32))*(s32 *)cosfSlot)
#define coshf_3Slot 0x101930
#define div_3Slot 0x101934
#define expf_3Slot 0x101938
#define floorfSlot 0x10193C
#define floorf ((f32 (*)(f32))*(s32 *)floorfSlot)
#define fmodf_2Slot 0x101940
#define func_0029A410_2Slot 0x101944
#define frexpf_2Slot 0x101948
#define labs_2Slot 0x10194C
#define ldexpf_2Slot 0x101950
#define ldiv_2Slot 0x101954
#define log10f_2Slot 0x101958
#define logfSlot 0x10195C
#define func_0029A3E8_2Slot 0x101960
#define modff_2Slot 0x101964
#define powfSlot 0x101968
#define qsort_2Slot 0x10196C
#define syRandSlot 0x101970
#define syRand ((s32 (*)(void))*(s32 *)syRandSlot)
#define func_0029BA68_2Slot 0x101974
#define sinfSlot 0x101978
#define sinf ((f32 (*)(f32))*(s32 *)sinfSlot)
#define sinhf_2Slot 0x10197C
#define func_0029BA28_2Slot 0x101980
#define func_0029DCB8_2Slot 0x101984
#define strtol_2Slot 0x101988
#define tanf_2Slot 0x10198C
#define tanhf_2Slot 0x101990
#define sqrtfSlot 0x101994
#define sqrtf ((f32 (*)(f32))*(s32 *)sqrtfSlot)
#define sprintfSlot 0x101998
#define sprintf ((void (*)(char *, char *))*(s32 *)sprintfSlot)
#define memsetSlot 0x10199C
#define memset ((s32 (*)(void *, u16, s32))*(s32 *)memsetSlot)
#define memcpySlot 0x1019A0
#define memcpy ((void (*)(void *, void *, s32))*(s32 *)memcpySlot)
#define toupperSlot 0x1019A4
#define toupper ((s32 (*)(s32))*(s32 *)toupperSlot)
#define strcatSlot 0x1019A8
#define strcat ((s32 (*)())*(s32 *)strcatSlot)
#define strcpySlot 0x1019AC
#define strcpy ((s32 (*)())*(s32 *)strcpySlot)
#define strncmpSlot 0x1019B0
#define strncmp ((s32 (*)(s8 *, char *, s32))*(s32 *)strncmpSlot)
#define strncpySlot 0x1019B4
#define strncpy ((s32 (*)(char *, char *, s32))*(s32 *)strncpySlot)
#define strncatSlot 0x1019B8
#define strncat ((s32 (*)(char *, char *, s32))*(s32 *)strncatSlot)
#define isdigitSlot 0x1019BC
#define isdigit ((s32 (*)(s32))*(s32 *)isdigitSlot)
#define isalphaSlot 0x1019C0
#define isalpha ((s32 (*)(s32))*(s32 *)isalphaSlot)
#define isxdigitSlot 0x1019C4
#define isxdigit ((s32 (*)(s32))*(s32 *)isxdigitSlot)
#define strcmp_2Slot 0x1019C8
#define gsZoomTransitionStartSlot 0x1019CC
#define gsZoomTransitionStart ((void (*)(void))*(s32 *)gsZoomTransitionStartSlot)
#define func_0025EE10_3Slot 0x1019D0
#define func_0025EE18_3Slot 0x1019D4
#define func_0025EE20_3Slot 0x1019D8
#define func_0025EE40_3Slot 0x1019DC
#define func_0025EE48_3Slot 0x1019E0
#define func_0025EE50_3Slot 0x1019E4
#define func_0025EE58_3Slot 0x1019E8
#define func_0025EE60_3Slot 0x1019EC
#define func_0025EE68_3Slot 0x1019F0
#define func_0025EE70_3Slot 0x1019F4
#define func_0025EE78_3Slot 0x1019F8
#define func_0025EE80_3Slot 0x1019FC
#define njCurrentTexList_2Slot 0x1020B8
#define njCnkGaMultiDrawModel_3Slot 0x102100
#define njCnkGaMultiDrawObject_3Slot 0x102104
#define func_0025DC70_3Slot 0x102108
#define func_0025DC78_2Slot 0x10210C
#define func_0025DC80_2Slot 0x102110
#define func_0025DC88_2Slot 0x102114
#define func_0025DC90_2Slot 0x102118
#define func_0025DC98_2Slot 0x10211C
#define func_0025DCA0_2Slot 0x102120
#define func_0025DCA8_2Slot 0x102124
#define func_0025DCB0_2Slot 0x102128
#define func_0025DCB8_2Slot 0x10212C
#define func_0025DCC0_2Slot 0x102130
#define func_0025DCC8_2Slot 0x102134
#define func_0025DCD0_2Slot 0x102138
#define func_0025DCD8_2Slot 0x10213C
#define func_0025DCE0_2Slot 0x102140
#define func_0025DCE8_2Slot 0x102144
#define njCnkGaMultiVertexVN_2Slot 0x102148
#define njCnkSetGaMultiAmbient_3Slot 0x10214C
#define func_0025DD20_3Slot 0x102150
#define func_0025DD30_3Slot 0x102154
#define func_0025DD50_3Slot 0x102158
#define func_0025DD60_3Slot 0x10215C
#define func_0025DD80_3Slot 0x102160
#define func_0025DD90_3Slot 0x102164
#define func_0025DDA0_3Slot 0x102168
#define func_0025DDC0_3Slot 0x10216C
#define func_0025DE00_3Slot 0x102170
#define func_0025DF40_3Slot 0x102174
#define func_0025DF70_3Slot 0x102178
#define func_0025DFA0_3Slot 0x10217C
#define func_0025DFF8_3Slot 0x102180
#define func_0025E018_3Slot 0x102184
#define func_0025E030_3Slot 0x102188
#define func_0025E048_3Slot 0x10218C
#define func_0025E0A0_3Slot 0x102190
#define func_0025E0B8_3Slot 0x102194
#define njCnkSetGaMultiSpotLight_2Slot 0x102198
#define njCnkSetGaMultiSpotLightAlpha_2Slot 0x10219C
#define njCnkSetGaMultiSpotLightAngle_2Slot 0x1021A0
#define njCnkSetGaMultiSpotLightColor_2Slot 0x1021A4
#define njCnkSetGaMultiSpotLightMatrices_2Slot 0x1021A8
#define njCnkSetGaMultiSpotLightPoint_2Slot 0x1021AC
#define njCnkSetGaMultiSpotLightRange_2Slot 0x1021B0
#define njCnkSetGaMultiSpotLightSpecularIntensity_2Slot 0x1021B4
#define func_0025E0C8_3Slot 0x1021B8
#define njCnkSetGaMultiSpotLightVector_2Slot 0x1021BC
#define func_0027A960_2Slot 0x1021C0
#define func_0027A8B0_2Slot 0x1021C4
#define SndCheckFadeParams_2Slot 0x1021C8
#define func_0025F628_2Slot 0x1021CC
#define sdControl_3Slot 0x1021D0
#define SndDriverInit_3Slot 0x1021D4
#define SndDriverInit_4Slot 0x1021D8
#define sdSetVolume_3Slot 0x1021DC
#define sdPrepare_2Slot 0x1021E0
#define sdPause_2Slot 0x1021E4
#define sdSetListener_2Slot 0x1021E8
#define sdGetStatus_3Slot 0x1021EC
#define sdUpdate_3Slot 0x1021F0
#define func_0027B9D8_2Slot 0x1021F4
#define sdPlay_3Slot 0x1021F8
#define sdPlayAt_2Slot 0x1021FC
#define func_0027A960_3Slot 0x102200
#define func_0027A8B0_3Slot 0x102204
#define SndCheckFadeParams_3Slot 0x102208
#define func_0025F628_3Slot 0x10220C
#define sdControlSlot 0x102210
#define sdControl ((s32 (*)(s32, s32 *))*(s32 *)sdControlSlot)
#define SndDriverInit_5Slot 0x102214
#define SndDriverInit_6Slot 0x102218
#define sdSetVolumeSlot 0x10221C
#define sdSetVolume ((s32 (*)(void *))*(s32 *)sdSetVolumeSlot)
#define sdPrepare_3Slot 0x102220
#define sdPause_3Slot 0x102224
#define sdSetListener_3Slot 0x102228
#define sdGetStatusSlot 0x10222C
#define sdGetStatus ((s32 (*)(s32, SdStatus *))*(s32 *)sdGetStatusSlot)
#define sdUpdateSlot 0x102230
#define sdUpdate ((void (*)(void))*(s32 *)sdUpdateSlot)
#define func_0027B9D8_3Slot 0x102234
#define sdPlaySlot 0x102238
#define sdPlay ((s32 (*)(void *))*(s32 *)sdPlaySlot)
#define sdPlayAt_3Slot 0x10223C
#define sdStopSlot 0x102240
#define sdStop ((s32 (*)(s32))*(s32 *)sdStopSlot)
#define sdSetOutputModeSlot 0x102244
#define sdSetOutputMode ((void (*)(s32))*(s32 *)sdSetOutputModeSlot)
#define sdLoadBankSlot 0x102248
#define sdLoadBank ((s32 (*)(void *))*(s32 *)sdLoadBankSlot)
#define sdLoading_2Slot 0x10224C
#define sdFlushSlot 0x102250
#define sdFlush ((void (*)(void))*(s32 *)sdFlushSlot)
#define func_00250678_2Slot 0x102280
#define func_00250720_3Slot 0x102284
#define func_002510C0_2Slot 0x1022A0
#define func_002510F8_3Slot 0x1022A4
#define func_00251D88_3Slot 0x1022B0
#define func_00250730_3Slot 0x1022B4
#define printf_2Slot 0x1022BC
#define scePrintf_3Slot 0x1022C0
#define sceVu0UnitMatrix_2Slot 0x1022C4
#define sceVu0MulMatrix_2Slot 0x1022C8
#define sceVu0InnerProduct_2Slot 0x1022CC
#define sceVu0ApplyMatrix_2Slot 0x1022D0
#define sceVu0TransMatrix_2Slot 0x1022D4
#define sceVu0RotMatrixX_2Slot 0x1022D8
#define sceVu0RotMatrixY_2Slot 0x1022DC
#define sceVu0RotMatrixZ_2Slot 0x1022E0
#define FlushCache_3Slot 0x1022E4
#define njCnkGaMultiDrawModelSlot 0x103300
#define njCnkGaMultiDrawModel ((void (*)(void *))*(s32 *)njCnkGaMultiDrawModelSlot)
#define njCnkGaMultiDrawObjectSlot 0x103304
#define njCnkGaMultiDrawObject ((void (*)(void *))*(s32 *)njCnkGaMultiDrawObjectSlot)
#define func_0025DC70Slot 0x103308
#define func_0025DC70 ((void (*)(void))*(s32 *)func_0025DC70Slot)
#define func_0025DC78_3Slot 0x10330C
#define func_0025DC80_3Slot 0x103310
#define func_0025DC88_3Slot 0x103314
#define func_0025DC90_3Slot 0x103318
#define func_0025DC98_3Slot 0x10331C
#define func_0025DCA0_3Slot 0x103320
#define func_0025DCA8_3Slot 0x103324
#define func_0025DCB0_3Slot 0x103328
#define func_0025DCB8_3Slot 0x10332C
#define func_0025DCC0_3Slot 0x103330
#define func_0025DCC8_3Slot 0x103334
#define func_0025DCD0_3Slot 0x103338
#define func_0025DCD8_3Slot 0x10333C
#define func_0025DCE0_3Slot 0x103340
#define func_0025DCE8_3Slot 0x103344
#define njCnkGaMultiVertexVN_3Slot 0x103348
#define njCnkSetGaMultiAmbientSlot 0x10334C
#define njCnkSetGaMultiAmbient ((void (*)(f32, f32, f32))*(s32 *)njCnkSetGaMultiAmbientSlot)
#define njCnkSetGaMultiExtraColorSwitchSlot 0x103350
#define njCnkSetGaMultiExtraColorSwitch ((void (*)(s32))*(s32 *)njCnkSetGaMultiExtraColorSwitchSlot)
#define njCnkSetGaMultiExtraColorSlot 0x103354
#define njCnkSetGaMultiExtraColor ((void (*)(f32, f32, f32))*(s32 *)njCnkSetGaMultiExtraColorSlot)
#define func_0025DD50Slot 0x103358
#define func_0025DD50 ((void (*)(s32))*(s32 *)func_0025DD50Slot)
#define SpecSetExponentSlot 0x10335C
#define SpecSetExponent ((void (*)(s32))*(s32 *)SpecSetExponentSlot)
#define LightSetCalcThresholdSlot 0x103360
#define LightSetCalcThreshold ((void (*)(f32))*(s32 *)LightSetCalcThresholdSlot)
#define njCnkSetGaMultiLightNumSlot 0x103364
#define njCnkSetGaMultiLightNum ((void (*)(s32))*(s32 *)njCnkSetGaMultiLightNumSlot)
#define njCnkSetGaMultiLightAlphaSlot 0x103368
#define njCnkSetGaMultiLightAlpha ((void (*)(s32, f32))*(s32 *)njCnkSetGaMultiLightAlphaSlot)
#define njCnkSetGaMultiLightColorSlot 0x10336C
#define njCnkSetGaMultiLightColor ((void (*)(s32, f32, f32, f32))*(s32 *)njCnkSetGaMultiLightColorSlot)
#define njCnkSetGaMultiLightMatricesSlot 0x103370
#define njCnkSetGaMultiLightMatrices ((void (*)(void))*(s32 *)njCnkSetGaMultiLightMatricesSlot)
#define njCnkSetGaMultiLightPointSlot 0x103374
#define njCnkSetGaMultiLightPoint ((void (*)(s32, f32, f32, f32))*(s32 *)njCnkSetGaMultiLightPointSlot)
#define njCnkSetGaMultiLightRangeSlot 0x103378
#define njCnkSetGaMultiLightRange ((void (*)(s32, f32, f32))*(s32 *)njCnkSetGaMultiLightRangeSlot)
#define njCnkSetGaMultiLightSpecularSlot 0x10337C
#define njCnkSetGaMultiLightSpecular ((void (*)(s32, s32))*(s32 *)njCnkSetGaMultiLightSpecularSlot)
#define njCnkSetGaMultiLightSpecularIntensitySlot 0x103380
#define njCnkSetGaMultiLightSpecularIntensity ((void (*)(s32, f32))*(s32 *)njCnkSetGaMultiLightSpecularIntensitySlot)
#define SpecSetOffsetSlot 0x103384
#define SpecSetOffset ((void (*)(f32, f32, f32))*(s32 *)SpecSetOffsetSlot)
#define SpecSetThresholdSlot 0x103388
#define SpecSetThreshold ((void (*)(f32, f32, f32))*(s32 *)SpecSetThresholdSlot)
#define njCnkSetGaMultiLightSwitchSlot 0x10338C
#define njCnkSetGaMultiLightSwitch ((void (*)(s32, s32))*(s32 *)njCnkSetGaMultiLightSwitchSlot)
#define njCnkSetGaMultiLightVectorSlot 0x103390
#define njCnkSetGaMultiLightVector ((void (*)(f32, f32, f32))*(s32 *)njCnkSetGaMultiLightVectorSlot)
#define func_0025E0B8Slot 0x103394
#define func_0025E0B8 ((void (*)(s32))*(s32 *)func_0025E0B8Slot)
#define njCnkSetGaMultiSpotLight_3Slot 0x103398
#define njCnkSetGaMultiSpotLightAlpha_3Slot 0x10339C
#define njCnkSetGaMultiSpotLightAngle_3Slot 0x1033A0
#define njCnkSetGaMultiSpotLightColor_3Slot 0x1033A4
#define njCnkSetGaMultiSpotLightMatrices_3Slot 0x1033A8
#define njCnkSetGaMultiSpotLightPoint_3Slot 0x1033AC
#define njCnkSetGaMultiSpotLightRange_3Slot 0x1033B0
#define njCnkSetGaMultiSpotLightSpecularIntensity_3Slot 0x1033B4
#define njCnkSetGaMultiSpotLightSwitchSlot 0x1033B8
#define njCnkSetGaMultiSpotLightSwitch ((void (*)(s32, s32))*(s32 *)njCnkSetGaMultiSpotLightSwitchSlot)
#define njCnkSetGaMultiSpotLightVector_3Slot 0x1033BC
#define func_0027A960_4Slot 0x1033C0
#define func_0027A8B0_4Slot 0x1033C4
#define SndCheckFadeParams_4Slot 0x1033C8
#define func_0025F628_4Slot 0x1033CC
#define sdControl_4Slot 0x1033D0
#define SndDriverInit_7Slot 0x1033D4
#define SndDriverInit_8Slot 0x1033D8
#define sdSetVolume_4Slot 0x1033DC
#define sdPrepare_4Slot 0x1033E0
#define sdPause_4Slot 0x1033E4
#define sdSetListener_4Slot 0x1033E8
#define sdGetStatus_4Slot 0x1033EC
#define sdUpdate_4Slot 0x1033F0
#define func_0027B9D8_4Slot 0x1033F4
#define sdPlay_4Slot 0x1033F8
#define sdPlayAt_4Slot 0x1033FC
#define sdStop_3Slot 0x103400
#define func_0025F630_3Slot 0x103404
#define sdLoadBank_3Slot 0x103408
#define sdLoading_3Slot 0x10340C
#define sdFlush_3Slot 0x103410
#define func_00250678_3Slot 0x103440
#define func_00250720_4Slot 0x103444
#define func_002510C0_3Slot 0x103460
#define func_002510F8_4Slot 0x103464
#define func_00251D88_4Slot 0x103470
#define func_00250730_4Slot 0x103474
#define printf_3Slot 0x10347C
#define scePrintf_4Slot 0x103480
#define sceVu0UnitMatrix_3Slot 0x103484
#define sceVu0MulMatrix_3Slot 0x103488
#define sceVu0InnerProduct_3Slot 0x10348C
#define sceVu0ApplyMatrix_3Slot 0x103490
#define sceVu0TransMatrix_3Slot 0x103494
#define sceVu0RotMatrixX_3Slot 0x103498
#define sceVu0RotMatrixY_3Slot 0x10349C
#define sceVu0RotMatrixZ_3Slot 0x1034A0
#define FlushCache_4Slot 0x1034A4
#define func_00250678_4Slot 0x103E00
#define vmsLcdUpdateBootSlot 0x103E04
#define vmsLcdUpdateBoot ((void (*)(void))*(s32 *)vmsLcdUpdateBootSlot)
#define func_002510C0_4Slot 0x103E20
#define padGetPeripheralSlot 0x103E24
#define padGetPeripheral ((void * (*)(s32))*(s32 *)padGetPeripheralSlot)
#define sysLzExpandSlot 0x103E30
#define sysLzExpand ((s32 (*)(void *, void *))*(s32 *)sysLzExpandSlot)
#define sysDiscErrorStubSlot 0x103E34
#define sysDiscErrorStub ((void (*)(s32, s32))*(s32 *)sysDiscErrorStubSlot)
#define printf_4Slot 0x103E3C
#define scePrintfSlot 0x103E40
#define scePrintf ((s32 (*)(s32 *))*(s32 *)scePrintfSlot)
#define sceVu0UnitMatrix_4Slot 0x103E44
#define sceVu0MulMatrix_4Slot 0x103E48
#define sceVu0InnerProduct_4Slot 0x103E4C
#define sceVu0ApplyMatrix_4Slot 0x103E50
#define sceVu0TransMatrix_4Slot 0x103E54
#define sceVu0RotMatrixX_4Slot 0x103E58
#define sceVu0RotMatrixY_4Slot 0x103E5C
#define sceVu0RotMatrixZ_4Slot 0x103E60
#define FlushCacheSlot 0x103E64
#define FlushCache ((void (*)(s32))*(s32 *)FlushCacheSlot)
#define func_00250678_5Slot 0x104020
#define func_00250720_5Slot 0x104024
#define func_002510C0_5Slot 0x104040
#define func_002510F8_5Slot 0x104044
#define func_00251D88_5Slot 0x104050
#define func_00250730_5Slot 0x104054
#define printf_5Slot 0x10405C
#define scePrintf_5Slot 0x104060
#define sceVu0UnitMatrix_5Slot 0x104064
#define sceVu0MulMatrix_5Slot 0x104068
#define sceVu0InnerProduct_5Slot 0x10406C
#define sceVu0ApplyMatrix_5Slot 0x104070
#define sceVu0TransMatrix_5Slot 0x104074
#define sceVu0RotMatrixX_5Slot 0x104078
#define sceVu0RotMatrixY_5Slot 0x10407C
#define sceVu0RotMatrixZ_5Slot 0x104080
#define FlushCache_5Slot 0x104084

#endif
