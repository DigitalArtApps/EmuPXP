#ifndef CPU_FEATURES_INCLUDE_CPUINFO_ARM_H
#define CPU_FEATURES_INCLUDE_CPUINFO_ARM_H

#ifndef CPU_FEATURES_OS_ANDROID
#define CPU_FEATURES_OS_ANDROID 1
#endif

#include "cpu_features_macros.h"

namespace cpu_features {
struct ArmFeatures {
    bool vfp = true;
    bool vfpv3 = true;
    bool neon = true;
};
struct ArmInfo {
    ArmFeatures features;
};
inline ArmInfo GetArmInfo() { ArmInfo i; return i; }
}

#endif
