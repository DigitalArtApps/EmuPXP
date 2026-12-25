#include "LibretroVR.h"

namespace Libretro {
    void SetVRMode(VRMode mode) {}
    void UpdateVR() {}
    void DestroyVR() {}
    bool VRActive() { return false; }
    bool VRRequested() { return false; }
    void GetVRView(int eye, XrView *view) {}
    bool VRCanvasActive() { return false; }
    float VRCanvasAspect() { return 1.0f; }
    void GetVRCanvasMatrix(int eye, float *mvp) {}
}
