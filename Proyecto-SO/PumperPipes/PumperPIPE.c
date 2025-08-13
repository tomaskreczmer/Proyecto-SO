#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>

#define MAX_CLIENTES 140
#define VIP 1
#define NO_VIP 0


// Estructura para representar un pedido
typedef struct {
    int cliente_id;
    int tipo_p; // 0: hamburguesa, 1: vegano, 2: papas fritas
    int es_vip;
} Pedido;

// Función para establecer un pipe como no bloqueante
void setPipeNonBlocking(int pipe_fd) {
    int flags = fcntl(pipe_fd, F_GETFL, 0);
    fcntl(pipe_fd, F_SETFL, flags | O_NONBLOCK);
}

// Función para el proceso de despachador
void despachador(int fila_normal, int fila_vip, int write_hamburguesa, int write_vegano, int write_papas, int write_confirmarOrden) {
//Cierro pipes 

    Pedido pedido;

	//Despachador le da prioridad a los clientes VIP por sobre los no VIP
	
    while(1){
	sleep(1); //VIP
        while (read(fila_vip, &pedido, sizeof(Pedido)) > 0) {
	   
            printf("Despachador recibió pedido del cliente %d, VIP: %d, Tipo: %d y lo envió al empleado correspondiente.\n", 
                    pedido.cliente_id, pedido.es_vip, pedido.tipo_p);
            // Enviar el pedido al empleado correspondiente
            if (pedido.tipo_p == 0) { //se podría mejorar con un case
                write(write_hamburguesa, &pedido, sizeof(Pedido));
            } else if (pedido.tipo_p == 1) {
                write(write_vegano, &pedido, sizeof(Pedido));
            } else if (pedido.tipo_p == 2) {
                write(write_papas, &pedido, sizeof(Pedido));
            }
	    write(write_confirmarOrden,&pedido, sizeof(Pedido));// Despachaodr le avisa a cliente que su pedido fue despachado
	    sleep(1);
        }
//NO VIP
	    read(fila_normal, &pedido, sizeof(Pedido));
            printf("Despachador recibió pedido del cliente %d, VIP: %d, Tipo: %d y lo envió al empleado correspondiente.\n", 
                    pedido.cliente_id, pedido.es_vip, pedido.tipo_p);
            
            // Enviar el pedido al empleado correspondiente
            if (pedido.tipo_p == 0) {
                write(write_hamburguesa, &pedido, sizeof(Pedido));
            } else if (pedido.tipo_p == 1) {
                write(write_vegano, &pedido, sizeof(Pedido));
            } else if (pedido.tipo_p == 2) {
                write(write_papas, &pedido, sizeof(Pedido));
            }
	    write(write_confirmarOrden,&pedido, sizeof(Pedido));
	    sleep(1);
    
    }
}

// Función para un proceso empleado, misma funcion para cada tipo de empleado
void empleado(int read_pedidosDespachador,  int pedidos_listos, char* nombre_empleado) {
    Pedido pedido;

        while (read(read_pedidosDespachador, &pedido, sizeof(Pedido)) > 0) {
            printf("%s empieza a preparar un pedido\n", nombre_empleado);
	    fflush(stdout);
            sleep(1); // Simular tiempo de preparación
            printf("%s terminó un pedido \n", nombre_empleado);
            fflush(stdout);
	    write(pedidos_listos, &pedido, sizeof(Pedido));
        }
    }


