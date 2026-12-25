#ifndef RC_CLIENT_H
#define RC_CLIENT_H

#include "rcheevos.h"

typedef struct rc_client_t rc_client_t;

enum {
    RC_CLIENT_EVENT_ACHIEVEMENT_TRIGGERED = 1,
    RC_CLIENT_EVENT_GAME_COMPLETED,
    RC_CLIENT_EVENT_SUBSET_COMPLETED,
    RC_CLIENT_EVENT_LEADERBOARD_STARTED,
    RC_CLIENT_EVENT_LEADERBOARD_FAILED,
    RC_CLIENT_EVENT_LEADERBOARD_SUBMITTED,
    RC_CLIENT_EVENT_LEADERBOARD_SCOREBOARD,
    RC_CLIENT_EVENT_ACHIEVEMENT_CHALLENGE_INDICATOR_SHOW,
    RC_CLIENT_EVENT_ACHIEVEMENT_CHALLENGE_INDICATOR_HIDE,
    RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_SHOW,
    RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_UPDATE,
    RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_HIDE,
    RC_CLIENT_EVENT_LEADERBOARD_TRACKER_SHOW,
    RC_CLIENT_EVENT_LEADERBOARD_TRACKER_HIDE,
    RC_CLIENT_EVENT_LEADERBOARD_TRACKER_UPDATE,
    RC_CLIENT_EVENT_RESET,
    RC_CLIENT_EVENT_SERVER_ERROR
};

typedef struct rc_client_subset_t {
    uint32_t id;
    const char *title;
    const char *badge_url;
} rc_client_subset_t;

typedef struct rc_client_leaderboard_t {
    const char *title;
    const char *description;
    const char *tracker_value;
} rc_client_leaderboard_t;

typedef struct rc_client_leaderboard_scoreboard_t {
    const char *submitted_score;
    const char *best_score;
    const char *new_rank;
} rc_client_leaderboard_scoreboard_t;

typedef struct rc_client_achievement_t {
    uint32_t id;
    const char *title;
    const char *measured_progress;
    float measured_percent;
} rc_client_achievement_t;

typedef struct rc_client_leaderboard_tracker_t {
    uint32_t id;
    const char *display;
} rc_client_leaderboard_tracker_t;

typedef struct rc_client_server_error_t {
    const char *api;
    const char *error_message;
} rc_client_server_error_t;

typedef struct rc_client_event_t {
    int type;
    const rc_client_subset_t *subset;
    const rc_client_leaderboard_t *leaderboard;
    const rc_client_leaderboard_scoreboard_t *leaderboard_scoreboard;
    const rc_client_achievement_t *achievement;
    const rc_client_leaderboard_tracker_t *leaderboard_tracker;
    const rc_client_server_error_t *server_error;
} rc_client_event_t;

typedef struct rc_client_user_t {
    const char *username;
    const char *token;
} rc_client_user_t;

typedef struct rc_client_game_t {
    uint32_t id;
    const char *title;
    const char *badge_url;
} rc_client_game_t;

typedef struct rc_client_user_game_summary_t {
    uint32_t num_core_achievements;
    uint32_t num_unlocked_achievements;
    uint32_t num_promoted_achievements;
    uint32_t num_unpromoted_achievements;
    uint32_t points_unlocked;
    uint32_t points_available;
} rc_client_user_game_summary_t;

typedef void (*rc_client_server_callback_t)(const rc_api_server_response_t *response, void *callback_data);
typedef void (*rc_client_callback_t)(int result, const char *error_message, rc_client_t *client, void *userdata);
typedef void (*rc_client_event_handler_t)(const rc_client_event_t *event, rc_client_t *client);
typedef void (*rc_client_message_callback_t)(const char *message, const rc_client_t *client);
typedef uint32_t (*rc_client_read_memory_func_t)(uint32_t address, uint8_t *buffer, uint32_t num_bytes, rc_client_t *client);
typedef void (*rc_client_server_call_func_t)(const rc_api_request_t *request, rc_client_server_callback_t callback, void *callback_data, rc_client_t *client);

