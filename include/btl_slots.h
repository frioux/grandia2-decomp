#ifndef BTL_SLOTS_H
#define BTL_SLOTS_H

/* What the battle modules call: the battle's own table (ExportTableInit, at
 * 0x108050) and the main executable's tables at 0x100000. NameSlot holds the
 * address of Name; tools/slots.py puts these names into the files. */


extern unsigned char njAddVectorSlot[];
#define njAddVector (*(s32 (**)(s32, s32))njAddVectorSlot)
extern unsigned char njCalcPointSlot[];
#define njCalcPoint (*(s32 (**)(s32, s32, s32))njCalcPointSlot)
extern unsigned char njCalcVectorSlot[];
#define njCalcVector (*(s32 (**)(s32, s32, s32))njCalcVectorSlot)
extern unsigned char njCnkEasyDrawMotionSlot[];
#define njCnkEasyDrawMotion (*(s32 (**)(s32, s32, f32))njCnkEasyDrawMotionSlot)
extern unsigned char njCnkEasyDrawObjectSlot[];
#define njCnkEasyDrawObject (*(s32 (**)(s32))njCnkEasyDrawObjectSlot)
extern unsigned char njCnkEasyMultiDrawMotionSlot[];
#define njCnkEasyMultiDrawMotion (*(s32 (**)(s32, s32, f32))njCnkEasyMultiDrawMotionSlot)
extern unsigned char njCnkEasyMultiDrawObjectSlot[];
#define njCnkEasyMultiDrawObject (*(s32 (**)(s32))njCnkEasyMultiDrawObjectSlot)
extern unsigned char njCnkSetEasyLightSlot[];
#define njCnkSetEasyLight (*(s32 (**)(f32, f32, f32))njCnkSetEasyLightSlot)
extern unsigned char njCnkSetEasyLightColorSlot[];
#define njCnkSetEasyLightColor (*(s32 (**)(f32, f32, f32))njCnkSetEasyLightColorSlot)
extern unsigned char njCnkSetEasyLightIntensitySlot[];
#define njCnkSetEasyLightIntensity (*(s32 (**)(f32, f32))njCnkSetEasyLightIntensitySlot)
extern unsigned char njCnkSetEasyMultiAmbientSlot[];
#define njCnkSetEasyMultiAmbient (*(s32 (**)(f32, f32, f32))njCnkSetEasyMultiAmbientSlot)
extern unsigned char njCnkSetEasyMultiLightSlot[];
#define njCnkSetEasyMultiLight (*(s32 (**)(s32))njCnkSetEasyMultiLightSlot)
extern unsigned char njCnkSetEasyMultiLightColorSlot[];
#define njCnkSetEasyMultiLightColor (*(s32 (**)(s32, f32, f32, f32))njCnkSetEasyMultiLightColorSlot)
extern unsigned char njCnkSetEasyMultiLightMatricesSlot[];
#define njCnkSetEasyMultiLightMatrices (*(s32 (**)(void))njCnkSetEasyMultiLightMatricesSlot)
extern unsigned char njCnkSetEasyMultiLightPointSlot[];
#define njCnkSetEasyMultiLightPoint (*(s32 (**)(s32, f32, f32, f32))njCnkSetEasyMultiLightPointSlot)
extern unsigned char njCnkSetEasyMultiLightRangeSlot[];
#define njCnkSetEasyMultiLightRange (*(s32 (**)(s32, f32, f32))njCnkSetEasyMultiLightRangeSlot)
extern unsigned char njCnkSetEasyMultiLightSwitchSlot[];
#define njCnkSetEasyMultiLightSwitch (*(s32 (**)(s32, s32))njCnkSetEasyMultiLightSwitchSlot)
extern unsigned char njCnkSetEasyMultiLightVectorSlot[];
#define njCnkSetEasyMultiLightVector (*(s32 (**)(f32, f32, f32))njCnkSetEasyMultiLightVectorSlot)
extern unsigned char func_002578D0Slot[];
#define func_002578D0 (*(s32 (**)(s32, f32, f32, f32))func_002578D0Slot)
extern unsigned char njCnkSetSimpleMultiAmbientSlot[];
#define njCnkSetSimpleMultiAmbient (*(s32 (**)(f32, f32, f32))njCnkSetSimpleMultiAmbientSlot)
extern unsigned char njCnkSetSimpleMultiLightSlot[];
#define njCnkSetSimpleMultiLight (*(s32 (**)(s32))njCnkSetSimpleMultiLightSlot)
extern unsigned char njCnkSetSimpleMultiLightColorSlot[];
#define njCnkSetSimpleMultiLightColor (*(s32 (**)(s32, f32, f32, f32))njCnkSetSimpleMultiLightColorSlot)
extern unsigned char njCnkSetSimpleMultiLightMatricesSlot[];
#define njCnkSetSimpleMultiLightMatrices (*(s32 (**)(void))njCnkSetSimpleMultiLightMatricesSlot)
extern unsigned char njCnkSetSimpleMultiLightSwitchSlot[];
#define njCnkSetSimpleMultiLightSwitch (*(s32 (**)(s32, s32))njCnkSetSimpleMultiLightSwitchSlot)
extern unsigned char func_00257B88Slot[];
#define func_00257B88 (*(s32 (**)(s32, f32, f32, f32))func_00257B88Slot)
extern unsigned char njCnkSimpleMultiDrawObjectSlot[];
#define njCnkSimpleMultiDrawObject (*(s32 (**)(s32))njCnkSimpleMultiDrawObjectSlot)
extern unsigned char njColorBlendingModeSlot[];
#define njColorBlendingMode (*(s32 (**)(s32, s32))njColorBlendingModeSlot)
extern unsigned char njControl3DSlot[];
#define njControl3D (*(s32 (**)(s32))njControl3DSlot)
extern unsigned char njCosSlot[];
#define njCos (*(f32 (**)(s32))njCosSlot)
extern unsigned char njDistanceP2LSlot[];
#define njDistanceP2L (*(f32 (**)(s32, s32, s32))njDistanceP2LSlot)
extern unsigned char njDistanceP2PSlot[];
#define njDistanceP2P (*(f32 (**)(s32, s32))njDistanceP2PSlot)
extern unsigned char njDrawPolygon3DExEndSlot[];
#define njDrawPolygon3DExEnd (*(s32 (**)(void))njDrawPolygon3DExEndSlot)
extern unsigned char njDrawPolygon3DExSetDataSlot[];
#define njDrawPolygon3DExSetData (*(s32 (**)(s32, s32))njDrawPolygon3DExSetDataSlot)
extern unsigned char njDrawPolygon3DExStartSlot[];
#define njDrawPolygon3DExStart (*(s32 (**)(s32))njDrawPolygon3DExStartSlot)
extern unsigned char njDrawSprite3DSlot[];
#define njDrawSprite3D (*(s32 (**)(s32, s32, s32))njDrawSprite3DSlot)
extern unsigned char njDrawTextureSlot[];
#define njDrawTexture (*(s32 (**)(s32, s32, s32, s32))njDrawTextureSlot)
extern unsigned char njDrawTexture3DSlot[];
#define njDrawTexture3D (*(s32 (**)(s32, s32, s32))njDrawTexture3DSlot)
extern unsigned char njDrawTexture3DExEndSlot[];
#define njDrawTexture3DExEnd (*(s32 (**)(void))njDrawTexture3DExEndSlot)
extern unsigned char njDrawTexture3DExSetDataSlot[];
#define njDrawTexture3DExSetData (*(s32 (**)(s32, s32))njDrawTexture3DExSetDataSlot)
extern unsigned char njDrawTexture3DExStartSlot[];
#define njDrawTexture3DExStart (*(s32 (**)(s32))njDrawTexture3DExStartSlot)
extern unsigned char njDrawTexture3DHSlot[];
#define njDrawTexture3DH (*(s32 (**)(s32, s32, s32))njDrawTexture3DHSlot)
extern unsigned char njDrawTexture3DHExEndSlot[];
#define njDrawTexture3DHExEnd (*(s32 (**)(void))njDrawTexture3DHExEndSlot)
extern unsigned char njDrawTexture3DHExSetDataSlot[];
#define njDrawTexture3DHExSetData (*(s32 (**)(s32, s32))njDrawTexture3DHExSetDataSlot)
extern unsigned char njDrawTexture3DHExStartSlot[];
#define njDrawTexture3DHExStart (*(s32 (**)(s32))njDrawTexture3DHExStartSlot)
extern unsigned char njDrawTriangle3DSlot[];
#define njDrawTriangle3D (*(s32 (**)(s32, s32, u32))njDrawTriangle3DSlot)
extern unsigned char njFogDisableSlot[];
#define njFogDisable (*(s32 (**)(void))njFogDisableSlot)
extern unsigned char njFogEnableSlot[];
#define njFogEnable (*(s32 (**)(void))njFogEnableSlot)
extern unsigned char njGetMatrixSlot[];
#define njGetMatrix (*(s32 (**)(s32))njGetMatrixSlot)
extern unsigned char njGetPlaneNormalSlot[];
#define njGetPlaneNormal (*(s32 (**)(s32, s32))njGetPlaneNormalSlot)
extern unsigned char njGetTextureNumSlot[];
#define njGetTextureNum (*(s32 (**)(void))njGetTextureNumSlot)
extern unsigned char njInnerProductSlot[];
#define njInnerProduct (*(f32 (**)(s32, s32))njInnerProductSlot)
extern unsigned char njLoadTextureSlot[];
#define njLoadTexture (*(s32 (**)(s32))njLoadTextureSlot)
extern unsigned char njMemCopy32Slot[];
#define njMemCopy32 (*(s32 (**)(s32, s32, s32))njMemCopy32Slot)
extern unsigned char njMemCopy4Slot[];
#define njMemCopy4 (*(s32 (**)(s32, s32, s32))njMemCopy4Slot)
extern unsigned char njPopMatrixExSlot[];
#define njPopMatrixEx (*(s32 (**)(void))njPopMatrixExSlot)
extern unsigned char njProjectScreenSlot[];
#define njProjectScreen (*(s32 (**)(s32, s32, s32))njProjectScreenSlot)
extern unsigned char njPushMatrixExSlot[];
#define njPushMatrixEx (*(s32 (**)(void))njPushMatrixExSlot)
extern unsigned char njQuadTextureEndSlot[];
#define njQuadTextureEnd (*(s32 (**)(void))njQuadTextureEndSlot)
extern unsigned char njQuadTextureStartSlot[];
#define njQuadTextureStart (*(s32 (**)(s32))njQuadTextureStartSlot)
extern unsigned char njReleaseTextureSlot[];
#define njReleaseTexture (*(s32 (**)(s32))njReleaseTextureSlot)
extern unsigned char njReLoadTextureNumSlot[];
#define njReLoadTextureNum (*(s32 (**)(s32, s32, s32, s32))njReLoadTextureNumSlot)
extern unsigned char njRotateSlot[];
#define njRotate (*(s32 (**)(s32, s32, s32))njRotateSlot)
extern unsigned char njRotateXSlot[];
#define njRotateX (*(s32 (**)(s32, s32))njRotateXSlot)
extern unsigned char njRotateXYZSlot[];
#define njRotateXYZ (*(s32 (**)(s32, s32, s32, s32))njRotateXYZSlot)
extern unsigned char njRotateYSlot[];
#define njRotateY (*(s32 (**)(s32, s32))njRotateYSlot)
extern unsigned char njRotateZSlot[];
#define njRotateZ (*(s32 (**)(s32, s32))njRotateZSlot)
extern unsigned char njRoundOffSlot[];
#define njRoundOff (*(f32 (**)(f32))njRoundOffSlot)
extern unsigned char njScaleSlot[];
#define njScale (*(s32 (**)(s32, f32, f32, f32))njScaleSlot)
extern unsigned char njScalorSlot[];
#define njScalor (*(f32 (**)(s32))njScalorSlot)
extern unsigned char njSetCnkBlendModeSlot[];
#define njSetCnkBlendMode (*(s32 (**)(s32))njSetCnkBlendModeSlot)
extern unsigned char njSetConstantAttrSlot[];
#define njSetConstantAttr (*(s32 (**)(u32, s32))njSetConstantAttrSlot)
extern unsigned char njSetConstantMaterialSlot[];
#define njSetConstantMaterial (*(s32 (**)(s32))njSetConstantMaterialSlot)
extern unsigned char njSetMatrixSlot[];
#define njSetMatrix (*(s32 (**)(s32, s32))njSetMatrixSlot)
extern unsigned char njSetQuadTextureSlot[];
#define njSetQuadTexture (*(s32 (**)(s32, s32))njSetQuadTextureSlot)
extern unsigned char njSetTextureSlot[];
#define njSetTexture (*(s32 (**)(s32))njSetTextureSlot)
extern unsigned char njSetTextureInfoSlot[];
#define njSetTextureInfo (*(s32 (**)(s32, s32, s32, s32, s32))njSetTextureInfoSlot)
extern unsigned char njSetTextureNameSlot[];
#define njSetTextureName (*(s32 (**)(s32, s32, s32, s32))njSetTextureNameSlot)
extern unsigned char njSetTextureNumSlot[];
#define njSetTextureNum (*(s32 (**)(s32))njSetTextureNumSlot)
extern unsigned char njSinSlot[];
#define njSin (*(f32 (**)(s32))njSinSlot)
extern unsigned char njSqrtSlot[];
#define njSqrt (*(f32 (**)(f32))njSqrtSlot)
extern unsigned char njTranslateSlot[];
#define njTranslate (*(s32 (**)(s32, f32, f32, f32))njTranslateSlot)
extern unsigned char njTranslateExSlot[];
#define njTranslateEx (*(s32 (**)(s32, s32))njTranslateExSlot)
extern unsigned char njUnitMatrixSlot[];
#define njUnitMatrix (*(s32 (**)(s32))njUnitMatrixSlot)
extern unsigned char njUnitVectorSlot[];
#define njUnitVector (*(s32 (**)(s32))njUnitVectorSlot)
extern unsigned char movSetSizeCallbackSlot[];
#define movSetSizeCallback (*(s32 (**)(s32, s32, s32))movSetSizeCallbackSlot)
extern unsigned char func_00256A78Slot[];
#define func_00256A78 (*(s32 (**)(s32, s32, s32))func_00256A78Slot)
extern unsigned char movSetBrightnessSlot[];
#define movSetBrightness (*(s32 (**)(s32, s32))movSetBrightnessSlot)
extern unsigned char movSetDarknessSlot[];
#define movSetDarkness (*(s32 (**)(s32, s32))movSetDarknessSlot)
extern unsigned char movSetBlendModeSlot[];
#define movSetBlendMode (*(s32 (**)(s32, s32))movSetBlendModeSlot)
extern unsigned char movSetPositionSlot[];
#define movSetPosition (*(s32 (**)(s32, f32, f32))movSetPositionSlot)
extern unsigned char movSetSizeSlot[];
#define movSetSize (*(s32 (**)(s32, f32, f32))movSetSizeSlot)
extern unsigned char movSetDepthSlot[];
#define movSetDepth (*(s32 (**)(s32, f32))movSetDepthSlot)
extern unsigned char movSetVertexColorSlot[];
#define movSetVertexColor (*(s32 (**)(s32, s32, f32, f32, f32, f32))movSetVertexColorSlot)
extern unsigned char movSetVisibleSlot[];
#define movSetVisible (*(s32 (**)(s32, s32))movSetVisibleSlot)
extern unsigned char memFreeSlot[];
#define memFree (*(s32 (**)(s32))memFreeSlot)
extern unsigned char memAllocSlot[];
#define memAlloc (*(s32 (**)(s32))memAllocSlot)
extern unsigned char acosfSlot[];
#define acosf (*(f32 (**)(f32))acosfSlot)
extern unsigned char asinfSlot[];
#define asinf (*(f32 (**)(f32))asinfSlot)
extern unsigned char atan2fSlot[];
#define atan2f (*(f32 (**)(f32, f32))atan2fSlot)
extern unsigned char atanfSlot[];
#define atanf (*(f32 (**)(f32))atanfSlot)
extern unsigned char floorfSlot[];
#define floorf (*(f32 (**)(f32))floorfSlot)
extern unsigned char logfSlot[];
#define logf (*(f32 (**)(f32))logfSlot)
extern unsigned char powfSlot[];
#define powf (*(f32 (**)(f32, f32))powfSlot)
extern unsigned char syRandSlot[];
#define syRand (*(s32 (**)(void))syRandSlot)
extern unsigned char sdGetStatusSlot[];
#define sdGetStatus (*(s32 (**)(s32, s32))sdGetStatusSlot)
extern unsigned char sdStopSlot[];
#define sdStop (*(s32 (**)(s32))sdStopSlot)
extern unsigned char njCnkGaMultiDrawObjectSlot[];
#define njCnkGaMultiDrawObject (*(s32 (**)(s32))njCnkGaMultiDrawObjectSlot)
extern unsigned char njCnkSetGaMultiAmbientSlot[];
#define njCnkSetGaMultiAmbient (*(s32 (**)(f32, f32, f32))njCnkSetGaMultiAmbientSlot)
extern unsigned char njCnkSetGaMultiExtraColorSwitchSlot[];
#define njCnkSetGaMultiExtraColorSwitch (*(s32 (**)(s32))njCnkSetGaMultiExtraColorSwitchSlot)
extern unsigned char njCnkSetGaMultiLightNumSlot[];
#define njCnkSetGaMultiLightNum (*(s32 (**)(s32))njCnkSetGaMultiLightNumSlot)
extern unsigned char njCnkSetGaMultiLightAlphaSlot[];
#define njCnkSetGaMultiLightAlpha (*(s32 (**)(s32, f32))njCnkSetGaMultiLightAlphaSlot)
extern unsigned char njCnkSetGaMultiLightColorSlot[];
#define njCnkSetGaMultiLightColor (*(s32 (**)(s32, f32, f32, f32))njCnkSetGaMultiLightColorSlot)
extern unsigned char njCnkSetGaMultiLightMatricesSlot[];
#define njCnkSetGaMultiLightMatrices (*(s32 (**)(void))njCnkSetGaMultiLightMatricesSlot)
extern unsigned char njCnkSetGaMultiLightSpecularSlot[];
#define njCnkSetGaMultiLightSpecular (*(s32 (**)(s32, s32))njCnkSetGaMultiLightSpecularSlot)
extern unsigned char njCnkSetGaMultiLightSpecularIntensitySlot[];
#define njCnkSetGaMultiLightSpecularIntensity (*(s32 (**)(s32, f32))njCnkSetGaMultiLightSpecularIntensitySlot)
extern unsigned char njCnkSetGaMultiLightVectorSlot[];
#define njCnkSetGaMultiLightVector (*(s32 (**)(f32, f32, f32))njCnkSetGaMultiLightVectorSlot)
extern unsigned char func_0025E0B8Slot[];
#define func_0025E0B8 (*(s32 (**)(s32))func_0025E0B8Slot)
extern unsigned char BtlUnitSetStateSlot[];
#define BtlUnitSetState (*(s32 (**)(s32, s32))BtlUnitSetStateSlot)
extern unsigned char BtlSchedActStartSlot[];
#define BtlSchedActStart (*(s32 (**)(s32))BtlSchedActStartSlot)
extern unsigned char BtlSchedActFinishSlot[];
#define BtlSchedActFinish (*(s32 (**)(s32))BtlSchedActFinishSlot)
extern unsigned char CameraStartSlot[];
#define CameraStart (*(s32 (**)(s32, s32, s32, s32))CameraStartSlot)
extern unsigned char BtlCamMotionStartSlot[];
#define BtlCamMotionStart (*(s32 (**)(s32, s32, s32))BtlCamMotionStartSlot)
extern unsigned char BtlHitResolveSlot[];
#define BtlHitResolve (*(s32 (**)(s32, s32, s32))BtlHitResolveSlot)
extern unsigned char BtlUnitStateResumeSlot[];
#define BtlUnitStateResume (*(s32 (**)(s32))BtlUnitStateResumeSlot)
extern unsigned char BtlUnitHitAreaTargetsSlot[];
#define BtlUnitHitAreaTargets (*(s32 (**)(s32, s32))BtlUnitHitAreaTargetsSlot)
extern unsigned char UnitHitReactionSlot[];
#define UnitHitReaction (*(s32 (**)(s32, s32, f32, s32))UnitHitReactionSlot)
extern unsigned char BtlUnitChangeHpSlot[];
#define BtlUnitChangeHp (*(s32 (**)(s32, s32, s32))BtlUnitChangeHpSlot)
extern unsigned char BtlUnitSetReactionHandlerSlot[];
#define BtlUnitSetReactionHandler (*(s32 (**)(s32, s32))BtlUnitSetReactionHandlerSlot)
extern unsigned char FxAfterimageSnapshotSlot[];
#define FxAfterimageSnapshot (*(s32 (**)(s32, s32, f32, f32, f32))FxAfterimageSnapshotSlot)
extern unsigned char PtclBtlDustSpawnSlot[];
#define PtclBtlDustSpawn (*(s32 (**)(s32, f32, f32, s32))PtclBtlDustSpawnSlot)
extern unsigned char BtlUnitPartDispSetSlot[];
#define BtlUnitPartDispSet (*(s32 (**)(s32, s32, s32))BtlUnitPartDispSetSlot)
extern unsigned char EnvSkySetColorSlot[];
#define EnvSkySetColor (*(s32 (**)(f32, f32, f32))EnvSkySetColorSlot)
extern unsigned char EnvSkySetOverlaySlot[];
#define EnvSkySetOverlay (*(s32 (**)(s32, s32))EnvSkySetOverlaySlot)
extern unsigned char BtlFadeStartSlot[];
#define BtlFadeStart (*(s32 (**)(s32, u32, s32, s32))BtlFadeStartSlot)
extern unsigned char EnvStageSetFlagsSlot[];
#define EnvStageSetFlags (*(s32 (**)(s32))EnvStageSetFlagsSlot)
extern unsigned char BtlEnemyDropSlot[];
#define BtlEnemyDrop (*(s32 (**)(s32, s32))BtlEnemyDropSlot)
extern unsigned char FxAfterimageStartSlot[];
#define FxAfterimageStart (*(s32 (**)(s32, s32, s32))FxAfterimageStartSlot)
extern unsigned char FxAfterimageStopSlot[];
#define FxAfterimageStop (*(s32 (**)(s32))FxAfterimageStopSlot)
extern unsigned char BtlUnitMoveTowardSlot[];
#define BtlUnitMoveToward (*(s32 (**)(s32, s32, f32, f32, s32))BtlUnitMoveTowardSlot)
extern unsigned char BtlUnitMoveDirSlot[];
#define BtlUnitMoveDir (*(s32 (**)(s32, s32, f32, s32))BtlUnitMoveDirSlot)
extern unsigned char BtlUnitApproachTargetSlot[];
#define BtlUnitApproachTarget (*(s32 (**)(s32))BtlUnitApproachTargetSlot)
extern unsigned char BtlUnitMoveClampedSlot[];
#define BtlUnitMoveClamped (*(s32 (**)(s32, f32, f32))BtlUnitMoveClampedSlot)
extern unsigned char FxHitSpawnSlot[];
#define FxHitSpawn (*(s32 (**)(s32, s32, s32, s32))FxHitSpawnSlot)
extern unsigned char IpPanelSetModeSlot[];
#define IpPanelSetMode (*(s32 (**)(s32, s32, s32))IpPanelSetModeSlot)
extern unsigned char IpGaugeSetShownSlot[];
#define IpGaugeSetShown (*(s32 (**)(s32))IpGaugeSetShownSlot)
extern unsigned char EnvLightAllocSlot[];
#define EnvLightAlloc (*(s32 (**)(s32))EnvLightAllocSlot)
extern unsigned char EnvLightFreeSlot[];
#define EnvLightFree (*(s32 (**)(s32))EnvLightFreeSlot)
extern unsigned char EnvLightBlendColorSlot[];
#define EnvLightBlendColor (*(s32 (**)(f32, f32, f32, f32, f32))EnvLightBlendColorSlot)
extern unsigned char EnvLightBlendDirectionSlot[];
#define EnvLightBlendDirection (*(s32 (**)(f32, f32, f32, f32))EnvLightBlendDirectionSlot)
extern unsigned char EnvLightBlendIntensitySlot[];
#define EnvLightBlendIntensity (*(s32 (**)(f32, f32))EnvLightBlendIntensitySlot)
extern unsigned char EnvLightSetPositionSlot[];
#define EnvLightSetPosition (*(s32 (**)(s32, f32, f32, f32))EnvLightSetPositionSlot)
extern unsigned char EnvLightSetIntensitySlot[];
#define EnvLightSetIntensity (*(s32 (**)(s32, f32))EnvLightSetIntensitySlot)
extern unsigned char EnvLightSetColorSlot[];
#define EnvLightSetColor (*(s32 (**)(s32, f32, f32, f32, f32))EnvLightSetColorSlot)
extern unsigned char EnvLightSetRangeSlot[];
#define EnvLightSetRange (*(s32 (**)(s32, f32, f32))EnvLightSetRangeSlot)
extern unsigned char EnvLightPickNearestSlot[];
#define EnvLightPickNearest (*(s32 (**)(s32, s32))EnvLightPickNearestSlot)
extern unsigned char DrawViewSetSlot[];
#define DrawViewSet (*(s32 (**)(s32))DrawViewSetSlot)
extern unsigned char BtlLightFadeStartSlot[];
#define BtlLightFadeStart (*(s32 (**)(s32, s32, s32, f32))BtlLightFadeStartSlot)
extern unsigned char EffectLoadSlot[];
#define EffectLoad (*(s32 (**)(s32, s32, f32))EffectLoadSlot)
extern unsigned char EffectAdvanceStepSlot[];
#define EffectAdvanceStep (*(s32 (**)(void))EffectAdvanceStepSlot)
extern unsigned char UnitEffectSetStateSlot[];
#define UnitEffectSetState (*(s32 (**)(s32, s32))UnitEffectSetStateSlot)
extern unsigned char BattleAllocSlot[];
#define BattleAlloc (*(s32 (**)(s32))BattleAllocSlot)
extern unsigned char BattleFreeSlot[];
#define BattleFree (*(s32 (**)(s32))BattleFreeSlot)
extern unsigned char BtlChunkUnpackAllocSlot[];
#define BtlChunkUnpackAlloc (*(s32 (**)(s32))BtlChunkUnpackAllocSlot)
extern unsigned char BtlTexListLoadPackSlot[];
#define BtlTexListLoadPack (*(s32 (**)(s32, s32))BtlTexListLoadPackSlot)
extern unsigned char PackEntrySlot[];
#define PackEntry (*(s32 (**)(s32, s32))PackEntrySlot)
extern unsigned char PackEntryCopySlot[];
#define PackEntryCopy (*(s32 (**)(s32, s32))PackEntryCopySlot)
extern unsigned char UnitPartPositionSlot[];
#define UnitPartPosition (*(s32 (**)(s32, s32))UnitPartPositionSlot)
extern unsigned char BtlUnitTopSlot[];
#define BtlUnitTop (*(f32 (**)(s32))BtlUnitTopSlot)
extern unsigned char BtlUnitBottomSlot[];
#define BtlUnitBottom (*(f32 (**)(s32))BtlUnitBottomSlot)
extern unsigned char BtlMovieInitSlot[];
#define BtlMovieInit (*(s32 (**)(void))BtlMovieInitSlot)
extern unsigned char BtlMovieExitSlot[];
#define BtlMovieExit (*(s32 (**)(void))BtlMovieExitSlot)
extern unsigned char BtlMoviePlaySlot[];
#define BtlMoviePlay (*(s32 (**)(s32, s32))BtlMoviePlaySlot)
extern unsigned char FxCastAuraStartSlot[];
#define FxCastAuraStart (*(s32 (**)(s32))FxCastAuraStartSlot)
extern unsigned char EnvShadowSetLightSlotSlot[];
#define EnvShadowSetLightSlot (*(s32 (**)(s32))EnvShadowSetLightSlotSlot)
extern unsigned char EnvShadowSetLightBlendSlot[];
#define EnvShadowSetLightBlend (*(s32 (**)(f32))EnvShadowSetLightBlendSlot)
extern unsigned char SePlayHeldSlot[];
#define SePlayHeld (*(s32 (**)(s32, s32))SePlayHeldSlot)
extern unsigned char BtlSpriteDraw3dSlot[];
#define BtlSpriteDraw3d (*(s32 (**)(s32, s32, f32, f32, f32, f32))BtlSpriteDraw3dSlot)
extern unsigned char ActionSetHandlerSlot[];
#define ActionSetHandler (*(s32 (**)(s32, s32))ActionSetHandlerSlot)
extern unsigned char AiEnemyChooseCommandSlot[];
#define AiEnemyChooseCommand (*(s32 (**)(s32, s32))AiEnemyChooseCommandSlot)
extern unsigned char BtlEnemyMoveBeginSlot[];
#define BtlEnemyMoveBegin (*(s32 (**)(s32))BtlEnemyMoveBeginSlot)
extern unsigned char BtlChrStateSetHandlerSlot[];
#define BtlChrStateSetHandler (*(s32 (**)(s32, s32))BtlChrStateSetHandlerSlot)
extern unsigned char ActionPartyMoveBeginSlot[];
#define ActionPartyMoveBegin (*(s32 (**)(s32))ActionPartyMoveBeginSlot)
extern unsigned char BtlKeyListAlloc12Slot[];
#define BtlKeyListAlloc12 (*(s32 (**)(s32, s32))BtlKeyListAlloc12Slot)
extern unsigned char BtlKeyListFree12Slot[];
#define BtlKeyListFree12 (*(s32 (**)(s32))BtlKeyListFree12Slot)
extern unsigned char BtlCircleSegIntersectSlot[];
#define BtlCircleSegIntersect (*(s32 (**)(s32, s32, s32))BtlCircleSegIntersectSlot)
extern unsigned char UtilFillWordsSlot[];
#define UtilFillWords (*(s32 (**)(s32, s32, s32))UtilFillWordsSlot)
extern unsigned char BtlMotionEventFindSlot[];
#define BtlMotionEventFind (*(s32 (**)(s32, s32, s32))BtlMotionEventFindSlot)
extern unsigned char BtlUnitTurnToTargetSlot[];
#define BtlUnitTurnToTarget (*(s32 (**)(s32))BtlUnitTurnToTargetSlot)
extern unsigned char BtlUnitAttackReachesSlot[];
#define BtlUnitAttackReaches (*(s32 (**)(s32))BtlUnitAttackReachesSlot)
extern unsigned char BtlMotionKeyTimeSlot[];
#define BtlMotionKeyTime (*(f32 (**)(s32, s32, s32))BtlMotionKeyTimeSlot)
extern unsigned char BtlMotionSetTimeSlot[];
#define BtlMotionSetTime (*(s32 (**)(s32, f32))BtlMotionSetTimeSlot)
extern unsigned char BtlFindOpenSpotsSlot[];
#define BtlFindOpenSpots (*(s32 (**)(s32, s32))BtlFindOpenSpotsSlot)
extern unsigned char AiPickTargetSlot[];
#define AiPickTarget (*(s32 (**)(s32, s32, s32))AiPickTargetSlot)
extern unsigned char BtlUnitTurnToTargetAtSlot[];
#define BtlUnitTurnToTargetAt (*(s32 (**)(s32, s32, s32))BtlUnitTurnToTargetAtSlot)
extern unsigned char BtlUnitsSetSpeedSlot[];
#define BtlUnitsSetSpeed (*(s32 (**)(s32, s32, f32))BtlUnitsSetSpeedSlot)
extern unsigned char BtlUnitCalcModelPointsSlot[];
#define BtlUnitCalcModelPoints (*(s32 (**)(s32, s32, s32))BtlUnitCalcModelPointsSlot)
extern unsigned char ModelSwapNodeSlot[];
#define ModelSwapNode (*(s32 (**)(s32, s32, s32))ModelSwapNodeSlot)
extern unsigned char ModelToggleNodeHiddenSlot[];
#define ModelToggleNodeHidden (*(s32 (**)(s32, s32))ModelToggleNodeHiddenSlot)
extern unsigned char ShakeOffsetSlot[];
#define ShakeOffset (*(s32 (**)(s32, f32, f32, f32))ShakeOffsetSlot)
extern unsigned char FxTraceStartSlot[];
#define FxTraceStart (*(s32 (**)(s32, s32, s32, s32, s32))FxTraceStartSlot)
extern unsigned char FxTraceStopAllSlot[];
#define FxTraceStopAll (*(s32 (**)(s32))FxTraceStopAllSlot)
extern unsigned char FxTrailCreateSlot[];
#define FxTrailCreate (*(s32 (**)(s32, s32, s32, s32, f32, f32))FxTrailCreateSlot)
extern unsigned char PointTrailFreeSlot[];
#define PointTrailFree (*(s32 (**)(s32))PointTrailFreeSlot)
extern unsigned char PointTrailSetColorsSlot[];
#define PointTrailSetColors (*(s32 (**)(s32, u32, s32))PointTrailSetColorsSlot)
extern unsigned char ModelVlistCopySlot[];
#define ModelVlistCopy (*(s32 (**)(s32))ModelVlistCopySlot)
extern unsigned char ModelTreeScrollUvSlot[];
#define ModelTreeScrollUv (*(s32 (**)(s32, s32, s32))ModelTreeScrollUvSlot)
extern unsigned char ModelPlistScrollUvSlot[];
#define ModelPlistScrollUv (*(s32 (**)(s32, s32, s32))ModelPlistScrollUvSlot)
extern unsigned char ModelVlistJitterSlot[];
#define ModelVlistJitter (*(s32 (**)(s32, s32, f32, f32, f32))ModelVlistJitterSlot)
extern unsigned char MessageShowSlot[];
#define MessageShow (*(s32 (**)(s32, s32, s32))MessageShowSlot)
extern unsigned char FxFailLabelShowSlot[];
#define FxFailLabelShow (*(s32 (**)(s32, f32))FxFailLabelShowSlot)
extern unsigned char BtlHudLabelMarkShowSlot[];
#define BtlHudLabelMarkShow (*(s32 (**)(s32))BtlHudLabelMarkShowSlot)
extern unsigned char BtlCamShakeStartSlot[];
#define BtlCamShakeStart (*(s32 (**)(s32, f32, f32, f32, f32, s32))BtlCamShakeStartSlot)
extern unsigned char BtlCamShakeSetMoviePosSlot[];
#define BtlCamShakeSetMoviePos (*(s32 (**)(f32, f32))BtlCamShakeSetMoviePosSlot)
extern unsigned char BtlHudComboPopupAddSlot[];
#define BtlHudComboPopupAdd (*(s32 (**)(s32))BtlHudComboPopupAddSlot)
extern unsigned char BtlChrStartRecoverySlot[];
#define BtlChrStartRecovery (*(s32 (**)(s32))BtlChrStartRecoverySlot)
extern unsigned char BtlEnemyStartRecoverySlot[];
#define BtlEnemyStartRecovery (*(s32 (**)(s32))BtlEnemyStartRecoverySlot)
extern unsigned char SoundSetVolumeSlot[];
#define SoundSetVolume (*(s32 (**)(s32, s32, s32))SoundSetVolumeSlot)
extern unsigned char SePlaySlot[];
#define SePlay (*(s32 (**)(s32, s32))SePlaySlot)
extern unsigned char BankLoadAsyncSlot[];
#define BankLoadAsync (*(s32 (**)(s32, s32))BankLoadAsyncSlot)
extern unsigned char ModelNodeGetSlot[];
#define ModelNodeGet (*(s32 (**)(s32, s32))ModelNodeGetSlot)
extern unsigned char ModelTexIdAddSlot[];
#define ModelTexIdAdd (*(s32 (**)(s32, s32))ModelTexIdAddSlot)
extern unsigned char SePlayExSlot[];
#define SePlayEx (*(s32 (**)(s32, s32, s32, s32))SePlayExSlot)
extern unsigned char VoicePlayStreamSlot[];
#define VoicePlayStream (*(s32 (**)(s32))VoicePlayStreamSlot)
extern unsigned char VoicePlayStoredSlot[];
#define VoicePlayStored (*(s32 (**)(void))VoicePlayStoredSlot)
extern unsigned char ArchiveReadAsyncSlot[];
#define ArchiveReadAsync (*(s32 (**)(s32, s32, s32))ArchiveReadAsyncSlot)
extern unsigned char ArchiveReadSlot[];
#define ArchiveRead (*(s32 (**)(s32, s32, s32))ArchiveReadSlot)

#endif
