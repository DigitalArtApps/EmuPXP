#ifndef LIBRETRO_H__
#define LIBRETRO_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RETRO_API_VERSION 1

#define RETRO_DEVICE_TYPE_SHIFT 8
#define RETRO_DEVICE_MASK ((1 << RETRO_DEVICE_TYPE_SHIFT) - 1)
#define RETRO_DEVICE_MAKE(base, id) (((id) << RETRO_DEVICE_TYPE_SHIFT) | (base))

#define RETRO_DEVICE_NONE         0
#define RETRO_DEVICE_JOYPAD       1
#define RETRO_DEVICE_MOUSE        2
#define RETRO_DEVICE_KEYBOARD     3
#define RETRO_DEVICE_LIGHTGUN     4
#define RETRO_DEVICE_ANALOG       5
#define RETRO_DEVICE_POINTER      6

#define RETRO_DEVICE_ID_JOYPAD_B      0
#define RETRO_DEVICE_ID_JOYPAD_Y      1
#define RETRO_DEVICE_ID_JOYPAD_SELECT 2
#define RETRO_DEVICE_ID_JOYPAD_START  3
#define RETRO_DEVICE_ID_JOYPAD_UP     4
#define RETRO_DEVICE_ID_JOYPAD_DOWN   5
#define RETRO_DEVICE_ID_JOYPAD_LEFT   6
#define RETRO_DEVICE_ID_JOYPAD_RIGHT  7
#define RETRO_DEVICE_ID_JOYPAD_A      8
#define RETRO_DEVICE_ID_JOYPAD_X      9
#define RETRO_DEVICE_ID_JOYPAD_L      10
#define RETRO_DEVICE_ID_JOYPAD_R      11
#define RETRO_DEVICE_ID_JOYPAD_L2     12
#define RETRO_DEVICE_ID_JOYPAD_R2     13
#define RETRO_DEVICE_ID_JOYPAD_L3     14
#define RETRO_DEVICE_ID_JOYPAD_R3     15
#define RETRO_DEVICE_ID_JOYPAD_MASK   256

#define RETRO_DEVICE_INDEX_ANALOG_LEFT   0
#define RETRO_DEVICE_INDEX_ANALOG_RIGHT  1
#define RETRO_DEVICE_ID_ANALOG_X         0
#define RETRO_DEVICE_ID_ANALOG_Y         1

#define RETRO_REGION_NTSC  0
#define RETRO_REGION_PAL   1

#define RETRO_MEMORY_MASK        0xff
#define RETRO_MEMORY_SAVE_RAM    0
#define RETRO_MEMORY_RTC         1
#define RETRO_MEMORY_SYSTEM_RAM  2
#define RETRO_MEMORY_VIDEO_RAM   3

