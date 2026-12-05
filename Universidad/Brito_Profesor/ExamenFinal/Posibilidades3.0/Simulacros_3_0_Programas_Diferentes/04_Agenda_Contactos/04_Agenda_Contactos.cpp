/*
SIMULACRO 04 - AGENDA DE CONTACTOS
Permite registrar, buscar, eliminar y listar contactos desde contactos.txt.
Practica: struct, arreglos, getline, for, switch y fstream.
*/
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const int MAX = 100;
struct Contacto { string nombre, telefono, correo; };
Contacto contactos[MAX]; int cantidad = 0;

void cargar() {
    fstream archivo("contactos.txt", ios::in);
    if (!archivo.is_open()) return;
    while (cantidad < MAX && getline(archivo, contactos[cantidad].nombre)) {
        if (contactos[cantidad].nombre == "") continue;
        if (!getline(archivo, contactos[cantidad].telefono)) break;
        if (!getline(archivo, contactos[cantidad].correo)) break;
        cantidad++;
    }
    archivo.close();
}

void guardar() {
    fstream archivo("contactos.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error de escritura.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << contactos[i].nombre << endl << contactos[i].telefono << endl << contactos[i].correo << endl;
    archivo.close();
}

void registrar() {
    if (cantidad == MAX) { cout << "Agenda llena.\n"; return; }
    Contacto c; cin.ignore(1000, '\n');
    cout << "Nombre: "; getline(cin, c.nombre);
    cout << "Telefono: "; getline(cin, c.telefono);
    cout << "Correo: "; getline(cin, c.correo);
    if (c.nombre == "" || c.telefono == "") { cout << "Faltan datos obligatorios.\n"; return; }
    contactos[cantidad++] = c;
    guardar(); cout << "Contacto guardado.\n";
}

void listar() {
    if (cantidad == 0) cout << "Agenda vacia.\n";
    for (int i = 0; i < cantidad; i++)
        cout << i + 1 << ". " << contactos[i].nombre << " | " << contactos[i].telefono
             << " | " << contactos[i].correo << endl;
}

void buscar() {
    string texto; cin.ignore(1000, '\n');
    cout << "Nombre o parte del nombre: "; getline(cin, texto);
    bool encontrado = false;
    for (int i = 0; i < cantidad; i++) {
        if (contactos[i].nombre.find(texto) != string::npos) {
            cout << contactos[i].nombre << " | " << contactos[i].telefono << " | " << contactos[i].correo << endl;
            encontrado = true;
        }
    }
    if (!encontrado) cout << "No hay coincidencias.\n";
}

void eliminar() {
    int numero; listar();
    cout << "Numero de contacto a eliminar: "; cin >> numero;
    if (numero < 1 || numero > cantidad) { cout << "Numero invalido.\n"; return; }
    for (int i = numero - 1; i < cantidad - 1; i++) contactos[i] = contactos[i + 1];
    cantidad--; guardar(); cout << "Contacto eliminado.\n";
}

int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== AGENDA ===\n1. Registrar\n2. Listar\n3. Buscar\n4. Eliminar\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: eliminar(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
