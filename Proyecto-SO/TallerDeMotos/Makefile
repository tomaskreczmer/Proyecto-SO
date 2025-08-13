# Variables
CC = gcc
CFLAGS = -Wall
LIBS = -lpthread

# Objetivos
all: Taller
	./Taller

Taller: TallerMotos.c
	$(CC) $(CFLAGS) -o Taller TallerMotos.c $(LIBS)

# Limpieza
clean:
	rm -f Taller