#define RETRO_ENVIRONMENT_SET_ROTATION                   1
#define RETRO_ENVIRONMENT_GET_OVERSCAN                   2
#define RETRO_ENVIRONMENT_GET_CAN_DUPLICATE              3
#define RETRO_ENVIRONMENT_SET_MESSAGE                    6
#define RETRO_ENVIRONMENT_SHUTDOWN                       7
#define RETRO_ENVIRONMENT_SET_PERFORMANCE_LEVEL          8
#define RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY           9
#define RETRO_ENVIRONMENT_SET_PIXEL_FORMAT               10
#define RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS          11
#define RETRO_ENVIRONMENT_SET_KEYBOARD_CALLBACK          12
#define RETRO_ENVIRONMENT_SET_DISK_CONTROL_INTERFACE     13
#define RETRO_ENVIRONMENT_SET_HW_RENDER                  14
#define RETRO_ENVIRONMENT_GET_VARIABLE                   15
#define RETRO_ENVIRONMENT_SET_VARIABLES                  16
#define RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE            17
#define RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME            18
#define RETRO_ENVIRONMENT_GET_LIBRETRO_PATH              19
#define RETRO_ENVIRONMENT_SET_FRAME_TIME_CALLBACK        21
#define RETRO_ENVIRONMENT_SET_AUDIO_CALLBACK             22
#define RETRO_ENVIRONMENT_GET_RUMBLE_INTERFACE           23
#define RETRO_ENVIRONMENT_GET_INPUT_DEVICE_CAPABILITIES  24
#define RETRO_ENVIRONMENT_GET_SENSOR_INTERFACE           25
#define RETRO_ENVIRONMENT_GET_CAMERA_INTERFACE           26
#define RETRO_ENVIRONMENT_GET_LOG_INTERFACE              27
#define RETRO_ENVIRONMENT_GET_PERF_INTERFACE             28
#define RETRO_ENVIRONMENT_GET_LOCATION_INTERFACE         29
#define RETRO_ENVIRONMENT_GET_CORE_ASSETS_DIRECTORY      30
#define RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY             31
#define RETRO_ENVIRONMENT_SET_SYSTEM_AV_INFO             32
#define RETRO_ENVIRONMENT_SET_PROC_ADDRESS_CALLBACK      33
#define RETRO_ENVIRONMENT_SET_SUBSYSTEM_INFO             34
#define RETRO_ENVIRONMENT_SET_CONTROLLER_INFO            35
#define RETRO_ENVIRONMENT_SET_MEMORY_MAPS                36
#define RETRO_ENVIRONMENT_SET_GEOMETRY                   37
#define RETRO_ENVIRONMENT_GET_USERNAME                   38
#define RETRO_ENVIRONMENT_GET_LANGUAGE                   39
#define RETRO_ENVIRONMENT_GET_CURRENT_SOFTWARE_FRAMEBUFFER 40
#define RETRO_ENVIRONMENT_GET_HW_RENDER_INTERFACE        41
#define RETRO_ENVIRONMENT_SET_SUPPORT_ACHIEVEMENTS       42
#define RETRO_ENVIRONMENT_SET_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE 43
#define RETRO_ENVIRONMENT_SET_SERIALIZATION_QUIRKS       44
#define RETRO_ENVIRONMENT_SET_HW_SHARED_CONTEXT          44
#define RETRO_ENVIRONMENT_GET_VFS_INTERFACE              45
#define RETRO_ENVIRONMENT_GET_LED_INTERFACE              46
#define RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE         47
#define RETRO_ENVIRONMENT_GET_MIDI_INTERFACE             48
#define RETRO_ENVIRONMENT_GET_FASTFORWARDING            49
#define RETRO_ENVIRONMENT_GET_TARGET_REFRESH_RATE        50
#define RETRO_ENVIRONMENT_GET_INPUT_BITMASKS             51
#define RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION       52
#define RETRO_ENVIRONMENT_SET_CORE_OPTIONS               53
#define RETRO_ENVIRONMENT_SET_CORE_OPTIONS_INTL          54
#define RETRO_ENVIRONMENT_SET_CORE_OPTIONS_DISPLAY       55
#define RETRO_ENVIRONMENT_SET_PREFERRED_HW_RENDER        56
#define RETRO_ENVIRONMENT_GET_PREFERRED_HW_RENDER        56
#define RETRO_ENVIRONMENT_GET_DISK_CONTROL_INTERFACE_VERSION 57
#define RETRO_ENVIRONMENT_SET_DISK_CONTROL_EXT_INTERFACE 58
#define RETRO_ENVIRONMENT_GET_MESSAGE_INTERFACE_VERSION   59
#define RETRO_ENVIRONMENT_SET_MESSAGE_EXT                60
#define RETRO_ENVIRONMENT_GET_INPUT_MAX_USERS            61
#define RETRO_ENVIRONMENT_SET_AUDIO_BUFFER_STATUS_CALLBACK 62
#define RETRO_ENVIRONMENT_SET_MINIMUM_AUDIO_LATENCY       63
#define RETRO_ENVIRONMENT_SET_FASTFORWARDING_OVERRIDE    64
#define RETRO_ENVIRONMENT_SET_CONTENT_INFO_OVERRIDE      65
#define RETRO_ENVIRONMENT_GET_GAME_INFO_EXT              66
#define RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2            67
#define RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2_INTL       68
#define RETRO_ENVIRONMENT_SET_CORE_OPTIONS_UPDATE_DISPLAY_CALLBACK 69
#define RETRO_ENVIRONMENT_SET_VARIABLE                   70

#define RETRO_HW_FRAME_BUFFER_VALID ((const void*)(uintptr_t)-1)

