#ifndef MINIUPNPC_H
#define MINIUPNPC_H

#define UPNP_LOCAL_PORT_ANY 0

struct UPNPDev {
    struct UPNPDev *pNext;
    char *descURL;
    char *st;
};

struct UPNPUrls {
    char *controlURL;
};

struct IGDdatas {
    char curpath[128];
};

inline struct UPNPDev *upnpDiscover(int delay, const char *multicastif, const char *minissdpdsock, int localport, int ipv6, unsigned char ttl, int *error) { (void)delay; (void)multicastif; (void)minissdpdsock; (void)localport; (void)ipv6; (void)ttl; (void)error; return nullptr; }
inline void freeUPNPDevlist(struct UPNPDev *devlist) { (void)devlist; }
inline int UPNP_GetValidIGD(struct UPNPDev *devlist, struct UPNPUrls *urls, struct IGDdatas *data, char *lanaddr, int lanaddrlen) { (void)devlist; (void)urls; (void)data; (void)lanaddr; (void)lanaddrlen; return 0; }
inline void FreeUPNPUrls(struct UPNPUrls *urls) { (void)urls; }

#endif
