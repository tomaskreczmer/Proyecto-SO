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
        msgrcv(idmsg , &pedido, MSG_SIZE, DESPACHADOR_VEGANO, 0);
        printf("Empleado de menú vegano empieza a preparar el pedido del cliente %d.\n", pedido.id_cliente);
        fflush(stdout);
        sleep(TIEMPO_PREPARACIONV);  // Simula tiempo de preparación
        printf("Empleado vegano terminó de preparar el pedido del cliente %d.\n", pedido.id_cliente);
        fflush(stdout);
        pedido.tipo = PEDIDO_LISTO_VEGANO;
        msgsnd(idmsg , &pedido, MSG_SIZE, 0);
    }

    return 0;
}

