#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define ELVES 3
#define REINDEER 9


sem_t  sem_santa, sem_reindeer, sem_elvesProblem, sem_elvesWait, sem_reindeerWait, genElves, genReindeer;
pthread_mutex_t emutex, rmutex;

void* elveV(void* args){
	while(1){
		sem_wait(&genElves);		//Espera a que la funcion de santa genere 3 elfos
		sem_wait(&sem_elvesProblem);
		printf("Hay un elfo con un problema\n");
		fflush(stdout);
		sleep(1);
		pthread_mutex_lock(&emutex);
			if(sem_trywait(&sem_elvesProblem) == 0){			//Chequeo que sea el ultimo elf
				sem_post(&sem_elvesProblem);					
				sem_post(&genElves);		
			}else{ //ultimo elfo
				printf("3 elfos tienen un problema\n");
				sem_post(&sem_santa);					//3 elfos, despierto a santa
				sem_post(&sem_elvesWait);
			}
		pthread_mutex_unlock(&emutex);
	}

}

void* reindeerV(void* args){
	while(1){
		sem_wait(&genReindeer);						//Espera a que la funcion de santa genere 9 renos
		sem_wait(&sem_reindeer);							
		printf("Arriba un reno al polo norte\n" );
		fflush(stdout);
		sleep(1);
		pthread_mutex_lock(&rmutex);
			if(sem_trywait(&sem_reindeer) == 0){
				sem_post(&sem_reindeer);			//Chequeo que sea el ultimo reno
				sem_post(&genReindeer);				
			}else{ //ultimo reno
				printf("Renos necesitan a Santa \n" );
				fflush(stdout);
				sem_post(&sem_santa);					//9 renos, despierto a santa
				sem_post(&sem_reindeerWait);
			}
		pthread_mutex_unlock(&rmutex);
	}
	
}

void* santaV(void* args){
	while(1){
		//SANTA DURMIENDO
		sem_wait(&sem_santa);
		printf("Santa se despierta\n");
		fflush(stdout);
		if(sem_trywait(&sem_reindeerWait) == 0){	 //ambos al mismo tiempo prioridad" a los renos y luego elfos				//Chequea si hay renos esperando
			printf("Santa prepara el trineo para los renos\n" );
			fflush(stdout);
			sleep(1);
			sem_post(&genReindeer);
			if(sem_trywait(&sem_elvesWait) == 0){				//Chequea si hay TAMBIEN elfos esperando
				sem_post(&sem_elvesWait);						
				sem_wait(&sem_santa);
			}							
			for(int i = 0; i < REINDEER; i++){
				sem_post(&sem_reindeer);
			}							
		}
		if(sem_trywait(&sem_elvesWait) == 0){
			printf("Santa ayuda a los  3 elfos con sus problemas \n" );
			fflush(stdout);
			sleep(1);
			sem_post(&genElves);
			for(int i = 0; i < ELVES; i++){
				sem_post(&sem_elvesProblem);
			}
			if(sem_trywait(&sem_reindeerWait) == 0){
					sem_wait(&sem_santa);
					printf("Santa prepara el trineo para los renos\n");
					fflush(stdout);
					sleep(1);
					sem_post(&genReindeer);
					for(int i = 0; i < REINDEER; i++){
						sem_post(&sem_reindeer);
					}
				}
		}
			printf("Santa se duerme\n");
			fflush(stdout);
			sleep(1);
	}
	
}
	
int main(){
	sem_init(&sem_reindeer, 0, 9);
	sem_init(&sem_elvesProblem, 0, 3);
	sem_init(&sem_santa, 0, 0);
	sem_init(&sem_elvesWait, 0, 0);
	sem_init(&sem_reindeerWait, 0, 0);
	sem_init(&genElves, 0, 1);
	sem_init(&genReindeer, 0, 1);

	
	pthread_t elve[ELVES];
	pthread_t reindeer[REINDEER];
	pthread_t santa;
	
	pthread_mutex_init(&rmutex,NULL);
	pthread_mutex_init(&emutex,NULL);
		
	pthread_create(&santa, NULL, santaV, NULL);
	for(int i = 0; i < ELVES;i++){
		pthread_create(&elve[i], NULL, elveV, NULL);
	}
	for(int i = 0; i < REINDEER;i++){
		pthread_create(&reindeer[i], NULL, reindeerV, NULL);
	}
	
	pthread_join(santa,NULL);
	for(int i = 0; i < ELVES;i++){
		pthread_join(elve[i], NULL);
	}
	for(int i = 0; i < REINDEER;i++){
		pthread_join(reindeer[i], NULL);
	}
	
	sem_destroy(&sem_elvesProblem);
	sem_destroy(&sem_reindeer);
	sem_destroy(&sem_santa);
	sem_destroy(&sem_elvesWait);
	sem_destroy(&sem_reindeerWait);
	sem_destroy(&genElves);
	sem_destroy(&genReindeer);
	
	pthread_mutex_destroy(&rmutex);
	pthread_mutex_destroy(&emutex);
	
	return 0;
}
