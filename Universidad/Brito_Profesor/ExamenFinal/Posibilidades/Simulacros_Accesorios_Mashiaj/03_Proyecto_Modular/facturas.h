#ifndef FACTURAS_H
#define FACTURAS_H

#include "datos.h"

void mostrarFactura(int cantidades[], string nombreCliente, string telefonoCliente,
                    int numeroRecibo, string fecha);
void guardarRecibo(int cantidades[], string nombreCliente, string telefonoCliente,
                   int numeroRecibo, string fecha);

#endif
