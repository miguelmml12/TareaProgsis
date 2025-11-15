#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"

Usuario* cargar_usuarios(const char* filename, int* n_usuarios) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        perror("Error abriendo vendedores.txt");
        *n_usuarios = 0;
        return NULL;
    }

    int capacidad = 10;
    Usuario* lista = malloc(capacidad * sizeof(Usuario));
    *n_usuarios = 0;

    while (!feof(f)) {
        Usuario u;
        if (fscanf(f, "%29[^,],%29[^,],%59[^\n]\n", 
                   u.usuario, u.clave, u.nombre) == 3) {
            if (*n_usuarios == capacidad) {
                capacidad *= 2;
                lista = realloc(lista, capacidad * sizeof(Usuario));
            }
            lista[*n_usuarios] = u;
            (*n_usuarios)++;
        }
    }

    fclose(f);
    return lista;
}

int validar_login(Usuario* lista, int n, const char* user, const char* pass) {
    for (int i = 0; i < n; i++) {
        if (strcmp(lista[i].usuario, user) == 0 &&
            strcmp(lista[i].clave, pass) == 0) {
            return 1; // válido
        }
    }
    return 0; // no válido
}