// Función para el proceso cliente
void cliente(int pipe_escribirNormal, int pipe_escribirVIP, int pedidos_listosH,int pedidos_listosP,int pedidos_listosV,int id, int tipo_p, int es_vip,int pipe_confOrden) {
    
    Pedido pedido;
    pedido.cliente_id = id;
    pedido.tipo_p = tipo_p;
    pedido.es_vip = es_vip;
    srand48(time(NULL)); 
    long cliente_impaciente= lrand48() % 8; //Randon para los clientes que deciden irse
    if( cliente_impaciente== 5){
        printf("El cliente %d es impaciente y decide retirarse del local sin pedir nada\n", id);
        return;
    }

    if(pedido.es_vip){
            printf("El cliente %d  llego a la fila VIP \n", id);
            write(pipe_escribirVIP, &pedido, sizeof(Pedido));
            printf("Cliente %d (VIP: %d) realizó su pedido de tipo %d\n", id, es_vip, tipo_p);
	    fflush(stdout);
	    read(pipe_confOrden, &pedido, sizeof(Pedido));
            printf("El cliente %d es informado de que su pedido ya está en la cocina \n", id); //Me asegura que un cliente no se pueda retirar hasta que minimamente el despachador haya recibido el pedido
    }
    else{
            printf("El cliente %d llego a la fila regular \n", id);
            write(pipe_escribirNormal, &pedido, sizeof(Pedido));
            printf("Cliente %d (VIP: %d) realizó su pedido de tipo %d\n", id, es_vip, tipo_p);
	    fflush(stdout);
	    read(pipe_confOrden, &pedido, sizeof(Pedido));
            printf("El cliente %d es informado de que su pedido ya está en la cocina \n", id);
    }

    
    
    sleep(1);

    //Parte final: los clientes se retiran con un pedido de su tipo. Se podría reemplazar los ifs por un case
    if(tipo_p == 0 ){
            read(pedidos_listosH, &pedido, sizeof(Pedido));
            printf("El cliente %d se retira contento con su pedido\n", id);
        }
    
    if(tipo_p == 1){
            read(pedidos_listosV, &pedido, sizeof(Pedido));
            printf("El cliente %d se retira contento con su pedido \n", id);
        
    }
    if(tipo_p == 2){
            read(pedidos_listosP, &pedido, sizeof(Pedido));
            printf("El cliente %d se retira contento con su pedido\n", id);
        }

    
 
    
}

