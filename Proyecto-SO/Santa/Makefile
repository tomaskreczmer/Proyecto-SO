# Variables
CC = gcc
CFLAGS = -Wall
LIBS = -lpthread

# Objetivos
all: Santa
	./Santa

Santa: Santa.c
	$(CC) $(CFLAGS) -o Santa Santa.c $(LIBS)

# Limpieza
clean:
	rm -f Santa
