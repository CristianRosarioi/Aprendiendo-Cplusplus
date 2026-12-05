/*
SIMULACRO 07 - RECEPCION DE HOTEL
Reservar habitaciones, calcular estadia y liberar habitaciones.
Practica: arreglos, struct, switch, funciones, validacion, archivos.
Modelo sencillo: no se gestionan fechas reales ni reservas futuras.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int HAB = 8;
struct Habitacion { string cliente; int noches; bool ocupada; double tarifa; };
Habitacion habitaciones[HAB];
void iniciarTarifas() {
    for (int i = 0; i < HAB; i++) {
        habitaciones[i].cliente = ""; habitaciones[i].noches = 0; habitaciones[i].ocupada = false;
        habitaciones[i].tarifa = i < 4 ? 1800.0 : 2700.0;
    }
}
void cargar() {
    fstream archivo("habitaciones.txt", ios::in);
    if (!archivo.is_open()) return;
    int ocupada, noches;
    string nombre;
    for (int i = 0; i < HAB; i++) {
        if (!(archivo >> ocupada >> noches)) break;
        archivo.ignore(1000, '\n');
        if (!getline(archivo, nombre)) break;
        habitaciones[i].ocupada = ocupada == 1;
        habitaciones[i].noches = noches;
        habitaciones[i].cliente = nombre;
    }
    archivo.close();
}
void guardar() {
    fstream archivo("habitaciones.txt", ios::out);
    if (!archivo.is_open()) { cout << "No se guardaron los datos.\n"; return; }
    for (int i = 0; i < HAB; i++)
        archivo << habitaciones[i].ocupada << " " << habitaciones[i].noches << endl
                << habitaciones[i].cliente << endl;
    archivo.close();
}
void listar() {
    cout << fixed << setprecision(2);
    for (int i = 0; i < HAB; i++) {
        cout << "Habitacion " << i + 101 << " | RD$ " << habitaciones[i].tarifa << " | ";
        if (habitaciones[i].ocupada) cout << "Ocupada: " << habitaciones[i].cliente << endl;
        else cout << "Disponible\n";
    }
}
void reservar() {
    int numero, noches;
    cout << "Habitacion (101-108): "; cin >> numero;
    int i = numero - 101;
    if (i < 0 || i >= HAB || habitaciones[i].ocupada) { cout << "Habitacion invalida u ocupada.\n"; return; }
    string nombre;
    cin.ignore(1000, '\n');
    cout << "Nombre del huesped: "; getline(cin, nombre);
    cout << "Noches: "; cin >> noches;
    if (nombre == "" || noches <= 0) { cout << "Datos invalidos.\n"; return; }
    habitaciones[i].cliente = nombre; habitaciones[i].noches = noches; habitaciones[i].ocupada = true;
    guardar();
    cout << fixed << setprecision(2) << "Reserva registrada. Total RD$ " << noches * habitaciones[i].tarifa << endl;
}
void salida() {
    int numero;
    cout << "Habitacion para salida: "; cin >> numero;
    int i = numero - 101;
    if (i < 0 || i >= HAB || !habitaciones[i].ocupada) { cout << "No hay huesped en esa habitacion.\n"; return; }
    cout << "Salida de " << habitaciones[i].cliente << ". Total RD$ "
         << fixed << setprecision(2) << habitaciones[i].noches * habitaciones[i].tarifa << endl;
    habitaciones[i].cliente = ""; habitaciones[i].noches = 0; habitaciones[i].ocupada = false; guardar();
}
int main() {
    iniciarTarifas(); cargar(); int opcion;
    do {
        cout << "\n=== HOTEL ===\n1. Ver habitaciones\n2. Registrar entrada\n3. Registrar salida\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: listar(); break;
            case 2: reservar(); break;
            case 3: salida(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
