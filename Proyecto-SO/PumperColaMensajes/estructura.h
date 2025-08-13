#ifndef ESTRUCTURA_H
#define ESTRUCTURA_H

#include <sys/types.h>  
#include <sys/ipc.h>    
#include <unistd.h>     
#include <stdio.h>      
#include <stdlib.h> 
#include <sys/msg.h>
#include <sys/wait.h>
#include <errno.h>
#include <time.h>
// Definir constantes

#define FILA_NORMAL 2
#define FILA_VIP 1

#define VIP_NORMAL -2 //para prioridad 

//Tiempos para los sleep
#define TIEMPO_ESPERA 2 //Tiempo para despachador, es grande para poder apreciar en la ejecución que le da prioridad a los vip.
#define TIEMPO_PREPARACIONH 1.7 //asumo que hamburguesa tarda mas que papas
#define TIEMPO_PREPARACIONP 1.1
#define TIEMPO_PREPARACIONV 1.5

//Mensajes para indicar el tipo del pedido que pide el cliente y recibe el despachaodr
#define TIPO_HAMBURGUESA 11
#define TIPO_VEGANO 12
#define TIPO_PAPAS 13
//Mensajes para enviar a los correspondientes empleados desde el despachador
#define DESPACHADOR_HAMBURGUESA 21
#define DESPACHADOR_VEGANO 22
#define DESPACHADOR_PAPAS 23
//Mensajes para termiancion de la preparacion de los combos, de parte de los empleados hacia los clientes
#define PEDIDO_LISTO_HAMBURGUESA 31
#define PEDIDO_LISTO_VEGANO 32
#define PEDIDO_LISTO_PAPAS 33

#define MUCHOS_CLIENTES 7 //para la fila
#define MAX_CLIENTE 40

// Tamaño de la estructura de mensaje
#define MSG_SIZE sizeof(struct mensaje_pedido) - sizeof(long)


// Estructura para almacenar los pedidos
struct mensaje_pedido {
    long tipo;  // Tipo de mensaje, usado para la cola
    int id_cliente;
    int es_vip; //1:VIP, 2:NO VIP
    int tipo_combo;
};
// Declarar la función generateKey
key_t generateKey();

// Implementación de la función generateKey
key_t generateKey() {
    int projectId = 14;
    char path[200];
    getcwd(path, sizeof(path));  // Obtener el directorio de trabajo actual
    key_t key = ftok(path, projectId);  // Generar clave única
    return key;
}

#endif 
