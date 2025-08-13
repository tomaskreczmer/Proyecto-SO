#include "estructura.h"

int main() {
    key_t clave = generateKey();
    int idmsg = msgget(clave, 0666);
    if (idmsg < 0) {
        printf("error al obtener la cola de mensajes\n");
        exit(1);
    }
    struct mensaje_pedido pedido;
   while (1) {
        sleep(TIEMPO_ESPERA);
        // El despachador le da prioridad a los cliente vip por sobre los no vip 
         msgrcv(idmsg , &pedido, MSG_SIZE, VIP_NORMAL, 0); //rcv con prioridad
            // Enviar el pedido a la cola correspondiente según el tipo de combo
            if (pedido.tipo_combo == TIPO_HAMBURGUESA) {
                printf("Despachador: Pedido del cliente %d (VIP %d)(Hamburguesa) enviado a la cocina.\n",pedido.id_cliente, pedido.es_vip);
                fflush(stdout);
                pedido.tipo = DESPACHADOR_HAMBURGUESA;
                msgsnd(idmsg, &pedido, MSG_SIZE, 0);
                pedido.tipo = MUCHOS_CLIENTES;// Cliente deja el lugar en la fila, ya no lo ocupa más
                msgsnd(idmsg , &pedido, MSG_SIZE,0 );
               
                
            } else if (pedido.tipo_combo == TIPO_VEGANO) {
                printf("Despachador: Pedido del cliente %d (VIP %d)(Vegano) enviado a la coocina.\n",pedido.id_cliente, pedido.es_vip );
                fflush(stdout);
                pedido.tipo = DESPACHADOR_VEGANO;
                msgsnd(idmsg , &pedido, MSG_SIZE, 0);
                pedido.tipo = MUCHOS_CLIENTES;// Cleinte deja el lugar en la fila, ya no lo ocupa más
                msgsnd(idmsg , &pedido, MSG_SIZE,0 );
                
            } else if (pedido.tipo_combo == TIPO_PAPAS) {
                printf("Despachador: Pedido del cliente %d (VIP %d) (Papas) enviado a la cocina.\n", pedido.id_cliente, pedido.es_vip );
                fflush(stdout);
                pedido.tipo = DESPACHADOR_PAPAS;
                msgsnd(idmsg , &pedido, MSG_SIZE, 0);
                pedido.tipo = MUCHOS_CLIENTES;// Cliente deja el lugar en la fila, ya no lo ocupa más
                msgsnd(idmsg , &pedido, MSG_SIZE,0 );
            }
          
        }

      
        sleep(TIEMPO_ESPERA);

}

