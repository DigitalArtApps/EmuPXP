#ifndef LIBCHDR_CHD_H
#define LIBCHDR_CHD_H

#include <stdint.h>
#include <stddef.h>

#define CHDERR_NONE 0
#define CHD_OPEN_READ 1
#define CDROM_TRACK_METADATA_TAG 0
#define CDROM_TRACK_METADATA2_TAG 0
#define CD_TRACK_PADDING 4
#define CD_FRAME_SIZE 2352

typedef int chd_error;
inline const char *chd_error_string(chd_error err) { (void)err; return "none"; }

typedef struct core_file {
    void *argp;
    uint64_t (*fsize)(struct core_file *file);
    int (*fseek)(struct core_file *file, int64_t offset, int seekType);
    size_t (*fread)(void *out_data, size_t size, size_t count, struct core_file *file);
    int (*fclose)(struct core_file *file);
} core_file;

struct _chd_file {};
typedef struct _chd_file chd_file;

typedef struct chd_header {
    uint32_t totalblocks;
    uint32_t blockbytes;
    uint32_t unitbytes;
    uint32_t hunkbytes;
    uint32_t unitcount;
} chd_header;

template<typename... Args> inline chd_error chd_open(Args&&...) { return 1; }
template<typename... Args> inline chd_error chd_open_core_file(Args&&...) { return 1; }
template<typename... Args> inline void chd_close(Args&&...) {}
template<typename... Args> inline const chd_header *chd_get_header(Args&&...) { return nullptr; }
template<typename... Args> inline chd_error chd_read(Args&&...) { return 1; }
template<typename... Args> inline chd_error chd_get_metadata(Args&&...) { return 1; }

#endif
