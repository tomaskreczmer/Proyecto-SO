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
        msgrcv(idmsg , &pedido, MSG_SIZE, DESPACHADOR_HAMBURGUESA, 0);
        printf("Empleado de hamburguesas empieza a preprarar el pedido del cliente %d.\n", pedido.id_cliente);
        fflush(stdout);
        sleep(TIEMPO_PREPARACIONH);  // Simula tiempo de preparación
        printf("Empleado de hamburguesas terminó de preparar el pedido del cliente %d.\n", pedido.id_cliente);
        fflush(stdout);
        pedido.tipo = PEDIDO_LISTO_HAMBURGUESA; //envia msje para cliente sepa que hay un pedido de su tipo listo
        msgsnd(idmsg , &pedido, MSG_SIZE, 0);

    }

    return 0;
}

