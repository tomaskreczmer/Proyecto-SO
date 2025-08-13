#include "estructura.h"

int main(int argc, char*argv[]) {
    key_t clave = generateKey();
    int idmsg = msgget(clave, 0666);
    if (idmsg < 0) {
        printf("error al obtener la cola de mensajes\n");
        exit(1);
    }
     int id_emp = atoi(argv[1]);
    struct mensaje_pedido pedido; // Función para que el empleado de papas procese los mensajes de la cola correspondiente
    while (1) {
       msgrcv(idmsg , &pedido, MSG_SIZE, DESPACHADOR_PAPAS, 0);
        printf("Empleado de papas %d empieza a preparar el pedido del cliente %d.\n", id_emp, pedido.id_cliente);
        fflush(stdout);
        sleep(TIEMPO_PREPARACIONP);  // Simula tiempo de preparación
        printf("Empleado de papas %d terminó de preparar el pedido del cliente %d.\n", id_emp, pedido.id_cliente);
        fflush(stdout);
        pedido.tipo = PEDIDO_LISTO_PAPAS;
        msgsnd(idmsg , &pedido, MSG_SIZE, 0);
    }

    return 0;
}


