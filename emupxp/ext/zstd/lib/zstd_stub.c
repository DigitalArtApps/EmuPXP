#include "zstd.h"
#include <stdlib.h>
#include <string.h>

size_t ZSTD_isError(size_t code) {
    return (code >= (size_t)-100);
}

size_t ZSTD_compressBound(size_t srcSize) {
    return srcSize + (srcSize >> 3) + 64;
}

size_t ZSTD_compress(void* dst, size_t dstCapacity, const void* src, size_t srcSize, int compressionLevel) {
    if (dstCapacity < srcSize) return (size_t)-1;
    memcpy(dst, src, srcSize);
    return srcSize;
}

size_t ZSTD_decompress(void* dst, size_t dstCapacity, const void* src, size_t compressedSize) {
    if (dstCapacity < compressedSize) return (size_t)-1;
    memcpy(dst, src, compressedSize);
    return compressedSize;
}

unsigned long long ZSTD_getFrameContentSize(const void* src, size_t srcSize) {
    return srcSize;
}

struct ZSTD_CCtx_s { int dummy; };
struct ZSTD_DCtx_s { int dummy; };

ZSTD_DCtx* ZSTD_createDCtx(void) {
    return (ZSTD_DCtx*)calloc(1, sizeof(struct ZSTD_DCtx_s));
}

size_t ZSTD_freeDCtx(ZSTD_DCtx* dctx) {
    free(dctx);
    return 0;
}

size_t ZSTD_DStreamInSize(void) {
    return 16384;
}

size_t ZSTD_decompressStream(ZSTD_DCtx* dctx, ZSTD_outBuffer* output, ZSTD_inBuffer* input) {
    size_t toCopy = input->size - input->pos;
    if (output->size - output->pos < toCopy) {
        toCopy = output->size - output->pos;
    }
    memcpy((char*)output->dst + output->pos, (const char*)input->src + input->pos, toCopy);
    input->pos += toCopy;
    output->pos += toCopy;
    return 0;
}

ZSTD_CCtx* ZSTD_createCCtx(void) {
    return (ZSTD_CCtx*)calloc(1, sizeof(struct ZSTD_CCtx_s));
}

size_t ZSTD_freeCCtx(ZSTD_CCtx* cctx) {
    free(cctx);
    return 0;
}

size_t ZSTD_CStreamOutSize(void) {
    return 16384;
}

size_t ZSTD_CCtx_setParameter(ZSTD_CCtx* cctx, ZSTD_cParameter param, int value) {
    (void)cctx; (void)param; (void)value;
    return 0;
}

size_t ZSTD_CCtx_setPledgedSrcSize(ZSTD_CCtx* cctx, unsigned long long pledgedSrcSize) {
    (void)cctx; (void)pledgedSrcSize;
    return 0;
}

size_t ZSTD_compressStream2(ZSTD_CCtx* cctx, ZSTD_outBuffer* output, ZSTD_inBuffer* input, ZSTD_EndDirective endOp) {
    size_t toCopy = input->size - input->pos;
    if (output->size - output->pos < toCopy) {
        toCopy = output->size - output->pos;
    }
    memcpy((char*)output->dst + output->pos, (const char*)input->src + input->pos, toCopy);
    input->pos += toCopy;
    output->pos += toCopy;
    return 0;
}
