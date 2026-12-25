#ifndef ARMIPS_CORE_ASSEMBLER_H
#define ARMIPS_CORE_ASSEMBLER_H

#include <string>
#include <stdint.h>

struct LabelDefinition {
    std::string name;
    uint32_t value = 0;
};

inline std::string Identifier(const std::string& name) {
    return name;
}

#endif
