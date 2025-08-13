#include "estructura.h"
int vip(int id){ //Funcion para hacer proporcional la cantidad de vip sobre normales
    if (id % 4 == 0) { 
    return 1; // Cliente VIP
    } else {
    return 2; // Cliente no VIP
}
}
int main(int argc, char*argv[]) {
    key_t clave = generateKey();
    int idmsg = msgget(clave, 0666);
    if (idmsg < 0) {
        printf("error al obtener la cola de mensajes\n");
        exit(1);
    }
    int id_cliente = atoi(argv[1]);
    srand(time(NULL));  
    srand(getpid());
    struct mensaje_pedido pedido;
    int es_vip = vip(id_cliente);  
    int tipoC = rand() % 3;
    int combo_tipo;
    if(tipoC == 0){ //dependiendo el tipo, el tipo de mensaje que le enviara al despachador
                      combo_tipo = TIPO_HAMBURGUESA;          
               }
    if(tipoC == 1){
                      combo_tipo = TIPO_VEGANO;          
                }
    if(tipoC == 2){
                      combo_tipo = TIPO_PAPAS;          
                }
      
    pedido.id_cliente = id_cliente;
    //si hay lugar en la fila, saca un mensaje de la fila
    if(msgrcv(idmsg , &pedido, MSG_SIZE, MUCHOS_CLIENTES, IPC_NOWAIT) != -1){
                printf("El cliente %d (%d VIP) llego a la fila \n",id_cliente, es_vip);
                fflush(stdout);
                if(es_vip==1){
                     pedido.tipo = FILA_VIP;           
                }
                else{
                    pedido.tipo = FILA_NORMAL;           
                }
                sleep(1);
                
                pedido.id_cliente = id_cliente;
                pedido.tipo_combo =combo_tipo;
                pedido.es_vip=es_vip;
                msgsnd(idmsg , &pedido, MSG_SIZE,0 ); //envio pedido al desapchador con tipo de mensaje corresp al tipo de combo elegido
                if(combo_tipo == TIPO_HAMBURGUESA){ //podria usarse un case
                    printf("Cliente %d (VIP: %d) realizó su pedido de combo de hamburguesa.\n", id_cliente, es_vip);
                    fflush(stdout);
                }
                if(combo_tipo == TIPO_VEGANO){
                    printf("Cliente %d (VIP: %d) realizó su pedido de combo vegano.\n", id_cliente, es_vip);
                    fflush(stdout);
                }
                if(combo_tipo == TIPO_PAPAS){
                    printf("Cliente %d (VIP: %d) realizó su pedido de combo de papas.\n", id_cliente, es_vip);
                    fflush(stdout);
                }
  
       }
   else{ //caso que hay "mucha gente" en la fila
            printf("Cliente %d (VIP: %d) ve muchas personas en la fia.\n",  id_cliente, es_vip);
            int cliente_impaciente= rand () % 2;
            if(cliente_impaciente== 0){
                printf("Cliente %d (VIP: %d) es impaciente y decide retirarse del local sin pedir nada.\n", id_cliente, es_vip);
                return 0;
           }
            else{
                printf("Cliente %d (VIP: %d) decide quedarse a pesar de la cantidad de gente que hay en la fila.\n", id_cliente, es_vip);
                    pedido.tipo = es_vip ? 2 : 1; 
                    pedido.id_cliente = id_cliente;
                    pedido.tipo_combo=combo_tipo;
                    pedido.es_vip=es_vip;
                    msgsnd(idmsg , &pedido, MSG_SIZE,0 );
 
                }
            
    }

//Parte final: los clientes agarran un pedido de su tipo. Se podria hacer con case
        if(combo_tipo == TIPO_HAMBURGUESA){
            msgrcv(idmsg , &pedido, MSG_SIZE, PEDIDO_LISTO_HAMBURGUESA, 0); // Esperar el pedido listo
            printf("El cliente %d se retira contento con su pedido de hamburguesa.\n", pedido.id_cliente);
            fflush(stdout);
            }
        else if(combo_tipo == TIPO_VEGANO){
         msgrcv(idmsg , &pedido, MSG_SIZE, PEDIDO_LISTO_VEGANO, 0); // Esperar el pedido listo
            printf("El cliente %d se retira contento con su pedido vegano.\n", pedido.id_cliente);
            fflush(stdout);
        }
        else{
             msgrcv(idmsg , &pedido, MSG_SIZE, PEDIDO_LISTO_PAPAS, 0); // Esperar el pedido listo
            printf("El cliente %d se retira contento con su pedido de papas.\n", pedido.id_cliente);
            fflush(stdout);
        }

    return 0;
}

