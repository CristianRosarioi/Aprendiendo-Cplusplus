// FUNCIONES DE ESTE MODULO
#include "clientes.h"
#include <iostream>
#include <fstream>


void guardarCliente(string nombreCliente, string telefonoCliente) {

    // Abrir el archivo cliente.txt en modo agregar
    fstream archivo("cliente.txt", ios::app);

    // Validar que el archivo se haya abierto
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo cliente.txt" << endl;
        return;
    }

    // Escribir los datos del cliente
    archivo << "DATOS DEL CLIENTE" << endl;
    archivo << "Nombre: " << nombreCliente << endl;
    archivo << "Telefono: " << telefonoCliente << endl << endl;

    // Cerrar el archivo
    archivo.close();

    cout << "\nDatos del cliente guardados en cliente.txt" << endl;
}
