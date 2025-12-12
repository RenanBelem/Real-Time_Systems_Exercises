# Exercícios de Sistemas em Tempo Real (FreeRTOS & Contiki)

Este repositório contém um conjunto de exercícios práticos e teóricos desenvolvidos no âmbito de estudos de Ciência da Computação. O foco principal é a programação de sistemas em tempo real, utilizando os sistemas operativos **FreeRTOS** e **Contiki OS** para simular gestão de tarefas, controlo de recursos e monitorização de sensores.

---

## 📂 Estrutura dos Ficheiros

Os ficheiros estão divididos em duas categorias principais de acordo com o Sistema Operativo utilizado.

### 1. Projetos FreeRTOS (`.c`)
Estes exemplos demonstram o uso de *tasks*, *semaphores* e *mutexes* para escalonamento e sincronização.

* **`example-3.c` - Controlo de Motores de Drone (Básico)**
    * **Descrição:** Simulação do controlo de estabilidade de um drone.
    * **Funcionalidade:** Implementa três tarefas (`task_arfagem`, `task_rolagem`, `task_guinada`) que ajustam a velocidade de 4 motores com base em parâmetros de direção ("frente", "direita", "horario").
    * **Conceitos:** Criação de Tarefas (`xTaskCreate`), `vTaskDelay`.

* **`example-4.c` - Controlo de Drone com Rádio e Semáforos**
    * **Descrição:** Uma versão mais complexa do exercício do drone.
    * **Funcionalidade:** Inclui uma tarefa de rádio (`task_radio`) que sorteia manobras aleatórias e comunica com as tarefas de controlo motor através de variáveis globais protegidas.
    * **Conceitos:** Uso de **Semáforos Binários** (`xSemaphoreCreateBinary`) para sincronização entre a receção de comandos e a atuação nos motores.

* **`example.c` & `example-1.c` - Monitorização de Saúde**
    * **Descrição:** Sistema de monitorização de sinais vitais de um paciente.
    * **Funcionalidade:** Tarefas independentes geram valores aleatórios para:
        * Batimentos Cardíacos (20-140 bpm).
        * Saturação de Oxigénio (80-100%).
        * Temperatura (34-41ºC).
    * Emite alertas via consola se os valores saírem dos intervalos normais.

* **`example-2.c` - Gestão de Recursos Partilhados (Mutex)**
    * **Descrição:** Simulação de um *display* partilhado por múltiplas tarefas.
    * **Funcionalidade:** Três tarefas tentam escrever num *buffer* global (`display`):
        * Task 1: Data e Hora.
        * Task 2: Humidade (simulada).
        * Task 3: Temperatura (simulada).
    * **Conceitos:** Uso de **Mutex** (`xSemaphoreCreateMutex`) para garantir exclusão mútua e evitar condições de corrida ao aceder à variável global e à função `printf`.

---

### 2. Projetos Contiki OS (`.txt`)
Estes ficheiros contêm código C adaptado para o sistema Contiki (geralmente usado em IoT e redes de sensores) e explicações teóricas.

* **`socps.txt` & `socps-2.txt` - Sensores de Saúde IoT**
    * **Descrição:** Implementação de processos (`PROCESS_THREAD`) para monitorização de saúde, similar aos exemplos do FreeRTOS, mas usando a arquitetura orientada a eventos do Contiki.
    * **Funcionalidade:**
        * Processos para Batimentos, Saturação e Temperatura.
        * Uso de `etimer` para temporização de eventos.
        * Comunicação entre processos via `process_post` para enviar alertas a um processo central de gestão de eventos.

* **`TDE2.txt` - Conceitos Teóricos do Contiki**
    * **Descrição:** Respostas a um Trabalho Discente Efetivo (TDE).
    * **Conteúdo:** Explicação detalhada das macros fundamentais do Contiki:
        * `PROCESS()`: Definição e declaração.
        * `PROCESS_BEGIN()` / `PROCESS_END()`: Controlo do fluxo da *thread*.
        * `AUTOSTART_PROCESSES()`: Inicialização automática de processos no arranque do *kernel*.

---

## 🛠️ Requisitos para Execução

Para compilar e executar estes códigos, são necessários os seguintes ambientes:

1.  **Para os ficheiros FreeRTOS:**
    * Um ambiente de desenvolvimento configurado com o *kernel* do FreeRTOS (ex: ESP-IDF, STM32CubeIDE ou simuladores POSIX).
    * Bibliotecas padrão `stdio.h`, `stdlib.h` e `time.h`.

2.  **Para os ficheiros Contiki:**
    * Ambiente Contiki-NG ou Contiki OS "clássico".
    * Simulador **Cooja** (recomendado para testar a interação dos processos de rede/sensores).
    * Compilador GCC para a arquitetura alvo (ex: msp430-gcc).
