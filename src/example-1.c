
// RENAN BELEM BIAVATI
// CIÊNCIA DA COMPUTAÇÃO 7º PERÍODO

#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include <basic_io.h>

// Parâmetros de Saúde
#define min_frequencia_cardiaca 20
#define max_frequencia_cardiaca 140
#define min_saturacao_oxigenio 80
#define max_saturacao_oxigenio 100
#define min_temperatura 34
#define max_temperatura 41

// Função para gerar um número aleatório entre dois valores
int gerar_numero_aleatorio(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Monitorar Batimentos Cardíacos
void batimentos_cardiacos(void* pvParameters) {
    while (1) {
        // Frequência cardíaca aleatória
        int frequencia_cardiaca = gerar_numero_aleatorio(max_frequencia_cardiaca, max_frequencia_cardiaca);
        vPrintStringAndNumber("Batimentos Cardiaco do paciente:\n", frequencia_cardiaca);

        // Verificando se está no intervalo normal
        if (frequencia_cardiaca < 50 || frequencia_cardiaca > 90) {
            vPrintStringAndNumber("Batimentos Cardiaco do paciente esta alterado:\n", frequencia_cardiaca);
        }

        // Aguarda próxima iteração
        vTaskDelay(1000);
    }
    // Deleta a tarefa quando não é necessária
    vTaskDelete(NULL);
}

// Monitor de Saturação Oxigênio
void saturacao_do_oxigenio(void* pvParameters) {
    while (1) {
        // Saturação de oxigênio aleatória
        int saturacao_oxigenio = gerar_numero_aleatorio(min_saturacao_oxigenio, max_saturacao_oxigenio);
        vPrintStringAndNumber("Saturacao de Oxigenio do paciente:\n", saturacao_oxigenio);

        // Verifica se a saturação está menor que 90
        if (saturacao_oxigenio < 90) {
            vPrintStringAndNumber("Saturacao de Oxigenio do paciente esta baixa:\n", saturacao_oxigenio);
        }

        // Aguarda próxima iteração
        vTaskDelay(1000);
    }
    // Deleta tarefa quando não é necessária
    vTaskDelete(NULL);
}

// Monitora Temperatura
void temperatura(void* pvParameters) {
    while (1) {
        // Gera temperatura aleatória
        int temperatura = gerar_numero_aleatorio(min_temperatura, max_temperatura);
        vPrintStringAndNumber("Temperatura do paciente:\n", temperatura);

        // Verifica se a temperatura está fora do intervalo considerado normal
        if (temperatura < 35 || temperatura > 37.5) {
            vPrintStringAndNumber("Temperatura do paciente esta alterada:\n", temperatura);
        }

        // Aguarda a próxima iteração
        vTaskDelay(1000);
    }
    // Deleta a tarefa quando não é necessária
    vTaskDelete(NULL);
}

// Função main
int main_(void) {
    // Cria tarefas
    xTaskCreate(batimentos_cardiacos, "Verificador de Batimentos Cardiaco", 1000, NULL, 1, NULL);
    xTaskCreate(saturacao_do_oxigenio, "Verificador de Saturacao de Oxigenio", 1000, NULL, 1, NULL);
    xTaskCreate(temperatura, "Verificador de Temperatura", 1000, NULL, 1, NULL);

    // Inicializa
    vTaskStartScheduler();
    return 0;
}
