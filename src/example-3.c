//Alunos: RENAN BELEM BIAVATI; VITÓRIA IZABEL MENDES PINTO
//Curso: CIÊNCIA DA COMPUTAÇÃO

#include "FreeRTOS.h"
#include "task.h"
#include "basic_io.h"
#include <stdio.h>

// Definição das variáveis de velocidade dos motores
int motor_speed[4] = { 0, 0, 0, 0 };

// Função das tarefas
void task_arfagem(void* pvParameters);
void task_rolagem(void* pvParameters);
void task_guinada(void* pvParameters);

int main_(void) {
    // Criação das tarefas
    xTaskCreate(task_arfagem, "Arfagem", configMINIMAL_STACK_SIZE, "frente", tskIDLE_PRIORITY, NULL);
    xTaskCreate(task_rolagem, "Rolagem", configMINIMAL_STACK_SIZE, "direita", tskIDLE_PRIORITY, NULL);
    xTaskCreate(task_guinada, "Guinada", configMINIMAL_STACK_SIZE, "horario", tskIDLE_PRIORITY, NULL);

    // Inicialização do FreeRTOS scheduler
    vTaskStartScheduler();

    return 0;
}

void task_arfagem(void* pvParameters) {
    char* direction = (char*)pvParameters;
    while (1) {
        if (strcmp(direction, "frente") == 0) {
            // Simula a manobra de arfagem para frente
            // Incrementa a velocidade dos motores correspondente
            // Pausa por 40ms
            printf("Manobra: Arfagem para frente\n");
            for (int i = 0; i < 4; i++) {
                motor_speed[i] += 25;
            }
        }
        else {
            // Simula a manobra de arfagem para trás
            // Decrementa a velocidade dos motores correspondente
            // Pausa por 40ms
            printf("Manobra: Arfagem para trás\n");
            for (int i = 0; i < 4; i++) {
                motor_speed[i] -= 25;
            }
        }
        printf("Velocidade dos motores: %d %d %d %d\n", motor_speed[0], motor_speed[1], motor_speed[2], motor_speed[3]);
        vTaskDelay(pdMS_TO_TICKS(40));
    }
    vTaskDelete(NULL); // Exclusão explícita da tarefa
}

void task_rolagem(void* pvParameters) {
    char* direction = (char*)pvParameters;
    while (1) {
        if (strcmp(direction, "direita") == 0) {
            // Simula a manobra de rolagem para direita
            // Incrementa a velocidade dos motores correspondente
            // Pausa por 20ms
            printf("Manobra: Rolagem para direita\n");
            for (int i = 0; i < 4; i += 3) {
                motor_speed[i] += 50;
            }
            for (int i = 1; i < 4; i += 2) {
                motor_speed[i] -= 50;
            }
        }
        else {
            // Simula a manobra de rolagem para esquerda
            // Decrementa a velocidade dos motores correspondente
            // Pausa por 20ms
            printf("Manobra: Rolagem para esquerda\n");
            for (int i = 0; i < 4; i += 3) {
                motor_speed[i] -= 50;
            }
            for (int i = 1; i < 4; i += 2) {
                motor_speed[i] += 50;
            }
        }
        printf("Velocidade dos motores: %d %d %d %d\n", motor_speed[0], motor_speed[1], motor_speed[2], motor_speed[3]);
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    vTaskDelete(NULL); // Exclusão explícita da tarefa
}

void task_guinada(void* pvParameters) {
    char* direction = (char*)pvParameters;
    while (1) {
        if (strcmp(direction, "horario") == 0) {
            // Simula a manobra de guinada no sentido horário
            // Incrementa a velocidade dos motores correspondente
            // Pausa por 10ms
            printf("Manobra: Guinada no sentido horário\n");
            for (int i = 0; i < 2; i++) {
                motor_speed[i] += 100;
                motor_speed[i + 2] -= 100;
            }
        }
        else {
            // Simula a manobra de guinada no sentido anti-horário
            // Decrementa a velocidade dos motores correspondente
            // Pausa por 10ms
            printf("Manobra: Guinada no sentido anti-horário\n");
            for (int i = 0; i < 2; i++) {
                motor_speed[i] -= 100;
                motor_speed[i + 2] += 100;
            }
        }
        printf("Velocidade dos motores: %d %d %d %d\n", motor_speed[0], motor_speed[1], motor_speed[2], motor_speed[3]);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    vTaskDelete(NULL); // Exclusão explícita da tarefa
}