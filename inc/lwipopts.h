#ifndef _LWIPOPTS_H
#define _LWIPOPTS_H

// Need more memory for TLS
#ifdef MQTT_CERT_INC
#define MEM_SIZE 8000
#endif

// Generally you would define your own explicit list of lwIP options
// (see https://www.nongnu.org/lwip/2_1_x/group__lwip__opts.html)
//
// This example uses a common include to avoid repetition
#include "lwipopts_examples_common.h"

#define MEMP_NUM_SYS_TIMEOUT        (LWIP_NUM_SYS_TIMEOUT_INTERNAL+1)

#ifdef MQTT_CERT_INC
#define LWIP_ALTCP               1
#define LWIP_ALTCP_TLS           1
#define LWIP_ALTCP_TLS_MBEDTLS   1
#ifndef NDEBUG
#define ALTCP_MBEDTLS_DEBUG  LWIP_DBG_ON
#endif
/* TCP WND must be at least 16 kb to match TLS record size
   or you will get a warning "altcp_tls: TCP_WND is smaller than the RX decrypion buffer, connection RX might stall!" */
#undef TCP_WND
#define TCP_WND  16384
#endif // MQTT_CERT_INC

// This defaults to 4
#define MQTT_REQ_MAX_IN_FLIGHT 5

// --- NTP/SNTP OPTIONS ---
// Habilita o cliente SNTP
#define LWIP_SNTP 1
// Permite que o cliente SNTP obtenha o servidor a partir do DHCP (opcional, mas bom ter)
#define LWIP_DHCP_GET_NTP_SRV 1
// Define o modo de atualização do SNTP para usar os segundos desde a "época" (Unix time)
#define SNTP_SET_SYSTEM_TIME_US(sec, us) /* Deixe em branco para usar a implementação padrão */
#define SNTP_COMPATIBILITY_MODE 1

// Habilita a funcionalidade de definir o servidor SNTP pelo nome (DNS)
#define SNTP_SERVER_DNS 1

// --- CORREÇÃO PARA O PANIC ---
// Aumenta o número de timeouts simultâneos que a LwIP pode gerenciar.
// O padrão é baixo (geralmente 3 ou 4). Um valor como 10 é um bom começo
// para uma aplicação com MQTT e NTP.
#define MEMP_NUM_SYS_TIMEOUT 10


// --- Geral ---
#ifndef NO_SYS
#define NO_SYS                      1
#endif
#ifndef LWIP_SOCKET
#define LWIP_SOCKET                 0
#endif
#ifndef LWIP_NETCONN
#define LWIP_NETCONN                0
#endif

// --- Opções de Memória para Evitar Pânico ---
// Aumenta o número de timeouts para MQTT e NTP funcionarem juntos
#ifndef MEMP_NUM_SYS_TIMEOUT
#define MEMP_NUM_SYS_TIMEOUT        10
#endif

// --- Opções SNTP (NTP) ---
#ifndef LWIP_SNTP
#define LWIP_SNTP                   1
#endif
// Habilita o uso de nomes de servidor (DNS) para SNTP
#ifndef SNTP_SERVER_DNS
#define SNTP_SERVER_DNS             1
#endif

#endif
