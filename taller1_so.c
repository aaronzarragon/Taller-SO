#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Recurso compartido
int variable_compartida = 0;

// Mutex para Exclusión Mutua en la variable compartida
pthread_mutex_t mutex_variable;

// Semáforos POSIX para Sincronización de secuencia
sem_t semA_C; // Notifica a C que A escribió Cifra 1
sem_t semC_B; // Notifica a B que C leyó y limpió la variable
sem_t semB_C; // Notifica a C que B escribió Cifra 2

// --- INTEGRANTE 1: Hilo A ---
void* HiloA(void* arg) {
    int cifra_a = 15;

    // Proteger escritura con Mutex e inicializar variable compartida
    pthread_mutex_lock(&mutex_variable);
    variable_compartida = cifra_a;
    printf("[Hilo A - Dev: Aaron Zarraga] Escribe Cifra 1 = %d en variable_compartida\n", variable_compartida);
    pthread_mutex_unlock(&mutex_variable);

    // Notificar a Hilo C
    sem_post(&semA_C);
    return NULL;
}

// --- INTEGRANTE 2: Hilo B ---
// --- INTEGRANTE 2 (Sebastianno Verrocchi): Hilo B ---
void* HiloB(void* arg) {
    int cifra_b = 27;

    printf("[Hilo B - Dev: Sebastianno Verrocchi] Paso 1: Iniciando, esperando a Hilo C...\n");

    // Esperar a que Hilo C haya leído Cifra 1 y limpiado la variable
    sem_wait(&semC_B);

    // Proteger escritura con Mutex y actualizar variable compartida
    pthread_mutex_lock(&mutex_variable);
    variable_compartida = cifra_b;
    printf("[Hilo B - Dev: Sebastianno Verrocchi] Paso 2: Escribe Cifra 2 = %d en variable_compartida\n", variable_compartida);
    pthread_mutex_unlock(&mutex_variable);

    // Notificar a Hilo C
    printf("[Hilo B - Dev: Sebastianno Verrocchi] Paso 3: Notificando a Hilo C...\n");
    sem_post(&semB_C);

    return NULL;
}

// --- INTEGRANTE 3: Hilo C ---
void* HiloC(void* arg) {
    int cifra1 = 0, cifra2 = 0;

    // TO-DO --- PARTE 1: Procesar Cifra 1 ---
    

    // TO-DO Dar paso a Hilo B

    // TO-DO --- PARTE 2: Procesar Cifra 2 y Consolidar ---


    // Renderizado final
    printf("\n================ RENDERIZADO DE RESULTADOS ================\n");
    printf("-> Cifra enviada por Hilo A: %d\n", cifra1);
    printf("-> Cifra enviada por Hilo B: %d\n", cifra2);
    printf("-> SUMA TOTAL CALCULADA POR HILO C: %d\n", cifra1 + cifra2);
    printf("===========================================================\n");

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t hA, hB, hC;

    // Inicialización de Mutex y Semáforos
    // sem_init(sem, pshared=0 [local al proceso], valor_inicial=0)
    pthread_mutex_init(&mutex_variable, NULL);
    sem_init(&semA_C, 0, 0);
    sem_init(&semC_B, 0, 0);
    sem_init(&semB_C, 0, 0);

    printf("=== INICIO DE LA PRUEBA DE FUEGO ===\n\n");

    // Creación de hilos en orden inverso para probar la sincronización
    pthread_create(&hC, NULL, HiloC, NULL);
    pthread_create(&hB, NULL, HiloB, NULL);
    pthread_create(&hA, NULL, HiloA, NULL);

    // Esperar a que terminen
    pthread_join(hA, NULL);
    pthread_join(hB, NULL);
    pthread_join(hC, NULL);

    // Destrucción de recursos
    sem_destroy(&semA_C);
    sem_destroy(&semC_B);
    sem_destroy(&semB_C);
    pthread_mutex_destroy(&mutex_variable);

    printf("\n=== FIN DE LA EJECUCIÓN ===\n");
    return 0;
}