package org.olcbox.app.vpn

data class AndroidIpDnsFilterSettings(
    val enabled: Boolean = false,
    val blockedDomains: Set<String> = emptySet(),
    val blockedCidrs: Set<String> = emptySet()
)
