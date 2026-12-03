// FUNCIONES DE ESTE MODULO
#include "ventas.h"
#include "productos.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <ctime>


double calcularITBIS(double subtotal) {

    double itbis;

    itbis = subtotal * 0.18;

    return itbis;
}

double calcularTotalVenta(int cantidades[]) {

    double subtotal = 0;

    for (int i = 0; i < totalProductos; i++) {
        subtotal += cantidades[i] * obtenerPrecio(i + 1);
    }

    return subtotal + calcularITBIS(subtotal);
}

string obtenerFecha() {

    time_t ahora = time(0);
    tm *fechaActual = localtime(&ahora);
    char fecha[11];

    strftime(fecha, 11, "%d/%m/%Y", fechaActual);

    return fecha;
}

int obtenerNumeroRecibo() {

    fstream archivo("ventas.txt", ios::in);
    int ultimoRecibo = 0;
    int numero;
    string linea;

    if (archivo.is_open()) {

        // Saltar la primera linea de titulos y la linea separadora
        getline(archivo, linea);
        getline(archivo, linea);

        // Leer el primer numero de cada fila
        while (archivo >> numero) {

            getline(archivo, linea);

            if (numero > ultimoRecibo) {
                ultimoRecibo = numero;
            }
        }

        archivo.close();
    }

    return ultimoRecibo + 1;
}

bool guardarVenta(int numeroRecibo, string nombreCliente, string fecha, double totalVenta) {

    bool archivoVacio = true;
    string primeraLinea;

    // Verificar si ya existen registros para no repetir los titulos
    fstream lectura("ventas.txt", ios::in);

    if (lectura.is_open()) {
        if (getline(lectura, primeraLinea)) {
            archivoVacio = false;
        }
        lectura.close();
    }

    // Abrir en modo agregar para conservar las ventas anteriores
    fstream archivo("ventas.txt", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo ventas.txt" << endl;
        return false;
    }

    // Escribir titulos solamente cuando el archivo esta vacio
    if (archivoVacio) {
        archivo << left
                << setw(12) << "Recibo"
                << setw(27) << "Usuario (perfil)"
                << setw(30) << "Nombre del cliente"
                << setw(14) << "Fecha"
                << "Total con ITBIS" << endl;
        archivo << "------------------------------------------------------------------------------------------" << endl;
    }

    // Usuario y perfil ocupan una misma columna
    string usuarioPerfil = usuarioActivo + " (" + perfilActivo + ")";

    archivo << left
            << setw(12) << numeroRecibo
            << setw(27) << usuarioPerfil
            << setw(30) << nombreCliente
            << setw(14) << fecha
            << fixed << setprecision(2) << totalVenta << endl;

    bool guardado = archivo.good();
    archivo.close();

    if (!guardado) {
        cout << "Error al guardar la venta en ventas.txt" << endl;
        return false;
    }

    cout << "\nVenta No. " << numeroRecibo << " registrada en ventas.txt" << endl;

    return true;
}
