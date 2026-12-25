#ifndef AEMU_POSTOFFICE_SERVER_H
#define AEMU_POSTOFFICE_SERVER_H

#include <stdint.h>

namespace aemu_postoffice_server {
    inline void (*LOG)(const char*, ...) = nullptr;

    enum class ServerPumpStatus {
        LISTEN_SOCK_DEAD = 1,
        OK = 0
    };

    struct config {
        bool strict_mode = false;
        int num_threads = 0;
        uint16_t port = 0;
        bool enable_enet = false;
    };

    class Server {
    public:
        Server(const config&) {}
        ServerPumpStatus pump() { return ServerPumpStatus::LISTEN_SOCK_DEAD; }
        void wait(int ms) { (void)ms; }
    };
}

#endif
