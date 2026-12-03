// FUNCIONES DE ESTE MODULO
#include "facturas.h"
#include "productos.h"
#include "ventas.h"
#include <iostream>
#include <iomanip>
#include <fstream>


void mostrarFactura(int cantidades[], string nombreCliente, string telefonoCliente,
                    int numeroRecibo, string fecha) {

    double subtotal = 0;
    double itbis;
    double totalGeneral;
    double importe;

    int totalUnidades = 0;

    cout << "\n\n========================================================================" << endl;
    cout << "                       ACCESORIOS MASHIAJ" << endl;
    cout << "                         FACTURA DE COMPRA" << endl;
    cout << "========================================================================" << endl;

    // Mostrar el numero de recibo, fecha, usuario y perfil
    cout << "Numero de recibo: " << numeroRecibo << endl;
    cout << "Fecha: " << fecha << endl;
    cout << "Usuario: " << usuarioActivo << endl;
    cout << "Perfil: " << perfilActivo << endl;

    // Mostrar los datos del cliente en la factura de pantalla
    cout << "Nombre del cliente: " << nombreCliente << endl;
    cout << "Numero de telefono: " << telefonoCliente << endl;
    cout << endl;

    cout << fixed << setprecision(2);

    cout << left
         << setw(36) << "Perfume"
         << right << setw(10) << "Cantidad"
         << setw(12) << "Precio"
         << setw(14) << "Importe" << endl;

    cout << "------------------------------------------------------------------------" << endl;

    // Recorrer los productos del menu
    for (int i = 0; i < totalProductos; i++) {

        // Mostrar solamente los perfumes comprados
        if (cantidades[i] > 0) {

            importe = cantidades[i] * obtenerPrecio(i + 1);

            cout << left << setw(36) << obtenerPerfume(i + 1)
                 << right << setw(10) << cantidades[i]
                 << setw(12) << obtenerPrecio(i + 1)
                 << setw(14) << importe << endl;

            subtotal += importe;
            totalUnidades += cantidades[i];
        }
    }

    // Llamar la funcion que calcula el ITBIS
    itbis = calcularITBIS(subtotal);

    // Calcular el total general
    totalGeneral = subtotal + itbis;

    cout << "------------------------------------------------------------------------" << endl;
    cout << "Total de unidades: " << totalUnidades << endl;
    cout << "Subtotal: RD$ " << subtotal << endl;
    cout << "ITBIS (18%): RD$ " << itbis << endl;
    cout << "------------------------------------------------------------------------" << endl;
    cout << "TOTAL GENERAL: RD$ " << totalGeneral << endl;
    cout << "========================================================================" << endl;
    cout << "Gracias por comprar en Accesorios Mashiaj." << endl;
}

void guardarRecibo(int cantidades[], string nombreCliente, string telefonoCliente,
                   int numeroRecibo, string fecha) {

    // Abrir el archivo en modo salida
    fstream archivo("recibo.txt", ios::out);

    // Validar que el archivo se haya abierto
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo recibo.txt" << endl;
        return;
    }

    double subtotal = 0;
    double itbis;
    double totalGeneral;
    double importe;

    int totalUnidades = 0;

    // Escribir el encabezado del recibo
    archivo << "\n\n===============================================================" << endl;
    archivo << "                       ACCESORIOS MASHIAJ" << endl;
    archivo << "                         FACTURA DE COMPRA" << endl;
    archivo << "===============================================================" << endl;

    // Escribir el numero de recibo, fecha, usuario y perfil
    archivo << "Numero de recibo: " << numeroRecibo << endl;
    archivo << "Fecha: " << fecha << endl;
    archivo << "Usuario: " << usuarioActivo << endl;
    archivo << "Perfil: " << perfilActivo << endl;

    // Escribir los datos del cliente en el recibo
    archivo << "Nombre del cliente: " << nombreCliente << endl;
    archivo << "Numero de telefono: " << telefonoCliente << endl;
    archivo << endl;

    archivo << fixed << setprecision(2);

    archivo << left
            << setw(36) << "Perfume"
            << right << setw(10) << "Cantidad"
            << setw(12) << "Precio"
            << setw(14) << "Importe" << endl;

    archivo << "------------------------------------------------------------------------" << endl;

    // Recorrer los productos del menu
    for (int i = 0; i < totalProductos; i++) {

        // Mostrar solamente los perfumes comprados
        if (cantidades[i] > 0) {

            importe = cantidades[i] * obtenerPrecio(i + 1);

            archivo << left << setw(36) << obtenerPerfume(i + 1)
                    << right << setw(10) << cantidades[i]
                    << setw(12) << obtenerPrecio(i + 1)
                    << setw(14) << importe << endl;

            subtotal += importe;
            totalUnidades += cantidades[i];
        }
    }

    // Llamar la funcion que calcula el ITBIS
    itbis = calcularITBIS(subtotal);

    // Calcular el total general
    totalGeneral = subtotal + itbis;

    archivo << "------------------------------------------------------------------------" << endl;
    archivo << "Total de unidades: " << totalUnidades << endl;
    archivo << "Subtotal: RD$ " << subtotal << endl;
    archivo << "ITBIS (18%): RD$ " << itbis << endl;
    archivo << "------------------------------------------------------------------------" << endl;
    archivo << "TOTAL GENERAL: RD$ " << totalGeneral << endl;
    archivo << "===============================================================" << endl;
    archivo << "Gracias por comprar en Accesorios Mashiaj." << endl;

    // Cerrar el archivo
    archivo.close();

    cout << "\nFactura guardada en recibo.txt" << endl;
}
