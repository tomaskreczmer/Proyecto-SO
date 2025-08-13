
#include "estructura.h"

int main(){
    char numCliente[MAX_CLIENTE];
    char numPapas[2];
    char *argsClientes[] = {"./cliente", numCliente, NULL};
    char *argsDespachador[] = {"./despachador", NULL};
    char *argsPapas[] = {"./empleadoPapas", numPapas, NULL};
    char *argsVegano[] = {"./empleadoVegano", NULL};
    char *argsHamburguesa[] = {"./empleadoHamburguesa", NULL};
	key_t clave = generateKey();
	int idmsg = msgget(clave, 0666| IPC_CREAT);
	if(idmsg < 0){
		printf("error en la creación de la cola de mensajes\n");
		exit(1);
	}
	  
  
	struct mensaje_pedido pedido;
        pedido.tipo = MUCHOS_CLIENTES;
        for(int i=0; i<7; i++){
        msgsnd(idmsg , &pedido, MSG_SIZE,0); // 7 es "mucha gente" en la fila para los clientes en la fila. Este mensaje se vuelve a enviar cuando el despachador envia el pedido del cliente a la cocina, ahí es donde el cliente deja el lugar en la fila
      }


	int pidD = fork();
		if(pidD == 0){
			execv("./despachador", argsDespachador);
			exit(3);
		}
//dos empleados de papas
	for(int i =0; i<2;i++){
            int pidP = fork();
            sprintf(numPapas,"%d",i);
		    if(pidP == 0){
			    execv("./empleadoPapas", argsPapas);
			    exit(3);
		    }
        }
		

	int pidH = fork();
		if(pidH == 0){
			execv("./empleadoHamburguesa", argsHamburguesa);
			exit(3);
		}

        int pidV = fork();
		if(pidV == 0){
			execv("./empleadoVegano", argsVegano);
			exit(3);
		}


	for(int i =0; i<MAX_CLIENTE; i++){
		int pidC = fork();
		if(pidC == 0){
            		sprintf(numCliente,"%d",i);
			execv("./cliente", argsClientes);
			printf("error");
			exit(4);
		}
		sleep(1);
	}

	for(int i=0; i<MAX_CLIENTE;i++){
		wait(NULL);	
	}
	wait(NULL);
	wait(NULL);
	wait(NULL);
	wait(NULL);
	wait(NULL);
	return 0;
	
	
}
