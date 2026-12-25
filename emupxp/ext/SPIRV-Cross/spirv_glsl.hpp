#ifndef SPIRV_CROSS_GLSL_HPP
#define SPIRV_CROSS_GLSL_HPP

#include "spirv_cross.hpp"

namespace spirv_cross {
    struct CompilerGLSL {
        CompilerGLSL(std::vector<unsigned int>) {}
        CompilerGLSL() {}
        virtual ~CompilerGLSL() = default;

        ShaderResources get_shader_resources() { return {}; }
        struct Options {
            int version = 100;
            bool es = true;
            bool vulnerability_suppressions = false;
            bool enable_420pack_extension = false;
        };
        Options get_common_options() { return {}; }
        void set_common_options(const Options&) {}
        unsigned get_decoration(uint32_t, spv::Decoration) { return 0; }
        void set_decoration(uint32_t, spv::Decoration, unsigned) {}
        void unset_decoration(uint32_t, spv::Decoration) {}
        virtual std::string compile() { return ""; }
    };

    struct CompilerHLSL : public CompilerGLSL {
        CompilerHLSL(std::vector<unsigned int> v) : CompilerGLSL(v) {}
        struct Options {
            int shader_model = 50;
        };
        Options get_hlsl_options() { return {}; }
        void set_hlsl_options(const Options&) {}
    };
}

#endif
