// FUNCIONES DE ESTE MODULO
#include "productos.h"
#include <iostream>
#include <iomanip>
#include <fstream>

string nombresPerfumes[MAX_PRODUCTOS];
double preciosPerfumes[MAX_PRODUCTOS];
int totalProductos = 0;

bool cargarMenu() {

    fstream archivo("menu.txt", ios::in);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo menu.txt" << endl;
        return false;
    }

    // Cada perfume ocupa dos lineas: nombre y precio
    while (totalProductos < MAX_PRODUCTOS &&
           getline(archivo, nombresPerfumes[totalProductos])) {

        // Ignorar las lineas vacias del archivo
        if (nombresPerfumes[totalProductos] == "") {
            continue;
        }

        // Validar el precio del perfume
        if (!(archivo >> preciosPerfumes[totalProductos]) ||
            preciosPerfumes[totalProductos] <= 0) {

            cout << "Error en los datos del archivo menu.txt" << endl;

            archivo.close();
            return false;
        }

        archivo.ignore(1000, '\n');
        totalProductos++;
    }

    if (totalProductos == MAX_PRODUCTOS) {

        string extra;

        // Revisar si existen mas productos, ignorando lineas vacias
        while (getline(archivo, extra)) {
            if (extra != "") {
                cout << "Error: menu.txt permite un maximo de "
                     << MAX_PRODUCTOS << " productos." << endl;
                archivo.close();
                return false;
            }
        }
    }

    archivo.close();

    if (totalProductos == 0) {
        cout << "El archivo menu.txt no contiene productos." << endl;
        return false;
    }

    return true;
}

void mostrarNegocio() {

    cout << "===============================================================" << endl;
    cout << "                       ACCESORIOS MASHIAJ" << endl;
    cout << "                     Tu perfumeria preferida" << endl;
    cout << "===============================================================" << endl;
}

void mostrarMenu() {

    cout << fixed << setprecision(2);

    cout << "\n                      MENU DE PERFUMES\n" << endl;

    cout << "+--------+------------------------------------------+------------+" << endl;

    cout << "| " << left << setw(6) << "Opcion"
         << " | " << setw(40) << "Perfume"
         << " | " << right << setw(10) << "Precio RD$"
         << " |" << endl;

    cout << "+--------+------------------------------------------+------------+" << endl;

    for (int i = 1; i <= totalProductos; i++) {

        cout << "| " << left << setw(6) << i
             << " | " << setw(40) << obtenerPerfume(i)
             << " | " << right << setw(10) << obtenerPrecio(i)
             << " |" << endl;
    }

    cout << "+--------+------------------------------------------+------------+" << endl;
    cout << "0. Finalizar compra" << endl;
}

string obtenerPerfume(int opcion) {

    if (opcion >= 1 && opcion <= totalProductos) {
        return nombresPerfumes[opcion - 1];
    }

    return "Perfume no encontrado";
}

double obtenerPrecio(int opcion) {

    if (opcion >= 1 && opcion <= totalProductos) {
        return preciosPerfumes[opcion - 1];
    }

    return 0;
}
