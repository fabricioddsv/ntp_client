// main.c
#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "ntp_client.h"
#include "hardware/rtc.h" // Usaremos a função de conversão de data/hora

// --- Centralizar configurações ---
#define WIFI_SSID           "NOME DO SEU WIFI"
#define WIFI_PASSWORD       "SENHA DO SEU WIFI"
#define NTP_SERVER          "pool.ntp.br" // Melhor usar o pool brasileiro
#define NTP_TIMEOUT_MS      5000
#define NTP_RESYNC_INTERVAL_MS 3600000 // Ressincronizar a cada 1 hora (3600 * 1000)

// Fuso horário de Brasília (UTC-3)
#define BRASILIA_OFFSET_SECONDS (-3 * 3600)

int main() {
    stdio_init_all();
    sleep_ms(2000);

    if (cyw43_arch_init()) {
        printf("Erro ao inicializar Wi-Fi\n");
        return -1;
    }

    cyw43_arch_enable_sta_mode();

    printf("Conectando ao Wi-Fi: %s ...\n", WIFI_SSID);
    if (cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_AES_PSK, 30000)) {
        printf("Falha ao conectar Wi-Fi!\n");
        return -1;
    }
    printf("Wi-Fi conectado!\n");

    // --- Variáveis para o relógio local ---
    bool time_synchronized = false;
    time_t current_utc_time = 0;
    uint32_t last_ntp_resync_ms = 0;

    // --- Loop de Sincronização Inicial ---
    printf("Obtendo hora NTP inicial...\n");
    while (!time_synchronized) {
        if (ntp_get_time(NTP_SERVER, NTP_TIMEOUT_MS)) {
            current_utc_time = ntp_get_last_time();
            time_synchronized = true;
            last_ntp_resync_ms = to_ms_since_boot(get_absolute_time());
            printf("Hora NTP obtida com sucesso!\n");
        } else {
            printf("Falha ao obter hora NTP. Tentando novamente em 5 segundos...\n");
            sleep_ms(5000);
        }
    }

    // --- Loop Principal da Aplicação ---
    while (true) {
        uint32_t now_ms = to_ms_since_boot(get_absolute_time());
        printf("\n");

        // 1. Verifica se é hora de ressincronizar com o servidor NTP
        if (now_ms - last_ntp_resync_ms > NTP_RESYNC_INTERVAL_MS) {
            printf("\n--- Ressincronizando com o NTP ---\n");
            if (ntp_get_time(NTP_SERVER, NTP_TIMEOUT_MS)) {
                current_utc_time = ntp_get_last_time(); // Corrige o relógio local
                last_ntp_resync_ms = now_ms;
                printf("Ressincronização bem-sucedida.\n");
            } else {
                printf("Falha na ressincronização. Usando relógio local.\n");
                // Não atualiza o last_ntp_resync_ms para tentar novamente mais tarde
            }
        }
        
        // 2. Calcula a hora local (Brasília)
        time_t brasili_time = current_utc_time + BRASILIA_OFFSET_SECONDS;
        struct tm *local_tm = gmtime(&brasili_time); // gmtime para evitar dupla conversão de fuso

        // 3. Imprime a hora formatada
        printf("\rHora de Brasília: %04d-%02d-%02d %02d:%02d:%02d",
               local_tm->tm_year + 1900,
               local_tm->tm_mon + 1,
               local_tm->tm_mday,
               local_tm->tm_hour,
               local_tm->tm_min,
               local_tm->tm_sec);
        fflush(stdout); // Garante que a linha seja impressa imediatamente

        // 4. Aguarda 1 segundo e incrementa o contador local
        sleep_ms(1000);
        current_utc_time++;
    }

    return 0;
}