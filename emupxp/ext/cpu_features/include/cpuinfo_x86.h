#ifndef CPU_FEATURES_INCLUDE_CPUINFO_X86_H
#define CPU_FEATURES_INCLUDE_CPUINFO_X86_H

#ifndef CPU_FEATURES_OS_ANDROID
#define CPU_FEATURES_OS_ANDROID 1
#endif

#include "cpu_features_macros.h"

namespace cpu_features {
enum X86Microarchitecture {
    X86_UNKNOWN,
    INTEL_ATOM_BNL,
    INTEL_ATOM_SMT,
    INTEL_ATOM_GMT,
    INTEL_ATOM_GMT_PLUS,
    INTEL_ATOM_TMT
};
struct X86Features {
    bool sse = true;
    bool sse2 = true;
    bool sse3 = true;
    bool ssse3 = true;
    bool sse4_1 = true;
    bool sse4_2 = true;
    bool sse4a = false;
    bool avx = false;
    bool avx2 = false;
    bool fma3 = false;
    bool fma4 = false;
    bool f16c = false;
    bool aes = false;
    bool sha = false;
    bool movbe = false;
    bool lzcnt = false;
    bool rtm = false;
    bool bmi1 = false;
    bool bmi2 = false;
    bool popcnt = false;
    bool pclmulqdq = false;
    bool avx512f = false;
};
struct X86Info {
    int family = 6;
    char brand_string[48] = {0};
    X86Features features;
};
inline X86Info GetX86Info() { X86Info i; return i; }
inline X86Microarchitecture GetX86Microarchitecture(const X86Info*) { return X86_UNKNOWN; }
}

#endif
