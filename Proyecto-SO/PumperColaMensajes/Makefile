# Variables
CC = gcc
CFLAGS = -Wall
INCLUDES = estructura.h

# Objetivos
all: cliente empleadoHamburguesa empleadoVegano empleadoPapas despachador main
	./main

cliente: cliente.c $(INCLUDES)
	$(CC) $(CFLAGS) -o cliente cliente.c

empleadoHamburguesa: empleadoHamburguesa.c $(INCLUDES)
	$(CC) $(CFLAGS) -o empleadoHamburguesa empleadoHamburguesa.c

empleadoVegano: empleadoVegano.c $(INCLUDES)
	$(CC) $(CFLAGS) -o empleadoVegano empleadoVegano.c

empleadoPapas: empleadoPapas.c $(INCLUDES)
	$(CC) $(CFLAGS) -o empleadoPapas empleadoPapas.c

despachador: despachador.c $(INCLUDES)
	$(CC) $(CFLAGS) -o despachador despachador.c

main: main.c $(INCLUDES)
	$(CC) $(CFLAGS) -o main main.c

# Limpieza
clean:
	rm -f cliente empleadoHamburguesa empleadoVegano empleadoPapas despachador main
