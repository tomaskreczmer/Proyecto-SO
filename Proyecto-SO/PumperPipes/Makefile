# Variables
CC = gcc
CFLAGS = -Wall

# Objetivos
all: Pumper
	./Pumper

Pumper: PumperPIPE.c
	$(CC) $(CFLAGS) -o Pumper PumperPIPE.c

# Limpieza
clean:
	rm -f Pumper
