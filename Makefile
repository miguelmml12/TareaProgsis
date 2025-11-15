CC = gcc
CFLAGS = -Wall -Wextra -std=c11

OBJ = main.o usuarios.o productos.o

all: tienda

tienda: $(OBJ)
	$(CC) $(CFLAGS) -o tienda $(OBJ)

main.o: main.c usuarios.h productos.h
usuarios.o: usuarios.c usuarios.h
productos.o: productos.c productos.h

clean:
	rm -f *.o tienda
