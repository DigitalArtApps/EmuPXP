#include "Common/VR/PPSSPPVR.h"
#include "Common/VR/VRVulkan.h"

bool IsVREnabled() { return false; }
void InitVROnAndroid(void* vm, void* activity, const char* system, int version, const char* name) {}
void ShutdownVR() {}
void GetVRResolutionPerEye(int* width, int* height) { if (width) *width = 0; if (height) *height = 0; }
void SetVRCallbacks(void(*axis)(const AxisInput *axis, size_t count), bool(*key)(const KeyInput &key), void(*touch)(const TouchInput &touch)) {}

void SetVRAppMode(VRAppMode mode) {}
void UpdateVRInput(bool haptics, float dp_xscale, float dp_yscale) {}
bool UpdateVRAxis(const AxisInput *axes, size_t count) { return false; }
bool UpdateVRKeys(const KeyInput &key) { return false; }

void PreprocessVulkanStepVR(VKRStep *step) {}
void SetVRCompat(VRCompatFlag flag, long value) {}

bool StartVRRender() { return false; }
bool GetVRMouseCursorRect(int *x, int *y, int *w, int *h) { return false; }
int GetVRPassesCount() { return 1; }
bool IsPassthroughSupported() { return false; }
bool IsBigScreenVRMode() { return false; }
bool IsFlatVRGame() { return true; }
bool IsFlatVRScene() { return true; }
bool IsGameVRScene() { return false; }
bool IsImmersiveVRMode() { return false; }
bool Is2DVRObject(float* projMatrix, bool ortho) { return false; }
void UpdateVRParams(float* projMatrix) {}
void UpdateVRProjection(float* projMatrix, float* output) {}
void UpdateVRView(float* leftEye, float* rightEye) {}
void UpdateVRViewMatrices() {}

bool VR_VulkanUnsupported() { return true; }
