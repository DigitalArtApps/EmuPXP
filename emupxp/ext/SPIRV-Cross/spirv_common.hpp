#ifndef SPIRV_CROSS_COMMON_HPP
#define SPIRV_CROSS_COMMON_HPP

#include <vector>
#include <string>
#include "spirv.hpp"

namespace spirv_cross {
    typedef unsigned int uint32_t;
    struct Resource {
        uint32_t id = 0;
        std::string name;
    };
    struct ShaderResources {
        std::vector<Resource> stage_inputs, stage_outputs, uniform_buffers, separate_images, separate_samplers, sampled_images;
    };
}

#endif
