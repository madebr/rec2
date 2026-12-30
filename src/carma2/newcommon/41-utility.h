/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_41_UTILITY_H
#define GUARD_41_UTILITY_H

#include "brender/br_types.h"
#include "c2_hooks.h"
#include "rec2_types.h"

extern char* gMisc_strings[300];
extern char gCurrent_load_directory[256];
extern br_vector3 gBR_VECTOR3_00661678;
extern tMaterial_exception* gMaterial_exceptions;

extern br_error C2_HOOK_FASTCALL DRBrEnd(void);

extern void C2_HOOK_FASTCALL Uppercaseificate(char* dest, const char* src);

extern int C2_HOOK_FASTCALL CheckQuit(void);

extern double C2_HOOK_FASTCALL sqr(double pN);

extern int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB);

extern int C2_HOOK_FASTCALL PercentageChance(int pC);

extern int C2_HOOK_FASTCALL IRandomPosNeg(int pN);

extern float C2_HOOK_STDCALL FRandomBetween(float pA, float pB);

extern float C2_HOOK_STDCALL FRandomPosNeg(float pN);

extern br_scalar C2_HOOK_STDCALL SRandomBetween(br_scalar pA, br_scalar pB);

extern br_scalar C2_HOOK_STDCALL SRandomPosNeg(br_scalar pN);

extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);

extern float C2_HOOK_STDCALL tandeg(float pAngle);

extern tU32 C2_HOOK_FASTCALL GetFileLength(FILE* pF);

extern br_pixelmap* C2_HOOK_FASTCALL DRPixelmapAllocate(br_uint_8 pType, br_uint_16 pW, br_uint_16 pH, void* pPixels, int pFlags);

extern br_pixelmap* C2_HOOK_FASTCALL DRPixelmapAllocateSub(br_pixelmap* pPm, br_uint_16 pX, br_uint_16 pY, br_uint_16 pW, br_uint_16 pH);

extern br_pixelmap* C2_HOOK_FASTCALL DRImageLoad(const char* pPath);

extern br_pixelmap* C2_HOOK_FASTCALL DRPixelmapLoad(char* pFile_name);

extern void C2_HOOK_FASTCALL SepDirAndFilename(const char* path, char* dirPath, char* stemPath);

extern int C2_HOOK_FASTCALL DRLoadMultiplePix(char* pName, br_pixelmap** pMaps, int pCapacity);

extern int C2_HOOK_FASTCALL DRPixelmapLoadMany(const char* texturePathNoExt, br_pixelmap** pixelmaps, size_t capacity);

extern void C2_HOOK_FASTCALL WaitFor(tU32);

extern intptr_t C2_HOOK_FASTCALL DRActorEnumRecurse(br_actor* pActor, br_actor_enum_cbfn* callback, void* pContext);

extern intptr_t C2_HOOK_CDECL CompareActorID(br_actor* pActor, void* pArg);

extern br_actor* C2_HOOK_FASTCALL DRActorFindRecurse(br_actor* pSearch_root, const char* pName);

extern br_uint_32 C2_HOOK_FASTCALL DRActorEnumRecurseWithMat(br_actor* pActor, br_material* pMat, recurse_with_mat_cbfn* pCall_back, void* pArg);

extern br_uint_32 C2_HOOK_FASTCALL DRActorEnumRecurseWithTrans(br_actor* pActor, br_matrix34* pMatrix, recurse_with_trans_cbfn* pCall_back, void* pArg);

extern intptr_t C2_HOOK_FASTCALL DRActorEnumRecurseWithSnart(br_actor* pActor, br_matrix34* pMat, tDRActorEnumRecurseWithSnart_cbfn* pCallback, void* pContext);

extern int C2_HOOK_FASTCALL sign(int pNumber);

extern float C2_HOOK_FASTCALL fsign(float pValue);

extern FILE* C2_HOOK_FASTCALL OpenUniqueFileB(char* pPrefix, char* pExtension);

extern void C2_HOOK_FASTCALL PrintScreenFile(FILE* pF);

#ifdef REC2_HW
extern void C2_HOOK_FASTCALL PrintScreenFile16(FILE* pF);
#endif

extern tU32 C2_HOOK_FASTCALL GetTotalTime(void);

extern tU32 C2_HOOK_FASTCALL GetRaceTime(void);

extern void C2_HOOK_FASTCALL AddLostTime(tU32 pLost_time);

extern void C2_HOOK_FASTCALL AssertThisTimeAsCurrentTime(void);

extern void C2_HOOK_FASTCALL TimerString(tU32 pTime, char* pStr, undefined4 pArg3, int pFudge_colon, int pFloat);

extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);

extern void C2_HOOK_FASTCALL CopyMiscString(int pIndex, char* pDestination);

extern int C2_HOOK_FASTCALL Flash(tU32 pPeriod, tU32* pLast_change, int* pCurrent_state);

