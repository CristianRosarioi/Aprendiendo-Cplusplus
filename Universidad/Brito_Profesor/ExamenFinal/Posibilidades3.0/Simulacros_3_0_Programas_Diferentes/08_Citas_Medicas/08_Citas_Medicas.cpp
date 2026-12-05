/*
SIMULACRO 08 - AGENDA DE CITAS MEDICAS
Agendar, buscar por paciente, listar y cancelar citas.
Practica: struct, arrays, switch, funciones, getline y fstream.
Ejercicio de almacenamiento; no incluye informacion clinica sensible.
*/
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const int MAX = 60;
struct Cita { int numero; string paciente, medico, fecha, hora; };
Cita citas[MAX]; int cantidad = 0;

void cargar() {
    fstream archivo("citas.txt", ios::in);
    if (!archivo.is_open()) return;
    while (cantidad < MAX && archivo >> citas[cantidad].numero) {
        archivo.ignore(1000, '\n');
        if (!getline(archivo, citas[cantidad].paciente)) break;
        if (!getline(archivo, citas[cantidad].medico)) break;
        if (!getline(archivo, citas[cantidad].fecha)) break;
        if (!getline(archivo, citas[cantidad].hora)) break;
        cantidad++;
    }
    archivo.close();
}
void guardar() {
    fstream archivo("citas.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << citas[i].numero << endl << citas[i].paciente << endl
                << citas[i].medico << endl << citas[i].fecha << endl << citas[i].hora << endl;
    archivo.close();
}
void listar() {
    if (cantidad == 0) cout << "No hay citas.\n";
    for (int i = 0; i < cantidad; i++)
        cout << "#" << citas[i].numero << " | " << citas[i].paciente << " | Dr(a). "
             << citas[i].medico << " | " << citas[i].fecha << " " << citas[i].hora << endl;
}
void agendar() {
    if (cantidad == MAX) { cout << "Agenda llena.\n"; return; }
    Cita c;
    int mayor = 0;
    for (int i = 0; i < cantidad; i++) if (citas[i].numero > mayor) mayor = citas[i].numero;
    c.numero = mayor + 1;
    cin.ignore(1000, '\n');
    cout << "Paciente: "; getline(cin, c.paciente);
    cout << "Medico: "; getline(cin, c.medico);
    cout << "Fecha (dd/mm/aaaa): "; getline(cin, c.fecha);
    cout << "Hora (hh:mm): "; getline(cin, c.hora);
    if (c.paciente == "" || c.medico == "" || c.fecha == "" || c.hora == "") { cout << "Datos incompletos.\n"; return; }
    // Evita dos citas para el mismo medico en fecha y hora identicas.
    for (int i = 0; i < cantidad; i++)
        if (citas[i].medico == c.medico && citas[i].fecha == c.fecha && citas[i].hora == c.hora) {
            cout << "Ese horario esta ocupado.\n"; return;
        }
    citas[cantidad++] = c; guardar(); cout << "Cita #" << c.numero << " agendada.\n";
}
void buscar() {
    string nombre; cin.ignore(1000, '\n');
    cout << "Nombre o parte: "; getline(cin, nombre);
    bool encontrada = false;
    for (int i = 0; i < cantidad; i++) {
        if (citas[i].paciente.find(nombre) != string::npos) {
            cout << "Cita #" << citas[i].numero << " - " << citas[i].paciente << " - " << citas[i].fecha << " " << citas[i].hora << endl;
            encontrada = true;
        }
    }
    if (!encontrada) cout << "Sin coincidencias.\n";
}
void cancelar() {
    int numero; cout << "Numero de cita: "; cin >> numero;
    for (int i = 0; i < cantidad; i++) {
        if (citas[i].numero == numero) {
            for (int j = i; j < cantidad - 1; j++) citas[j] = citas[j + 1];
            cantidad--; guardar(); cout << "Cita cancelada.\n"; return;
        }
    }
    cout << "Cita inexistente.\n";
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== CITAS ===\n1. Agendar\n2. Listar\n3. Buscar paciente\n4. Cancelar\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: agendar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: cancelar(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
