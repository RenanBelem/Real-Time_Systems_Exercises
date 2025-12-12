
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include <basic_io.h>

// parametros de saude
#define min_frequencia_cardiaca 20
#define max_frequencia_cardiaca 140
#define min_saturacao_oxigenio 80
#define max_saturacao_oxigenio 100
#define min_temperatura 34
#define max_temperatura 41

// funcao para gerar um numero aleatorio entre dois valores
int gerar_numero_aleatorio(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// monitorar batimentos cardiacos
void batimentos_cardiacos(void* pvParameters) {
    while (1) {
        // frequencia cardiaca aleatoria
        int frequencia_cardiaca = gerar_numero_aleatorio(max_frequencia_cardiaca, max_frequencia_cardiaca);
        vPrintStringAndNumber("Batimentos Cardiaco do paciente:\n", frequencia_cardiaca);

        // verificando se está no intervalo normal
        if (frequencia_cardiaca < 50 || frequencia_cardiaca > 90) {
            vPrintStringAndNumber("Batimentos Cardiaco do paciente esta alterado:\n", frequencia_cardiaca);
        }

        // aguarda proxima iteracao
        vTaskDelay(1000);
    }
    // deleta a tarefa quando nao e necessaria
    vTaskDelete(NULL);
}

// monitor de saturacao oxigenio
void saturacao_do_oxigenio(void* pvParameters) {
    while (1) {
        // saturacao de oxigenio aleatoria
        int saturacao_oxigenio = gerar_numero_aleatorio(min_saturacao_oxigenio, max_saturacao_oxigenio);
        vPrintStringAndNumber("Saturacao de Oxigenio do paciente:\n", saturacao_oxigenio);

        // verifica se a saturacao esta menor que 90
        if (saturacao_oxigenio < 90) {
            vPrintStringAndNumber("Saturacao de Oxigenio do paciente esta baixa:\n", saturacao_oxigenio);
        }

        // aguarda proxima iteracao
        vTaskDelay(1000);
    }
    // deleta tarefa quando nao e necessaria
    vTaskDelete(NULL);
}

// monitora temperatura
void temperatura(void* pvParameters) {
    while (1) {
        // gera temperatura aleatoria
        int temperatura = gerar_numero_aleatorio(min_temperatura, max_temperatura);
        vPrintStringAndNumber("Temperatura do paciente:\n", temperatura);

        // verifica se a temperatura esta fora do intervalo considerado normal
        if (temperatura < 35 || temperatura > 37.5) {
            vPrintStringAndNumber("Temperatura do paciente esta alterada:\n", temperatura);
        }

        // aguarda a proxima iteracao
        vTaskDelay(1000);
    }
    // deleta a tarefa quando nao e necessaria
    vTaskDelete(NULL);
}

// funcao main
int main_(void) {

    // cria tarefa
    xTaskCreate(batimentos_cardiacos, "Verificador de Batimentos Cardiaco", 1000, NULL, 1, NULL);
    xTaskCreate(saturacao_do_oxigenio, "Verificador de Saturacao de Oxigenio", 1000, NULL, 1, NULL);
    xTaskCreate(temperatura, "Verificador de Temperatura", 1000, NULL, 1, NULL);

    // inicializa
    vTaskStartScheduler();

    return 0;
}
