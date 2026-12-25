// Imported from doldecomp/ogws (CC0), include/homebuttonMiniLib/HBMApi.h
#ifndef HOME_BUTTON_MINI_LIB_API_H
#define HOME_BUTTON_MINI_LIB_API_H
#ifdef __cplusplus
extern "C" {
#endif

#include <homebuttonMiniLib/HBMTypes.h>

void HBMCreate(const HBMDataInfo* pHBInfo);
void HBMDelete();
void HBMInit();

HBMSelectBtnNum HBMCalc(const HBMControllerData* pController);
void HBMDraw();

void HBMSetAdjustFlag(BOOL flag);
void HBMStartBlackOut();
void HBMSetBlackOutColor(u8 r, u8 g, u8 b);

HBMSelectBtnNum HBMGetSelectBtnNum();
BOOL HBMIsReassignedControllers();

void HBMCreateSound(const char* pPath, void* pMemSound, u32 memSize);
void HBMDeleteSound();
void HBMUpdateSound();

#ifdef __cplusplus
}
#endif
#endif
