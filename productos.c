#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "productos.h"

Producto* cargar_productos(const char* filename, int* n_prod) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        perror("Error abriendo producto.txt");
        *n_prod = 0;
        return NULL;
    }

    int capacidad = 20;
    Producto* lista = malloc(capacidad * sizeof(Producto));
    *n_prod = 0;

    while (!feof(f)) {
        Producto p;
        if (fscanf(f, "%19[^,],%59[^,],%d,%f,%f\n",
                   p.codigo, p.nombre, &p.cantidad, &p.costo, &p.precio) == 5) {
            if (*n_prod == capacidad) {
                capacidad *= 2;
                lista = realloc(lista, capacidad * sizeof(Producto));
            }
            lista[*n_prod] = p;
            (*n_prod)++;
        }
    }

    fclose(f);
    return lista;
}

int buscar_producto(Producto* lista, int n, const char* codigo) {
    for (int i = 0; i < n; i++) {
        if (strcmp(lista[i].codigo, codigo) == 0) {
            return i;
        }
    }
    return -1;
}

int actualizar_inventario(Producto* lista, int n, const char* filename) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        perror("No se pudo abrir producto.txt para escribir");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%d,%.2f,%.2f\n",
                lista[i].codigo,
                lista[i].nombre,
                lista[i].cantidad,
                lista[i].costo,
                lista[i].precio);
    }

    fclose(f);
    return 1;
}
