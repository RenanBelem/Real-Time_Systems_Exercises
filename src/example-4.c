
//ALUNOS: HENRIQUE CONCEIÇÃO; RENAN BELEM; VITORIA IZABEL
//CURSO: CIENCIA DA COMPUTAÇÃO

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "basic_io.h"
#include <stdio.h>
#include <stdlib.h>

// Definição das variáveis de velocidade dos motores
volatile long velMotor[4] = { 0, 0, 0, 0 };
volatile long sentido[10];
volatile long direcao[10];
volatile long orientacao[10];

SemaphoreHandle_t semaphore;

// Função das tarefas
void task_arfagem(void* pvParameters);
void task_rolagem(void* pvParameters);
void task_guinada(void* pvParameters);
void task_radio(void* pvParameters);

int main_(void) {
    // Criação do semáforo
    semaphore = xSemaphoreCreateBinary();

    // Criação das tarefas
    xTaskCreate(task_arfagem, "Arfagem", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL);
    xTaskCreate(task_rolagem, "Rolagem", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL);
    xTaskCreate(task_guinada, "Guinada", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL);
    xTaskCreate(task_radio, "Radio", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);

    // Inicialização do FreeRTOS scheduler
    vTaskStartScheduler();

    return 0;
}

void task_arfagem(void* pvParameters) {
    while (1) {
        xSemaphoreTake(semaphore, portMAX_DELAY);
        if (strcmp(direcao, "frente") == 0) {
            // Simula a manobra de arfagem para frente
            // Incrementa a velocidade dos motores correspondente
            printf("Manobra: Arfagem para frente\n");
            for (int i = 0; i < 4; i++) {
                velMotor[i] += 25;
            }
        }
        else {
            // Simula a manobra de arfagem para tras
            // Decrementa a velocidade dos motores correspondente
            printf("Manobra: Arfagem para tras\n");
            for (int i = 0; i < 4; i++) {
                velMotor[i] -= 25;
            }
        }
        printf("Velocidade dos motores: %ld %ld %ld %ld\n", velMotor[0], velMotor[1], velMotor[2], velMotor[3]);
        xSemaphoreGive(semaphore);
        vTaskDelay(pdMS_TO_TICKS(40));
    }
}

void task_rolagem(void* pvParameters) {
    while (1) {
        xSemaphoreTake(semaphore, portMAX_DELAY);
        if (strcmp(orientacao, "direita") == 0) {
            // Simula a manobra de rolagem para direita
            // Incrementa a velocidade dos motores correspondente
            printf("Manobra: Rolagem para direita\n");
            for (int i = 0; i < 4; i += 3) {
                velMotor[i] += 50;
            }
            for (int i = 1; i < 4; i += 2) {
                velMotor[i] -= 50;
            }
        }
        else {
            // Simula a manobra de rolagem para esquerda
            // Decrementa a velocidade dos motores correspondente
            printf("Manobra: Rolagem para esquerda\n");
            for (int i = 0; i < 4; i += 3) {
                velMotor[i] -= 50;
            }
            for (int i = 1; i < 4; i += 2) {
                velMotor[i] += 50;
            }
        }
        printf("Velocidade dos motores: %ld %ld %ld %ld\n", velMotor[0], velMotor[1], velMotor[2], velMotor[3]);
        xSemaphoreGive(semaphore);
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void task_guinada(void* pvParameters) {
    while (1) {
        xSemaphoreTake(semaphore, portMAX_DELAY);
        if (strcmp(sentido, "horario") == 0) {
            // Simula a manobra de guinada no sentido horario
            // Incrementa a velocidade dos motores correspondente
            printf("Manobra: Guinada no sentido horario\n");
            for (int i = 0; i < 2; i++) {
                velMotor[i] += 100;
                velMotor[i + 2] -= 100;
            }
        }
        else {
            // Simula a manobra de guinada no sentido anti-horario
            // Decrementa a velocidade dos motores correspondente
            printf("Manobra: Guinada no sentido anti-horario\n");
            for (int i = 0; i < 2; i++) {
                velMotor[i] -= 100;
                velMotor[i + 2] += 100;
            }
        }
        printf("Velocidade dos motores: %ld %ld %ld %ld\n", velMotor[0], velMotor[1], velMotor[2], velMotor[3]);
        xSemaphoreGive(semaphore);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void task_radio(void* pvParameters) {
    while (1) {
        // Sorteio dos valores para as manobras
        long x = rand() % 100;
        long y = rand() % 100;
        long z = rand() % 100;

        // Determinação das manobras com base nos números sorteados
        if (x % 2 == 0) {
            sprintf(sentido, "horario");
        }
        else {
            sprintf(sentido, "antihorario");
        }

        if (y % 2 == 0) {
            sprintf(direcao, "frente");
        }
        else {
            sprintf(direcao, "tras");
        }

        if (z % 2 == 0) {
            sprintf(orientacao, "direita");
        }
        else {
            sprintf(orientacao, "esquerda");
        }

        // Liberar o semáforo após modificar as variáveis globais
        xSemaphoreGive(semaphore);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

