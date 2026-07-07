/*
 ============================================================================
 Name        : hev-filter.h
 Description : IP and Domain filtering for SOCKS5 tunnel
 ============================================================================
 */

#ifndef __HEV_FILTER_H__
#define __HEV_FILTER_H__

#include <stdint.h>

typedef struct _HevFilterCIDR HevFilterCIDR;

struct _HevFilterCIDR
{
    uint32_t ip;
    uint32_t mask;
};

int hev_filter_init_from_config (void);
int hev_filter_check_ip (uint32_t ip);
int hev_filter_check_domain (const char *domain);
void hev_filter_destroy (void);

#endif /* __HEV_FILTER_H__ */
