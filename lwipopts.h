/*
 * lwipopts.h — configuração do lwIP para o firmware FarmTech (Pico W).
 *
 * Foi reconstruído localmente porque o arquivo era um artefato de build local
 * nunca versionado (mesmo padrão do include/config.h): o lwIP do Pico SDK
 * exige lwipopts.h, mas o SDK não fornece um default.
 *
 * Baseado no lwipopts.h canônico de Raspberry Pi Pico (pico-examples / pio W):
 * habilitado para o uso real do farmtech.c: API TCP raw via tcp_pcb (o código
 * usa tcp_new/tcp_bind/tcp_recv), DHCP (o código lê netif_ip4_addr depois de
 * cyw43_arch_wifi_connect_async), sem sockets/netconn (NO_SYS), um único netif.
 */

#ifndef __LWIPOPTS_H__
#define __LWIPOPTS_H__

/* CYW43 arch lwIP poll mode roda sem RTOS */
#define NO_SYS                          1
#define MEM_ALIGNMENT                   4

/* Off: API de socket e netconn não usadas (farmtech usa tcp_pcb raw + httpd raw) */
#define LWIP_SOCKET                     0
#define LWIP_NETCONN                    0
#define LWIP_RAW                        0

/* Protocolos usados */
#define LWIP_TCP                        1
#define LWIP_UDP                        1
#define LWIP_DHCP                       1
#define LWIP_ICMP                       1
#define LWIP_IPV4                       1
#define LWIP_IPV6                       0

/* HTTP servido por rotas próprias (tcp_pcb), não usa httpd do lwIP */
#define LWIP_HTTPD_CGI                  0
#define LWIP_HTTPD_SSI                  0
#define LWIP_HTTPD_SSI_INCLUDE_TAG      0

/* Multi-netif (default). CYW43 driver itera netif_list / campos next */
#define LWIP_SINGLE_NETIF               0
#define ETHARP_SUPPORT_STATIC_ENTRIES   1

/* UDP: para DNS/DHCP do CYW43 */
#define LWIP_IP_ACCEPT_UDP_PORT(p)      ((p) == PP_NTOHS(67))

/* Timers */
#define TCP_MSS                         (1500 - 20 - 20)
#define TCP_SND_BUF                     (2 * TCP_MSS)
#define TCP_WND                         TCP_MSS

#define PBUF_POOL_SIZE                  4

#define LWIP_MULTICAST_PING             1
#define LWIP_BROADCAST_PING             1

/* Suporte multicast IPv6 não usado */
#define LWIP_IPV6_MLD                   0
#define LWIP_IPV6_SEND_ROUTER_SOLICIT   0

#endif /* __LWIPOPTS_H__ */