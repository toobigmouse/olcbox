/*
 ============================================================================
 Name        : hev-filter.c
 Description : IP and Domain filtering for SOCKS5 tunnel
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#include "hev-config.h"
#include "hev-filter.h"
#include "hev-logger.h"

#define MAX_BLOCKED_DOMAINS 4096
#define MAX_BLOCKED_CIDRS 4096

static char *blocked_domains[MAX_BLOCKED_DOMAINS];
static int blocked_domain_count;

static HevFilterCIDR blocked_cidrs[MAX_BLOCKED_CIDRS];
static int blocked_cidr_count;

static int
parse_cidr (const char *str, uint32_t *ip, uint32_t *mask)
{
    char buf[64];
    char *slash;
    int prefix;

    strncpy (buf, str, sizeof (buf) - 1);
    buf[sizeof (buf) - 1] = '\0';

    slash = strchr (buf, '/');
    if (!slash)
        return -1;

    *slash = '\0';
    prefix = atoi (slash + 1);

    if (prefix < 0 || prefix > 32)
        return -1;

    if (inet_pton (AF_INET, buf, ip) != 1)
        return -1;

    *ip = ntohl (*ip);

    if (prefix == 0)
        *mask = 0;
    else
        *mask = htonl (~((1U << (32 - prefix)) - 1));

    *mask = ntohl (*mask);

    return 0;
}

static int
domain_matches (const char *domain, const char *blocked)
{
    size_t domain_len;
    size_t blocked_len;

    if (!domain || !blocked)
        return 0;

    domain_len = strlen (domain);
    blocked_len = strlen (blocked);

    if (blocked_len == 0)
        return 0;

    /* Exact match */
    if (domain_len == blocked_len && strcasecmp (domain, blocked) == 0)
        return 1;

    /* Suffix match: domain ends with ".blocked" or equals "blocked" */
    if (domain_len > blocked_len) {
        const char *suffix = domain + (domain_len - blocked_len);

        if (*(suffix - 1) == '.' && strcasecmp (suffix, blocked) == 0)
            return 1;
    }

    return 0;
}

int
hev_filter_init_from_config (void)
{
    const char **domains;
    const char **cidrs;
    int domain_count;
    int cidr_count;
    int i;

    domains = hev_config_get_filter_blocked_domains (&domain_count);
    cidrs = hev_config_get_filter_blocked_cidrs (&cidr_count);

    blocked_domain_count = 0;
    blocked_cidr_count = 0;

    if (domains) {
        for (i = 0; i < domain_count && i < MAX_BLOCKED_DOMAINS; i++) {
            blocked_domains[i] = strdup (domains[i]);
            if (blocked_domains[i])
                blocked_domain_count++;
        }
        LOG_I ("filter: loaded %d blocked domains", blocked_domain_count);
    }

    if (cidrs) {
        for (i = 0; i < cidr_count && i < MAX_BLOCKED_CIDRS; i++) {
            if (parse_cidr (cidrs[i], &blocked_cidrs[i].ip,
                            &blocked_cidrs[i].mask) == 0)
                blocked_cidr_count++;
        }
        LOG_I ("filter: loaded %d blocked CIDRs", blocked_cidr_count);
    }

    return 0;
}

int
hev_filter_check_ip (uint32_t ip)
{
    int i;

    for (i = 0; i < blocked_cidr_count; i++) {
        if ((ip & blocked_cidrs[i].mask) == blocked_cidrs[i].ip) {
            LOG_D ("filter: blocked IP %08x (matches CIDR %d)", ip, i);
            return 1;
        }
    }

    return 0;
}

int
hev_filter_check_domain (const char *domain)
{
    int i;

    for (i = 0; i < blocked_domain_count; i++) {
        if (domain_matches (domain, blocked_domains[i])) {
            LOG_D ("filter: blocked domain %s (matches %s)", domain,
                   blocked_domains[i]);
            return 1;
        }
    }

    return 0;
}

void
hev_filter_destroy (void)
{
    int i;

    for (i = 0; i < blocked_domain_count; i++) {
        free (blocked_domains[i]);
        blocked_domains[i] = NULL;
    }

    blocked_domain_count = 0;
    blocked_cidr_count = 0;
}