enum retro_language {
   RETRO_LANGUAGE_ENGLISH = 0,
   RETRO_LANGUAGE_JAPANESE = 1,
   RETRO_LANGUAGE_FRENCH = 2,
   RETRO_LANGUAGE_SPANISH = 3,
   RETRO_LANGUAGE_GERMAN = 4,
   RETRO_LANGUAGE_ITALIAN = 5,
   RETRO_LANGUAGE_DUTCH = 6,
   RETRO_LANGUAGE_PORTUGUESE_BRAZIL = 7,
   RETRO_LANGUAGE_PORTUGUESE_PORTUGAL = 8,
   RETRO_LANGUAGE_RUSSIAN = 9,
   RETRO_LANGUAGE_KOREAN = 10,
   RETRO_LANGUAGE_CHINESE_TRADITIONAL = 11,
   RETRO_LANGUAGE_CHINESE_SIMPLIFIED = 12,
   RETRO_LANGUAGE_ESPERANTO = 13,
   RETRO_LANGUAGE_POLISH = 14,
   RETRO_LANGUAGE_VIETNAMESE = 15,
   RETRO_LANGUAGE_ARABIC = 16,
   RETRO_LANGUAGE_GREEK = 17,
   RETRO_LANGUAGE_TURKISH = 18,
   RETRO_LANGUAGE_SLOVAK = 19,
   RETRO_LANGUAGE_PERSIAN = 20,
   RETRO_LANGUAGE_HEBREW = 21,
   RETRO_LANGUAGE_ASTURIAN = 22,
   RETRO_LANGUAGE_FINNISH = 23,
   RETRO_LANGUAGE_INDONESIAN = 24,
   RETRO_LANGUAGE_SWEDISH = 25,
   RETRO_LANGUAGE_UKRAINIAN = 26,
   RETRO_LANGUAGE_CZECH = 27,
   RETRO_LANGUAGE_CATALAN_VALENCIAN = 28,
   RETRO_LANGUAGE_CATALAN = 29,
   RETRO_LANGUAGE_BRITISH_ENGLISH = 30,
   RETRO_LANGUAGE_HUNGARIAN = 31,
   RETRO_LANGUAGE_BELARUSIAN = 32,
   RETRO_LANGUAGE_GALICIAN = 33,
   RETRO_LANGUAGE_NORWEGIAN = 34,
   RETRO_LANGUAGE_LAST
};

enum retro_pixel_format {
   RETRO_PIXEL_FORMAT_0RGB1555 = 0,
   RETRO_PIXEL_FORMAT_XRGB8888 = 1,
   RETRO_PIXEL_FORMAT_RGB565   = 2,
   RETRO_PIXEL_FORMAT_UNKNOWN  = INT32_MAX
};

enum retro_hw_context_type {
   RETRO_HW_CONTEXT_NONE             = 0,
   RETRO_HW_CONTEXT_OPENGL           = 1,
   RETRO_HW_CONTEXT_OPENGLES2        = 2,
   RETRO_HW_CONTEXT_OPENGL_CORE      = 3,
   RETRO_HW_CONTEXT_OPENGLES3        = 4,
   RETRO_HW_CONTEXT_OPENGLES_VERSION = 5,
   RETRO_HW_CONTEXT_VULKAN           = 6,
   RETRO_HW_CONTEXT_D3D11            = 7,
   RETRO_HW_CONTEXT_D3D12            = 8,
   RETRO_HW_CONTEXT_D3D9             = 9,
   RETRO_HW_CONTEXT_DUMMY            = INT32_MAX
};

typedef void (*retro_hw_context_reset_t)(void);
typedef void (*retro_hw_context_destroy_t)(void);
typedef void (*retro_proc_address_t)(void);
typedef retro_proc_address_t (*retro_hw_get_proc_address_t)(const char *sym);
typedef uintptr_t (*retro_hw_get_current_framebuffer_t)(void);

struct retro_hw_render_callback {
   enum retro_hw_context_type context_type;
   retro_hw_context_reset_t context_reset;
   retro_hw_context_destroy_t context_destroy;
   bool depth;
   bool stencil;
   bool bottom_left_origin;
   unsigned version_major;
   unsigned version_minor;
   bool cache_context;
   retro_hw_get_proc_address_t get_proc_address;
   retro_hw_get_current_framebuffer_t get_current_framebuffer;
   void (*debug_context)(bool enable);
   bool debug_render;
};

struct retro_core_option_value {
   const char *value;
   const char *label;
};

struct retro_core_option_definition {
   const char *key;
   const char *desc;
   const char *info;
   struct retro_core_option_value values[128];
   const char *default_value;
};

struct retro_core_option_v2_category {
   const char *key;
   const char *desc;
   const char *info;
};

struct retro_core_option_v2_definition {
   const char *key;
   const char *desc;
   const char *desc_categorized;
   const char *info;
   const char *info_categorized;
   const char *category_key;
   struct retro_core_option_value values[128];
   const char *default_value;
};

struct retro_core_options_v2 {
   const struct retro_core_option_v2_category *categories;
   struct retro_core_option_v2_definition *definitions;
};

struct retro_core_options_v2_intl {
   const struct retro_core_options_v2 *us;
   const struct retro_core_options_v2 *local;
};

struct retro_core_options_intl {
   const struct retro_core_option_definition *us;
   const struct retro_core_option_definition *local;
};

