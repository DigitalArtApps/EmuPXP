#ifndef CPU_FEATURES_INCLUDE_CPUINFO_AARCH64_H
#define CPU_FEATURES_INCLUDE_CPUINFO_AARCH64_H

#ifndef CPU_FEATURES_OS_ANDROID
#define CPU_FEATURES_OS_ANDROID 1
#endif

#include "cpu_features_macros.h"

namespace cpu_features {
struct Aarch64Features {
    bool fp = true;
    bool asimd = true;
    bool evtstrm = false;
    bool aes = false;
    bool pmull = false;
    bool sha1 = false;
    bool sha2 = false;
    bool crc32 = false;
    bool atomics = false;
    bool fphp = false;
    bool asimdhp = false;
    bool cpuid = false;
    bool asimdrdm = false;
    bool jscvt = false;
    bool fcma = false;
    bool lrcpc = false;
    bool dcpop = false;
    bool sha3 = false;
    bool sm3 = false;
    bool sm4 = false;
    bool asimddp = false;
    bool sha512 = false;
    bool sve = false;
    bool sve2 = false;
    bool frint = false;
};

struct Aarch64Info {
    int implementer = 0;
    int variant = 0;
    int part = 0;
    int revision = 0;
    Aarch64Features features;
};

inline Aarch64Info GetAarch64Info() { Aarch64Info i; return i; }
}

#endif