extern void C2_HOOK_FASTCALL MaterialCopy(br_material* pDestination, const br_material* pSource);

extern double C2_HOOK_FASTCALL RGBDifferenceSqr(tRGB_colour* pColour_1, tRGB_colour* pColour_2);

extern int C2_HOOK_FASTCALL FindBestMatch(tRGB_colour* pRGB_colour, br_pixelmap* pPalette);

extern void C2_HOOK_FASTCALL BuildShadeTablePath(char* pThe_path, int pR, int pG, int pB);

extern br_pixelmap* C2_HOOK_FASTCALL LoadGeneratedShadeTable(int pR, int pG, int pB);

extern void C2_HOOK_FASTCALL SaveGeneratedShadeTable(br_pixelmap* pThe_table, int pR, int pG, int pB);

extern br_pixelmap* C2_HOOK_FASTCALL GenerateShadeTable(int pHeight, br_pixelmap* pPalette, int pRed_mix, int pGreen_mix, int pBlue_mix, float pQuarter, float pHalf, float pThree_quarter);

extern br_pixelmap* C2_HOOK_FASTCALL GenerateDarkenedShadeTable(int pHeight, br_pixelmap* pPalette, int pRed_mix, int pGreen_mix, int pBlue_mix, float pQuarter, float pHalf, float pThree_quarter, br_scalar pDarken);

extern void C2_HOOK_FASTCALL PossibleService(void);

extern void C2_HOOK_FASTCALL DRMatrix34TApplyP(br_vector3* pA, const br_vector3* pB, const br_matrix34* pC);

extern void C2_HOOK_FASTCALL DRPixelmapRectangleCopy(br_pixelmap* dst, br_int_16 dx, br_int_16 dy, br_pixelmap* src, br_int_16 sx, br_int_16 sy, br_uint_16 w, br_uint_16 h);

extern int C2_HOOK_FASTCALL NormalSideOfPlane(br_vector3* pPoint, br_vector3* pNormal, br_scalar pD);

extern br_material* C2_HOOK_FASTCALL DRMaterialClone(br_material* pMaterial, int pSet_identifier);

extern int C2_HOOK_FASTCALL DRStricmp(const char* p1, const char* p2);

extern void C2_HOOK_FASTCALL DRstrupr(char* s);

extern void C2_HOOK_FASTCALL DRstrlwr(char* s);

int C2_HOOK_FASTCALL PDCheckDriveExists(const char* pThe_path);

extern br_actor* C2_HOOK_FASTCALL CloneActor(br_actor* pActor);

extern void C2_HOOK_FASTCALL CalcActorGlobalPos(br_vector3* pResult, br_actor* pActor);

extern float C2_HOOK_STDCALL frac(float pN);

extern intptr_t C2_HOOK_CDECL FindMaterialCB(br_actor* pActor, void* data);

extern br_material* C2_HOOK_FASTCALL FindMaterial(const char* pName, br_actor* pActor, int pRecursive);

extern void C2_HOOK_FASTCALL GetBlendTableName(int pPercent, char* pDest);

extern void C2_HOOK_FASTCALL BlendifyMaterialTablishly(br_material* pMaterial, int pPercent);

extern void C2_HOOK_FASTCALL BlendifyMaterialPrimitively(br_material* pMaterial, int pPercent);

extern void C2_HOOK_FASTCALL BlendifyMaterial(br_material* pMaterial, int pPercent);

extern void C2_HOOK_FASTCALL DRModelUpdateAndKevificateMaterials(br_model* pModel, br_uint_16 pFlags);

extern int C2_HOOK_FASTCALL DRModelUpdateDeluxTurbo(br_actor* pActor, br_model* pModel, br_uint_16 pFlags);

extern br_scalar C2_HOOK_FASTCALL DistanceFromFace(const br_vector3* pPoint, const tFace_ref* pFace);

extern void C2_HOOK_FASTCALL DRBoundsCopy(br_bounds3* pDest, const br_bounds3* pSrc);

extern int C2_HOOK_FASTCALL TestForNan(const float* f);

extern int C2_HOOK_FASTCALL DRVector2TestForNan(const br_vector2* pVector);

extern int C2_HOOK_FASTCALL DRVector3TestForNan(const br_vector3* pV);

extern int C2_HOOK_FASTCALL DRVector4TestForNan(const float* pV);

extern void C2_HOOK_FASTCALL DRScaleModel(br_model* pModel, float pScale);

extern float C2_HOOK_FASTCALL DistanceFromFaceND(const br_vector3* pP, const br_vector3* pN, br_scalar pF);

extern int C2_HOOK_FASTCALL DRVector3NonZero(const br_vector3* pV);

extern void C2_HOOK_FASTCALL DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2);