int main() {
    int fila_normal[2], fila_vip[2], pipe_hamburguesa[2], pipe_vegano[2], pipe_papas[2], pipe_pedidos_listosH[2],pipe_pedidos_listosV[2],pipe_pedidos_listosP[2], pipe_confirmarOrden[2];

    pipe(fila_normal);
    pipe(fila_vip);
    pipe(pipe_hamburguesa);
    pipe(pipe_vegano);
    pipe(pipe_papas);
    pipe(pipe_pedidos_listosH);
    pipe(pipe_pedidos_listosV);
    pipe(pipe_pedidos_listosP);
    pipe(pipe_confirmarOrden);
    
  
    setPipeNonBlocking(fila_vip[0]);
  

    // Crear proceso despachador
    if (fork() == 0) {
//Cierro todos los pipes que no se van a usar
        close(fila_vip[1]);
        close(fila_normal[1]);
        close(pipe_hamburguesa[0]);
        close(pipe_vegano[0]);
        close(pipe_papas[0]);
	close(pipe_pedidos_listosH[0]);
	close(pipe_pedidos_listosH[1]);
	close(pipe_pedidos_listosV[0]);
	close(pipe_pedidos_listosV[1]);
	close(pipe_pedidos_listosP[0]);
	close(pipe_pedidos_listosP[1]);
	close(pipe_confirmarOrden[0]);
        despachador(fila_normal[0], fila_vip[0], pipe_hamburguesa[1], pipe_vegano[1], pipe_papas[1],pipe_confirmarOrden[1]);
        exit(0);
    }

    // Crear procesos empleados
    if (fork() == 0) {
	close(fila_vip[0]);
        close(fila_normal[0]);
	 close(fila_vip[1]);
        close(fila_normal[1]);
        close(pipe_hamburguesa[1]);
	close(pipe_pedidos_listosH[0]);
	close(pipe_pedidos_listosV[0]);
	close(pipe_pedidos_listosV[1]);
	close(pipe_pedidos_listosP[0]);
	close(pipe_pedidos_listosP[1]);
        close(pipe_vegano[0]);
        close(pipe_vegano[1]);
        close(pipe_papas[0]);
	close(pipe_papas[1]);
	close(pipe_confirmarOrden[0]);
	close(pipe_confirmarOrden[1]);
        empleado(pipe_hamburguesa[0], pipe_pedidos_listosH[1],"Empleado Hamburguesas");
        exit(0);
    }

    if (fork() == 0) {
	close(fila_vip[0]);
        close(fila_normal[0]);
	 close(fila_vip[1]);
        close(fila_normal[1]);
        close(pipe_vegano[1]);
	close(pipe_pedidos_listosH[0]);
	close(pipe_pedidos_listosH[1]);
	close(pipe_pedidos_listosV[0]);
	close(pipe_pedidos_listosP[0]);
	close(pipe_pedidos_listosP[1]);
	close(pipe_papas[0]);
        close(pipe_papas[1]);
        close(pipe_hamburguesa[0]);
	close(pipe_hamburguesa[1]);
	close(pipe_confirmarOrden[0]);
	close(pipe_confirmarOrden[1]);
        empleado(pipe_vegano[0],pipe_pedidos_listosV[1], "Empleado Vegano");
        exit(0);
    }
	
	//2 empleados para las papas
    if (fork() == 0) {
	close(fila_vip[0]);
        close(fila_normal[0]);
	 close(fila_vip[1]);
        close(fila_normal[1]);
        close(pipe_papas[1]);
	close(pipe_pedidos_listosH[0]);
	close(pipe_pedidos_listosH[1]);
	close(pipe_pedidos_listosV[0]);
	close(pipe_pedidos_listosV[1]);
	close(pipe_pedidos_listosP[0]);
	close(pipe_vegano[0]);
        close(pipe_vegano[1]);
        close(pipe_hamburguesa[0]);
	close(pipe_hamburguesa[1]);
	close(pipe_confirmarOrden[0]);
	close(pipe_confirmarOrden[1]);
	
        empleado(pipe_papas[0], pipe_pedidos_listosP[1],"Empleado Papas 1 ");
        exit(0);
    }
   if (fork() == 0) {
	close(fila_vip[0]);
        close(fila_normal[0]);
	 close(fila_vip[1]);
        close(fila_normal[1]);
        close(pipe_papas[1]);
	close(pipe_pedidos_listosH[0]);
	close(pipe_pedidos_listosH[1]);
	close(pipe_pedidos_listosV[0]);
	close(pipe_pedidos_listosV[1]);
	close(pipe_pedidos_listosP[0]);
	close(pipe_vegano[0]);
        close(pipe_vegano[1]);
        close(pipe_hamburguesa[0]);
	close(pipe_hamburguesa[1]);
	close(pipe_confirmarOrden[0]);
	close(pipe_confirmarOrden[1]);
	
        empleado(pipe_papas[0], pipe_pedidos_listosP[1],"Empleado Papas 2 ");
        exit(0);
    }



    for (int i = 0; i < MAX_CLIENTES; i++) {
        if (fork() == 0) {
            close(pipe_papas[1]);
	    close(pipe_papas[0]);
	    close(pipe_vegano[0]);
            close(pipe_vegano[1]);
            close(pipe_hamburguesa[0]);
	    close(pipe_hamburguesa[1]);
	   
	    close(pipe_pedidos_listosH[1]);
	    
	    close(pipe_pedidos_listosV[1]);
	   
	    close(pipe_pedidos_listosP[1]);
            close(fila_vip[0]);
            close(fila_normal[0]);
	    close(pipe_confirmarOrden[1]);
            cliente(fila_normal[1], fila_vip[1], pipe_pedidos_listosH[0],pipe_pedidos_listosV[0],pipe_pedidos_listosP[0],i, i % 3, i % 5== 0 ? VIP : NO_VIP,pipe_confirmarOrden[0]);
            exit(0);
        }
        sleep(1); // Simular llegada de clientes
    }

    // Esperar a que todos los procesos terminen
    for (int i = 0; i < MAX_CLIENTES+4; i++) {
        wait(NULL);
    }

    close(fila_vip[1]);
    close(fila_normal[1]);
    close(pipe_hamburguesa[1]);
    close(pipe_vegano[1]);
    close(pipe_papas[1]);
    close(pipe_pedidos_listosH[1]);
    close(pipe_pedidos_listosV[1]);
    close(pipe_pedidos_listosP[1]);
    close(pipe_confirmarOrden[1]);

    return 0;
}
