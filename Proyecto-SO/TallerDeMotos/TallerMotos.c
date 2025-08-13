
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>  // Para sleep

// Semáforos para la sincronización
sem_t sem_ruedas, sem_cuadro, sem_motor, sem_pintura, sem_equipamiento;

//Secuencia RRCM(P o V)XRRCM(P o V)

// Funciones de los operarios
void* armar_ruedas(void* arg) {
    while (1) {
        sem_wait(&sem_ruedas);  // Espera para comenzar el armado de las ruedas
        printf("Operario 1: Armando una de las dos ruedas...\n");
        // Simulación del trabajo de armar ruedas
        sleep(1);
        printf("Operario 1: Rueda armada.\n");
        sem_post(&sem_cuadro);  // Permite al siguiente operario armar el cuadro
    }
    return NULL;
}

void* armar_cuadro(void* arg) {
    while (1) {
        sem_wait(&sem_cuadro);
        sem_wait(&sem_cuadro);  // Espera para comenzar el armado del cuadro
        printf("Operario 2: Armando el cuadro (chasis)...\n");
        // Simulación del trabajo de armar el cuadro
        sleep(1);
        printf("Operario 2: Cuadro completo.\n");
        sem_post(&sem_motor);   // Permite al siguiente operario agregar el motor
    }
    return NULL;
}

void* agregar_motor(void* arg) {
    while (1) {
        sem_wait(&sem_motor);   // Espera para comenzar a agregar el motor
        printf("Operario 3: Agregando el motor...\n");
        // Simulación del trabajo de agregar el motor
        sleep(1);
        printf("Operario 3: Motor agregado.\n");
        sem_post(&sem_pintura);  // Permite a uno de los pintores comenzar a pintar
    }
    return NULL;
}

void* pintar_rojo(void* arg) {
    while (1) {
        sem_wait(&sem_pintura);  // Espera para comenzar a pintar
        printf("Pintor 1: Pintando la moto de rojo...\n");
        // Simulación del trabajo de pintura
        sleep(1);
        printf("Pintor 1: Moto pintada de rojo.\n");

        sem_post(&sem_equipamiento);

    }
    return NULL;
}


void* pintar_verde(void* arg) {
    while (1) {
        sem_wait(&sem_pintura);  // Espera para comenzar a pintar
        printf("Pintor 1: Pintando la moto de verde...\n");
        // Simulación del trabajo de pintura
        sleep(1);
        printf("Pintor 1: Moto pintada de verde.\n");

        sem_post(&sem_equipamiento);
    }
    return NULL;
}


void* agregar_equipamiento(void* arg) {
    while (1) {
        sem_wait(&sem_equipamiento);  // Espera para comenzar a agregar el equipamiento extra

        printf("Moto terminada\n");
        sem_post(&sem_ruedas);
        sem_post(&sem_ruedas);

        sem_wait(&sem_equipamiento);//al segundo wait agrega equipamiento extra
        printf("Operario 6: Agregando equipamiento extra a la moto.\n");
            // Simulación del trabajo de agregar equipamiento extra
        sleep(1);
        printf("Operario 6: Equipamiento extra agregado a la moto y moto terminada.\n");


        // Aquí termina la fabricación de una moto con equipamiento extra, y comienza el ciclo para la siguiente
        sem_post(&sem_ruedas);
        sem_post(&sem_ruedas);
       
    }
    return NULL;
}

int main() {
    // Inicialización de semáforos
    sem_init(&sem_ruedas, 0, 2);  // Empieza con 2 porque el primer operario comienza el ciclo
    sem_init(&sem_cuadro, 0, 0);
    sem_init(&sem_motor, 0, 0);
    sem_init(&sem_pintura, 0, 0);
    sem_init(&sem_equipamiento, 0, 0);





    // Creación de los hilos
    pthread_t hilo_ruedas, hilo_cuadro, hilo_motor, hilo_pintor1, hilo_pintor2, hilo_equipamiento;
    pthread_create(&hilo_ruedas, NULL, armar_ruedas, NULL);
    pthread_create(&hilo_cuadro, NULL, armar_cuadro, NULL);
    pthread_create(&hilo_motor, NULL, agregar_motor, NULL);
    pthread_create(&hilo_pintor1, NULL, pintar_verde, NULL);
    pthread_create(&hilo_pintor2, NULL, pintar_rojo, NULL);
    pthread_create(&hilo_equipamiento, NULL, agregar_equipamiento, NULL);

    // Espera indefinida a los hilos (en este caso, los hilos corren indefinidamente)
    pthread_join(hilo_ruedas, NULL);
    pthread_join(hilo_cuadro, NULL);
    pthread_join(hilo_motor, NULL);
    pthread_join(hilo_pintor1, NULL);
    pthread_join(hilo_pintor2, NULL);
    pthread_join(hilo_equipamiento, NULL);

    // Destrucción de los semáforos
    sem_destroy(&sem_ruedas);
    sem_destroy(&sem_cuadro);
    sem_destroy(&sem_motor);
    sem_destroy(&sem_pintura);
    sem_destroy(&sem_equipamiento);


    return 0;
}
