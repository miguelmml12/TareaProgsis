#ifndef PRODUCTOS_H
#define PRODUCTOS_H

typedef struct {
    char codigo[20];
    char nombre[60];
    int cantidad;
    float costo;
    float precio;
} Producto;

Producto* cargar_productos(const char* filename, int* n_prod);
int buscar_producto(Producto* lista, int n, const char* codigo);
int actualizar_inventario(Producto* lista, int n, const char* filename);

#endif