#define RC_CLIENT_LOG_LEVEL_VERBOSE 1

inline rc_client_t* rc_client_create(rc_client_read_memory_func_t read_memory_func, rc_client_server_call_func_t server_call_func) { (void)read_memory_func; (void)server_call_func; return nullptr; }
inline void rc_client_destroy(rc_client_t *client) { (void)client; }
inline void rc_client_enable_logging(rc_client_t *client, int level, rc_client_message_callback_t callback) { (void)client; (void)level; (void)callback; }
inline void rc_client_set_host(rc_client_t *client, const char *host) { (void)client; (void)host; }
inline void rc_client_set_event_handler(rc_client_t *client, rc_client_event_handler_t handler) { (void)client; (void)handler; }
inline void rc_client_set_hardcore_enabled(rc_client_t *client, int enabled) { (void)client; (void)enabled; }
inline void rc_client_set_encore_mode_enabled(rc_client_t *client, int enabled) { (void)client; (void)enabled; }
inline void rc_client_set_unpromoted_enabled(rc_client_t *client, int enabled) { (void)client; (void)enabled; }
inline int rc_client_get_hardcore_enabled(const rc_client_t *client) { (void)client; return 0; }
inline int rc_client_get_encore_mode_enabled(const rc_client_t *client) { (void)client; return 0; }
inline int rc_client_get_unpromoted_enabled(const rc_client_t *client) { (void)client; return 0; }
inline const rc_client_user_t* rc_client_get_user_info(const rc_client_t *client) { (void)client; return nullptr; }
inline const rc_client_game_t* rc_client_get_game_info(const rc_client_t *client) { (void)client; return nullptr; }
inline int rc_client_is_processing_required(const rc_client_t *client) { (void)client; return 0; }
inline int rc_client_has_rich_presence(const rc_client_t *client) { (void)client; return 0; }
inline size_t rc_client_get_rich_presence_message(rc_client_t *client, char *buffer, size_t bufSize) { (void)client; (void)buffer; (void)bufSize; return 0; }
inline void rc_client_begin_login_with_token(rc_client_t *client, const char *username, const char *token, rc_client_callback_t callback, void *userdata) { (void)client; (void)username; (void)token; (void)callback; (void)userdata; }
inline void rc_client_begin_login_with_password(rc_client_t *client, const char *username, const char *password, rc_client_callback_t callback, void *userdata) { (void)client; (void)username; (void)password; (void)callback; (void)userdata; }
inline void rc_client_logout(rc_client_t *client) { (void)client; }
inline void rc_client_do_frame(rc_client_t *client) { (void)client; }
inline void rc_client_idle(rc_client_t *client) { (void)client; }
inline void rc_client_reset(rc_client_t *client) { (void)client; }
inline size_t rc_client_progress_size(const rc_client_t *client) { (void)client; return 0; }
inline int rc_client_serialize_progress_sized(const rc_client_t *client, uint8_t *buffer, size_t data_size) { (void)client; (void)buffer; (void)data_size; return 0; }
inline int rc_client_deserialize_progress_sized(rc_client_t *client, const uint8_t *buffer, size_t data_size) { (void)client; (void)buffer; (void)data_size; return 0; }
inline void rc_client_get_user_game_summary(const rc_client_t *client, rc_client_user_game_summary_t *summary) { (void)client; (void)summary; }
inline void rc_client_get_user_subset_summary(const rc_client_t *client, uint32_t subset_id, rc_client_user_game_summary_t *summary) { (void)client; (void)subset_id; (void)summary; }
inline void rc_client_begin_load_game(rc_client_t *client, const char *hash, rc_client_callback_t callback, void *userdata) { (void)client; (void)hash; (void)callback; (void)userdata; }
inline void rc_client_begin_change_media_from_hash(rc_client_t *client, const char *hash, rc_client_callback_t callback, void *userdata) { (void)client; (void)hash; (void)callback; (void)userdata; }
inline void rc_client_unload_game(rc_client_t *client) { (void)client; }

#endif
