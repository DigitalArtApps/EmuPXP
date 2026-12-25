#ifndef AEMU_POSTOFFICE_CLIENT_H
#define AEMU_POSTOFFICE_CLIENT_H

#include <stddef.h>
#include <stdint.h>

#define AEMU_POSTOFFICE_CLIENT_OK 0
#define AEMU_POSTOFFICE_CLIENT_SESSION_WOULD_BLOCK -1
#define AEMU_POSTOFFICE_CLIENT_OUT_OF_MEMORY -2
#define AEMU_POSTOFFICE_CLIENT_SESSION_DEAD -3
#define AEMU_POSTOFFICE_PTP_BLOCK_MAX 1460
#define AEMU_POSTOFFICE_PDP_BLOCK_MAX 1460

struct aemu_postoffice_sock_addr {
    uint32_t addr;
    uint16_t port;
};

template<typename... Args> inline int ptp_send(Args&&...) { return 0; }
template<typename... Args> inline int ptp_recv(Args&&...) { return 0; }
template<typename... Args> inline int ptp_peek_next_size(Args&&...) { return 0; }
template<typename... Args> inline void* ptp_accept(Args&&...) { return nullptr; }
template<typename... Args> inline void* ptp_listen_v4(Args&&...) { return nullptr; }
template<typename... Args> inline void* ptp_connect_v4(Args&&...) { return nullptr; }
template<typename... Args> inline void ptp_listen_close(Args&&...) {}
template<typename... Args> inline void ptp_close(Args&&...) {}
template<typename... Args> inline bool ptp_is_dead(Args&&...) { return false; }
template<typename... Args> inline bool ptp_send_buf_not_full(Args&&...) { return true; }

template<typename... Args> inline void* pdp_create_v4(Args&&...) { return nullptr; }
template<typename... Args> inline int pdp_send(Args&&...) { return 0; }
template<typename... Args> inline int pdp_recv(Args&&...) { return 0; }
template<typename... Args> inline int pdp_peek_next_size(Args&&...) { return 0; }
template<typename... Args> inline void pdp_delete(Args&&...) {}
template<typename... Args> inline bool pdp_is_dead(Args&&...) { return false; }
template<typename... Args> inline bool pdp_send_buf_not_full(Args&&...) { return true; }

inline void init_aemu_postoffice(bool flag) { (void)flag; }
inline void set_close_delay_aemu_postoffice(int ms) { (void)ms; }
inline int pump_enet_aemu_postoffice() { return 0; }
inline void deinit_aemu_postoffice() {}

#endif