typedef bool (*retro_core_options_update_display_callback_t)(void);

struct retro_core_options_update_display_callback {
   retro_core_options_update_display_callback_t callback;
};

struct retro_controller_description {
   const char *desc;
   unsigned id;
};

struct retro_controller_info {
   const struct retro_controller_description *types;
   unsigned num_types;
};

enum retro_log_level {
   RETRO_LOG_DEBUG = 0,
   RETRO_LOG_INFO = 1,
   RETRO_LOG_WARN = 2,
   RETRO_LOG_ERROR = 3,
   RETRO_LOG_DUMMY = INT32_MAX
};

typedef enum retro_log_level retro_message_level;

#define RETRO_LOG_INFO_LEVEL RETRO_LOG_INFO
#define RETRO_LOG_WARN_LEVEL RETRO_LOG_WARN
#define RETRO_LOG_ERROR_LEVEL RETRO_LOG_ERROR
#define RETRO_LOG_DEBUG_LEVEL RETRO_LOG_DEBUG

enum retro_message_target {
   RETRO_MESSAGE_TARGET_ALL = 0,
   RETRO_MESSAGE_TARGET_OSD = 1,
   RETRO_MESSAGE_TARGET_LOG = 2
};

enum retro_message_type {
   RETRO_MESSAGE_TYPE_NOTIFICATION = 0,
   RETRO_MESSAGE_TYPE_STATUS = 1
};

struct retro_message {
   const char *msg;
   unsigned frames;
};

struct retro_message_ext {
   const char *msg;
   unsigned duration;
   unsigned priority;
   enum retro_log_level level;
   enum retro_message_target target;
   enum retro_message_type type;
   int progress;
};

struct retro_input_descriptor {
   unsigned port;
   unsigned device;
   unsigned index;
   unsigned id;
   const char *description;
};

struct retro_core_option_display {
   const char *key;
   bool visible;
};

struct retro_vulkan_image;
struct retro_hw_render_interface_vulkan;

typedef void (*retro_log_printf_t)(enum retro_log_level level, const char *fmt, ...);

struct retro_log_callback {
   retro_log_printf_t log;
};

struct retro_variable {
   const char *key;
   const char *value;
};

struct retro_game_info {
   const char *path;
   const void *data;
   size_t      size;
   const char *meta;
};

struct retro_system_info {
   const char *library_name;
   const char *library_version;
   const char *valid_extensions;
   bool        need_fullpath;
   bool        block_extract;
};

struct retro_game_geometry {
   unsigned base_width;
   unsigned base_height;
   unsigned max_width;
   unsigned max_height;
   float    aspect_ratio;
};

struct retro_system_timing {
   double fps;
   double sample_rate;
};

struct retro_system_av_info {
   struct retro_game_geometry geometry;
   struct retro_system_timing timing;
};

typedef bool (*retro_environment_t)(unsigned cmd, void *data);
typedef void (*retro_video_refresh_t)(const void *data, unsigned width, unsigned height, size_t pitch);
typedef void (*retro_audio_sample_t)(int16_t left, int16_t right);
typedef size_t (*retro_audio_sample_batch_t)(const int16_t *data, size_t frames);
typedef void (*retro_input_poll_t)(void);
typedef int16_t (*retro_input_state_t)(unsigned port, unsigned device, unsigned index, unsigned id);

void retro_set_environment(retro_environment_t);
void retro_set_video_refresh(retro_video_refresh_t);
void retro_set_audio_sample(retro_audio_sample_t);
void retro_set_audio_sample_batch(retro_audio_sample_batch_t);
void retro_set_input_poll(retro_input_poll_t);
void retro_set_input_state(retro_input_state_t);

void retro_init(void);
void retro_deinit(void);

unsigned retro_api_version(void);
void retro_get_system_info(struct retro_system_info *info);
void retro_get_system_av_info(struct retro_system_av_info *info);
void retro_set_controller_port_device(unsigned port, unsigned device);

void retro_reset(void);
void retro_run(void);

size_t retro_serialize_size(void);
bool retro_serialize(void *data, size_t size);
bool retro_unserialize(const void *data, size_t size);

void retro_cheat_reset(void);
void retro_cheat_set(unsigned index, bool enabled, const char *code);

bool retro_load_game(const struct retro_game_info *game);
bool retro_load_game_special(unsigned game_type, const struct retro_game_info *info, size_t num_info);
void retro_unload_game(void);

unsigned retro_get_region(void);

void *retro_get_memory_data(unsigned id);
size_t retro_get_memory_size(unsigned id);

#ifdef __cplusplus
}
#endif

#endif
