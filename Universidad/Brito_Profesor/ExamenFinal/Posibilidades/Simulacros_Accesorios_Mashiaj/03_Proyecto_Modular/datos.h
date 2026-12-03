#ifndef DATOS_H
#define DATOS_H

#include <string>
using namespace std;

// Datos compartidos entre los archivos .cpp
const int MAX_PRODUCTOS = 20;
extern string nombresPerfumes[MAX_PRODUCTOS];
extern double preciosPerfumes[MAX_PRODUCTOS];
extern int totalProductos;
extern string usuarioActivo;
extern string perfilActivo;

#endif
