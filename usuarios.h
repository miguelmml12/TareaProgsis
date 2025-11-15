#ifndef USUARIOS_H
#define USUARIOS_H

typedef struct {
	char usuario[30];
	char clave[30];
	char nombre[60];
} Usuario;

Usuario* cargar_usuarios(const char* filename, int* n_usuarios);
int validar_login(Usuario* lista, int n, const char* user, const char* pass);

#endif
