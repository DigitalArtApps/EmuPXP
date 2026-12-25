#ifndef GLSLANG_TO_SPV_H
#define GLSLANG_TO_SPV_H

#include <vector>
#include <string>

enum EShMessages {
    EShMsgDefault = 0,
    EShMsgSpvRules = 1,
    EShMsgVulkanRules = 2
};

enum EProfile {
    ECoreProfile = 0,
    ECompatibilityProfile = 1,
    EEsProfile = 2
};

enum EShLanguage {
    EShLangVertex = 0,
    EShLangTessControl = 1,
    EShLangTessEvaluation = 2,
    EShLangGeometry = 3,
    EShLangFragment = 4,
    EShLangCompute = 5
};

struct TLimits {
    int nonInductiveForLoops = 1;
    int whileLoops = 1;
    int doWhileLoops = 1;
    int generalUniformIndexing = 1;
    int generalAttributeMatrixVectorIndexing = 1;
    int generalVaryingIndexing = 1;
    int generalSamplerIndexing = 1;
    int generalVariableIndexing = 1;
    int generalConstantMatrixVectorIndexing = 1;
};

struct TBuiltInResource {
    int maxLights = 8;
    int maxClipPlanes = 6;
    int maxTextureUnits = 8;
    int maxTextureCoords = 8;
    int maxVertexAttribs = 16;
    int maxVertexUniformComponents = 4096;
    int maxVaryingFloats = 60;
    int maxVertexTextureImageUnits = 32;
    int maxCombinedTextureImageUnits = 80;
    int maxTextureImageUnits = 32;
    int maxFragmentUniformComponents = 4096;
    int maxDrawBuffers = 8;
    int maxVertexUniformVectors = 128;
    int maxVaryingVectors = 8;
    int maxFragmentUniformVectors = 16;
    int maxVertexOutputVectors = 16;
    int maxFragmentInputVectors = 15;
    int minProgramTexelOffset = -8;
    int maxProgramTexelOffset = 7;
    int maxClipDistances = 8;
    int maxComputeWorkGroupCountX = 65535;
    int maxComputeWorkGroupCountY = 65535;
    int maxComputeWorkGroupCountZ = 65535;
    int maxComputeWorkGroupSizeX = 1024;
    int maxComputeWorkGroupSizeY = 1024;
    int maxComputeWorkGroupSizeZ = 64;
    int maxComputeUniformComponents = 1024;
    int maxComputeTextureImageUnits = 16;
    int maxComputeImageUniforms = 8;
    int maxComputeAtomicCounters = 8;
    int maxComputeAtomicCounterBuffers = 1;
    int maxVaryingComponents = 60;
    int maxVertexOutputComponents = 64;
    int maxGeometryInputComponents = 64;
    int maxGeometryOutputComponents = 128;
    int maxFragmentInputComponents = 128;
    int maxImageUnits = 8;
    int maxCombinedImageUnitsAndFragmentOutputs = 8;
    int maxCombinedShaderOutputResources = 8;
    int maxImageSamples = 0;
    int maxVertexImageUniforms = 0;
    int maxTessControlImageUniforms = 0;
    int maxTessEvaluationImageUniforms = 0;
    int maxGeometryImageUniforms = 0;
    int maxFragmentImageUniforms = 8;
    int maxCombinedImageUniforms = 8;
    int maxGeometryTextureImageUnits = 16;
    int maxGeometryOutputVertices = 256;
    int maxGeometryTotalOutputComponents = 1024;
    int maxGeometryUniformComponents = 1024;
    int maxGeometryVaryingComponents = 64;
    int maxTessControlInputComponents = 128;
    int maxTessControlOutputComponents = 128;
    int maxTessControlTextureImageUnits = 16;
    int maxTessControlUniformComponents = 1024;
    int maxTessControlTotalOutputComponents = 4096;
    int maxTessEvaluationInputComponents = 128;
    int maxTessEvaluationOutputComponents = 128;
    int maxTessEvaluationTextureImageUnits = 16;
    int maxTessEvaluationUniformComponents = 1024;
    int maxTessPatchComponents = 120;
    int maxPatchVertices = 32;
    int maxTessGenLevel = 64;
    int maxViewports = 16;
    int maxVertexAtomicCounters = 0;
    int maxTessControlAtomicCounters = 0;
    int maxTessEvaluationAtomicCounters = 0;
    int maxGeometryAtomicCounters = 0;
    int maxFragmentAtomicCounters = 8;
    int maxCombinedAtomicCounters = 8;
    int maxAtomicCounterBindings = 1;
    int maxVertexAtomicCounterBuffers = 0;
    int maxTessControlAtomicCounterBuffers = 0;
    int maxTessEvaluationAtomicCounterBuffers = 0;
    int maxGeometryAtomicCounterBuffers = 0;
    int maxFragmentAtomicCounterBuffers = 1;
    int maxCombinedAtomicCounterBuffers = 1;
    int maxAtomicCounterBufferSize = 16384;
    int maxTransformFeedbackBuffers = 4;
    int maxTransformFeedbackInterleavedComponents = 64;
    int maxCullDistances = 8;
    int maxCombinedClipAndCullDistances = 8;
    int maxSamples = 4;
    int maxDualSourceDrawBuffersEXT = 1;

    TLimits limits;
};

namespace glslang {
    using ::EShMessages;
    using ::EProfile;
    using ::EShLanguage;

    inline void InitializeProcess() {}
    inline void FinalizeProcess() {}
    inline void DetachProcess() {}

    struct TIntermediate {};

    struct TShader {
        TShader(EShLanguage) {}
        void setStrings(const char* const*, int) {}
        void setEnvInput(int, int, int, int) {}
        void setEnvClient(int, int) {}
        void setEnvTarget(int, int) {}
        bool parse(const TBuiltInResource*, int, EProfile, bool, bool, EShMessages) { return false; }
        const char* getInfoLog() { return ""; }
        const char* getInfoDebugLog() { return ""; }
    };

    struct TProgram {
        void addShader(TShader*) {}
        bool link(EShMessages) { return false; }
        const char* getInfoLog() { return ""; }
        const char* getInfoDebugLog() { return ""; }
        TIntermediate* getIntermediate(EShLanguage) { return nullptr; }
    };

    struct SpvOptions {
        bool generateDebugInfo = false;
        bool disableOptimizer = false;
        bool optimizeSize = false;
    };

    enum EShTargetLanguageVersion { EShTargetSpv_1_0 = 0 };

    inline void GlslangToSpv(const TIntermediate&, std::vector<unsigned int>&, SpvOptions*) {}
}

#endif
