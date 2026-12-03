// FUNCIONES DE ESTE MODULO
#include "usuarios.h"
#include <iostream>
#include <fstream>

string usuarioActivo;
string perfilActivo;

bool validarUsuario() {

    string Usuario;
    string Clave;
    string usuarioGuardado;
    string claveGuardada;
    string perfilGuardado;

    cout << "\nIntroduzca su Usuario: ";
    getline(cin, Usuario);

    cout << "Introduzca su Clave: ";
    getline(cin, Clave);

    // Abrir el archivo para lectura
    fstream archivo("usuarios.txt", ios::in);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo usuarios.txt" << endl;
        return false;
    }

    // Leer los registros separados por una linea vacia
    while (getline(archivo, usuarioGuardado)) {

        // Ignorar las lineas vacias entre registros
        if (usuarioGuardado != "") {

            if (!getline(archivo, claveGuardada)) {
                break;
            }

            // Tercera linea: perfil. Los usuarios antiguos no la tienen.
            if (!getline(archivo, perfilGuardado)) {
                perfilGuardado = "";
            }

            if (perfilGuardado == "") {
                perfilGuardado = "Vendedor";
            }

            // Comprobar que el usuario y su clave coincidan
            if (Usuario == usuarioGuardado &&
                Clave == claveGuardada) {

                usuarioActivo = usuarioGuardado;
                perfilActivo = perfilGuardado;

                archivo.close();

                cout << "\nAcceso exitoso." << endl;
                return true;
            }
        }
    }

    archivo.close();

    cout << "\nUsuario o clave incorrectos. Acceso denegado."
         << endl;

    return false;
}
