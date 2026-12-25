#ifndef UPNPCOMMANDS_H
#define UPNPCOMMANDS_H

#include "miniupnpc.h"

inline int UPNP_GetExternalIPAddress(const char *controlURL, const char *servicetype, char *extIpAdd) { (void)controlURL; (void)servicetype; (void)extIpAdd; return 0; }
inline int UPNP_AddPortMapping(const char *controlURL, const char *servicetype, const char *extPort, const char *inPort, const char *inClient, const char *desc, const char *proto, const char *remoteHost, const char *leaseDuration) { (void)controlURL; (void)servicetype; (void)extPort; (void)inPort; (void)inClient; (void)desc; (void)proto; (void)remoteHost; (void)leaseDuration; return 0; }
inline int UPNP_DeletePortMapping(const char *controlURL, const char *servicetype, const char *extPort, const char *proto, const char *remoteHost) { (void)controlURL; (void)servicetype; (void)extPort; (void)proto; (void)remoteHost; return 0; }

#endif
