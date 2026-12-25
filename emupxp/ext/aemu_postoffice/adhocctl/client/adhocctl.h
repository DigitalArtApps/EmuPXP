#ifndef AEMU_POSTOFFICE_ADHOCCTL_H
#define AEMU_POSTOFFICE_ADHOCCTL_H

#include <stdint.h>

enum adhocctl_call_status {
    ADHOCCTL_CALL_SUCCESS = 0,
    ADHOCCTL_CALL_ERROR = 1,
    ADHOCCTL_CALL_WOULDBLOCK = 2
};

enum {
    ADHOCCTL_CLIENT_EVENT_ERROR = 1,
    ADHOCCTL_CLIENT_EVENT_WOULD_BLOCK = 2,
    ADHOCCTL_CLIENT_EVENT_LEADER_MAC = 3,
    ADHOCCTL_CLIENT_EVENT_CHAT = 4,
    ADHOCCTL_CLIENT_EVENT_CONNECT = 5,
    ADHOCCTL_CLIENT_EVENT_DISCONNECT = 6,
    ADHOCCTL_CLIENT_EVENT_SCAN = 7,
    ADHOCCTL_CLIENT_EVENT_SCAN_COMPLETE = 8
};

struct adhocctl_event_connect {
    uint8_t mac[6];
    char nickname[64];
    uint32_t id;
};

struct adhocctl_event_disconnect {
    uint32_t id;
};

struct adhocctl_event {
    int type;
    struct {
        char nickname[64];
        char message[512];
    } chat;
    struct {
        uint8_t mac[6];
    } leader_mac;
    struct adhocctl_event_connect connect;
    struct adhocctl_event_disconnect disconnect;
    struct {
        char group_name[32];
        uint8_t leader_mac[6];
    } scan;
};

struct adhocctl_addr_v4 {
    uint32_t ip;
    uint16_t port;
};

inline void* create_adhocctl_v1_session_v4(void* a, void* b, char* c, char* d, char* e, bool f, bool (*g)(void*), void* h) { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h; return nullptr; }
inline adhocctl_call_status adhocctl_chat(void *handle, void *buf) { (void)handle; (void)buf; return ADHOCCTL_CALL_SUCCESS; }
inline void destroy_adhocctl_session(void *handle) { (void)handle; }
inline adhocctl_call_status adhocctl_ping(void *handle) { (void)handle; return ADHOCCTL_CALL_SUCCESS; }
inline adhocctl_call_status adhocctl_get_event(void *handle, struct adhocctl_event *event) { (void)handle; (void)event; return ADHOCCTL_CALL_SUCCESS; }
inline adhocctl_call_status adhocctl_disconnect(void *handle) { (void)handle; return ADHOCCTL_CALL_SUCCESS; }
inline adhocctl_call_status adhocctl_connect(void *handle, const char *group) { (void)handle; (void)group; return ADHOCCTL_CALL_SUCCESS; }
inline adhocctl_call_status adhocctl_scan(void *handle) { (void)handle; return ADHOCCTL_CALL_SUCCESS; }

#endif
