#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#define maxTemp 40 // Temperatura máxima definida

// Variáveis globais
char display[100]; // Variável global simulando o display
SemaphoreHandle_t mutex; // Semáforo mutex para controlar o acesso à variável display

// Função para imprimir mensagem na tela
void vPrintString(const char *pcString) {
    printf("%s", pcString);
}

// Função da primeira tarefa (vTask1)
void vTask1(void *pvParameters) {
    time_t segundos;
    struct tm *datetimeNow;

    while(1) {
        // Obtendo o tempo atual sem segundos
        time(&segundos);
        // Convertendo unidade de segundos para o tempo local
        datetimeNow = localtime(&segundos);
        // Obtendo dia, mês e ano
        int dia = datetimeNow->tm_mday;
        int mes = datetimeNow->tm_mon + 1;
        int ano = datetimeNow->tm_year + 1900;

        // Bloqueia o acesso ao display para garantir exclusão mútua
        xSemaphoreTake(mutex, portMAX_DELAY);

        // Escreve mensagem no display
        sprintf(display, "Task %ld - Data: %02d/%02d/%d\n", (long)pvParameters, dia, mes, ano);
        // Imprime mensagem do display na tela
        vPrintString(display);

        // Libera o acesso ao display
        xSemaphoreGive(mutex);

        // Aguarda um intervalo antes de continuar
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// Função da segunda tarefa (vTask2)
void vTask2(void *pvParameters) {
    time_t segundos;
    struct tm *datetimeNow;

    while(1) {
        // Obtendo o tempo atual sem segundos
        time(&segundos);
        // Convertendo unidade de segundos para o tempo local
        datetimeNow = localtime(&segundos);
        // Obtendo hora, minutos e segundos
        int hour = datetimeNow->tm_hour;
        int min = datetimeNow->tm_min;
        int sec = datetimeNow->tm_sec;

        // Bloqueia o acesso ao display para garantir exclusão mútua
        xSemaphoreTake(mutex, portMAX_DELAY);

        // Escreve mensagem no display
        sprintf(display, "Task %ld - Hora: %02d:%02d:%02d\n", (long)pvParameters, hour, min, sec);
        // Imprime mensagem do display na tela
        vPrintString(display);

        // Libera o acesso ao display
        xSemaphoreGive(mutex);

        // Aguarda um intervalo antes de continuar
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// Função da terceira tarefa (vTask3)
void vTask3(void *pvParameters) {
    while(1) {
        // Obtendo uma temperatura aleatória
        float temp = ((float)rand() / (float)(RAND_MAX)) * maxTemp;

        // Bloqueia o acesso ao display para garantir exclusão mútua
        xSemaphoreTake(mutex, portMAX_DELAY);

        // Escreve mensagem no display
        sprintf(display, "Task %ld - Curitiba %.2fºC\n", (long)pvParameters, temp);
        // Imprime mensagem do display na tela
        vPrintString(display);

        // Libera o acesso ao display
        xSemaphoreGive(mutex);

        // Aguarda um intervalo antes de continuar
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void) {
    // Inicializa o semáforo mutex
    mutex = xSemaphoreCreateMutex();

    // Cria as três tarefas com mesma prioridade
    xTaskCreate(vTask1, "Task1", configMINIMAL_STACK_SIZE, (void *)1, tskIDLE_PRIORITY, NULL);
    xTaskCreate(vTask2, "Task2", configMINIMAL_STACK_SIZE, (void *)2, tskIDLE_PRIORITY, NULL);
    xTaskCreate(vTask3, "Task3", configMINIMAL_STACK_SIZE, (void *)3, tskIDLE_PRIORITY, NULL);

    // Inicia o agendador de tarefas
    vTaskStartScheduler();

    return 0;
}