extern tU16 C2_HOOK_FASTCALL DRScalarToU16(float pValue, float pMin, float pMax);

extern br_scalar C2_HOOK_FASTCALL DRU16ToScalar(tU16 pValue, float pMin, float pMax);

extern void C2_HOOK_FASTCALL CompressVector3(tCompressed_vector3* pDest, const br_vector3* pSrc, float pMin, float pMax);

extern void C2_HOOK_FASTCALL ExpandVector3(br_vector3* pDest, const tCompressed_vector3 *pSrc, float pMin, float pMax);

extern void C2_HOOK_FASTCALL CompressMatrix34(tCompressed_matrix3* pCompressed_matrix3, int* pInactive, const br_matrix34* pMatrix);

extern void C2_HOOK_FASTCALL ExpandMatrix34(br_matrix34* pMatrix, const tCompressed_matrix3* pCompressed, int pInactive);

#ifdef REC2_HW
extern void C2_HOOK_FASTCALL PossibleLock(int pValue);

extern int C2_HOOK_FASTCALL PossibleUnlock(int pValue);
#endif

extern tU16 C2_HOOK_FASTCALL PaletteEntry16Bit(br_pixelmap* pPal, int pEntry);

extern tU16 C2_HOOK_FASTCALL Colour24BitTo16Bit(br_colour pColour);

extern br_pixelmap* C2_HOOK_FASTCALL PaletteOf16Bits(br_pixelmap* pSrc);

extern void C2_HOOK_FASTCALL Copy8BitTo16Bit(br_pixelmap* pDst, br_pixelmap* pSrc, br_pixelmap* pPalette);

extern void C2_HOOK_FASTCALL DRPixelmapCopy(br_pixelmap* dst, br_pixelmap* src);

#ifdef REC2_HW
extern tMaterial_exception* C2_HOOK_FASTCALL FindExceptionInList(const char* pIdentifier, tMaterial_exception* pList);
#endif

extern void C2_HOOK_FASTCALL NobbleNonzeroBlacks(br_pixelmap* pPalette);

extern void C2_HOOK_FASTCALL GlorifyMaterial(br_material** pMaterials, int pCount, tRendererShadingType pShading);

extern int C2_HOOK_FASTCALL FindBestColourMatch(br_colour pColour);

extern br_actor* C2_HOOK_FASTCALL CreateBoundsActor(br_actor* pParent, const br_bounds* pBounds);

extern void C2_HOOK_FASTCALL DisposeActorAndModel(br_actor* pActor);

extern void C2_HOOK_FASTCALL WhitenVertexRGB(br_model** pModels, int pCount);

extern void C2_HOOK_FASTCALL BRPM_convert(br_pixelmap* pMap, int pPixel_type);

extern void C2_HOOK_FASTCALL PrintScreen(void);

extern intptr_t C2_HOOK_CDECL DumpVisibleActorsCB(br_actor* pActor, void* pData);

extern const char* C2_HOOK_FASTCALL GetActorRenderStyleString(br_actor* pActor);

extern tU32 C2_HOOK_FASTCALL FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(br_pixelmap* pm, tU32 red, tU32 grn, tU32 blu, tU32 alp);

// GetBlenficatiousnessOfMaterialTablishly

// GetBlenficatiousnessOfMaterialPrimitively

extern int C2_HOOK_FASTCALL GetBlenficatiousnessOfMaterial(br_material* pMaterial);

extern char* C2_HOOK_FASTCALL MungeCommas(int pValue);

extern void C2_HOOK_FASTCALL MungeMetaCharacters(char* pText, char pMeta, const char* pRepl);

extern void C2_HOOK_FASTCALL MungeMetaCharactersChar(char* pText, char pMeta, char pChar);

extern void C2_HOOK_FASTCALL MungeMetaCharactersNum(char* pText, char pMeta, int pNum);

extern void C2_HOOK_FASTCALL DrPixelmapRectangleCopyPossibleLock(br_pixelmap* dst, br_int_16 dx, br_int_16 dy, br_pixelmap* src, br_int_16 sx, br_int_16 sy, br_int_16 w, br_int_16 h);

extern void C2_HOOK_FASTCALL DRPixelmapRectangleFill(br_pixelmap* dst, br_int_16 x, br_int_16 y, br_uint_16 w, br_uint_16 h, br_uint_32 colour);

extern void C2_HOOK_FASTCALL PixelmapSwapByteOrder(br_pixelmap* pMap);

extern void C2_HOOK_FASTCALL ConvertRGB565ToARGB1555(br_uint_16* pPixel);

extern void C2_HOOK_FASTCALL ConvertARGB4444ToARGB1555(br_uint_16* pPixel);

extern void C2_HOOK_FASTCALL EnsurePixelmapAllowed(br_pixelmap* pMap, undefined4 pArg2);

#endif // GUARD_41_UTILITY_H
