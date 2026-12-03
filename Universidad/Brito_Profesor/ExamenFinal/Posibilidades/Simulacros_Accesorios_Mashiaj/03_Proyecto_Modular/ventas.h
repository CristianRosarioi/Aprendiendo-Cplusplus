#ifndef VENTAS_H
#define VENTAS_H

#include "datos.h"

double calcularITBIS(double subtotal);
double calcularTotalVenta(int cantidades[]);
string obtenerFecha();
int obtenerNumeroRecibo();
bool guardarVenta(int numeroRecibo, string nombreCliente, string fecha, double totalVenta);

#endif
