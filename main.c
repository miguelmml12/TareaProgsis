#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "usuarios.h"
#include "productos.h"

int obtener_ultima_factura(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return 0; // si no existe, empezar en 1

    int num_factura, ultima = 0;
    char buffer[256];

    while (fgets(buffer, sizeof(buffer), f)) {
        if (sscanf(buffer, "%d,", &num_factura) == 1) {
            ultima = num_factura;
        }
    }

    fclose(f);
    return ultima;
}

void fecha_hoy(char* buffer, size_t len) {
    time_t t = time(NULL);
    struct tm* tm_info = localtime(&t);
    strftime(buffer, len, "%Y-%m-%d", tm_info);
}

int main() {
    int n_usuarios, n_prod;
    Usuario* usuarios = cargar_usuarios("vendedores.txt", &n_usuarios);
    Producto* productos = cargar_productos("producto.txt", &n_prod);

    if (!usuarios || !productos) {
        printf("Error cargando datos.\n");
        return 1;
    }

    // LOGIN
    int intentos = 0;
    char user[30], pass[30];
    int ok = 0;

    while (intentos < 3 && !ok) {
        printf("Usuario: ");
        scanf("%29s", user);
        printf("Clave: ");
        scanf("%29s", pass);

        if (validar_login(usuarios, n_usuarios, user, pass)) {
            ok = 1;
        } else {
            printf("Usuario o clave incorrectos.\n");
            intentos++;
        }
    }

    if (!ok) {
        printf("Demasiados intentos fallidos. Saliendo...\n");
        free(usuarios);
        free(productos);
        return 0;
    }

    // REGISTRO DE VENTA (versión sencilla, un solo producto)
    int seguir = 1;
    while (seguir) {
        int num_factura = obtener_ultima_factura("ventas.txt") + 1;
        char fecha[11];
        fecha_hoy(fecha, sizeof(fecha));

        printf("\n=== Nueva venta ===\n");
        printf("Factura Nro: %d\n", num_factura);
        printf("Fecha: %s\n", fecha);

        char cod[20];
        int cant;
        printf("Codigo de producto: ");
        scanf("%19s", cod);

        int idx = buscar_producto(productos, n_prod, cod);
        if (idx == -1) {
            printf("Producto no encontrado.\n");
        } else {
            printf("Nombre: %s\n", productos[idx].nombre);
            printf("Stock disponible: %d\n", productos[idx].cantidad);
            printf("Cantidad a vender: ");
            scanf("%d", &cant);

            if (cant > productos[idx].cantidad) {
                printf("No hay suficiente stock.\n");
            } else {
                float total = cant * productos[idx].precio;
                printf("Precio unitario: %.2f\n", productos[idx].precio);
                printf("Total: %.2f\n", total);

                char conf;
                printf("Confirmar venta? (s/n): ");
                scanf(" %c", &conf);

                if (conf == 's' || conf == 'S') {
                    productos[idx].cantidad -= cant;

                    // Registrar venta
                    FILE* fv = fopen("ventas.txt", "a");
                    if (!fv) {
                        perror("No se pudo abrir ventas.txt");
                    } else {
                        fprintf(fv, "%d,%s,%s,%d,%.2f,%.2f,%s\n",
                                num_factura,
                                productos[idx].codigo,
                                productos[idx].nombre,
                                cant,
                                productos[idx].costo,
                                productos[idx].precio,
                                fecha);
                        fclose(fv);
                    }

                    // Actualizar inventario
                    actualizar_inventario(productos, n_prod, "producto.txt");
                    printf("Venta registrada y stock actualizado.\n");
                }
            }
        }

        printf("Registrar otra venta? (1=si, 0=no): ");
        scanf("%d", &seguir);
    }

    free(usuarios);
    free(productos);
    return 0;
}
