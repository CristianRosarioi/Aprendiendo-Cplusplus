/*
SIMULACRO 15 - CONTROL SEMANAL DE ASISTENCIA
Cinco alumnos, cinco dias, asistencia en matriz [5][5].
Practica: matrices, for anidados, funciones, switch y archivos.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int ALUMNOS = 5, DIAS = 5;
string alumnos[ALUMNOS] = {"Ana", "Luis", "Rosa", "Pedro", "Maria"};
int asistencia[ALUMNOS][DIAS] = {0};
void cargar() {
    fstream archivo("asistencia.txt", ios::in);
    if (!archivo.is_open()) return;
    for (int i = 0; i < ALUMNOS; i++)
        for (int j = 0; j < DIAS; j++) {
            if (!(archivo >> asistencia[i][j])) asistencia[i][j] = 0;
        }
    archivo.close();
}
void guardar() {
    fstream archivo("asistencia.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < ALUMNOS; i++) {
        for (int j = 0; j < DIAS; j++) archivo << asistencia[i][j] << " ";
        archivo << endl;
    }
    archivo.close();
}
void mostrar() {
    cout << left << setw(13) << "Alumno" << "L M X J V | Total\n";
    for (int i = 0; i < ALUMNOS; i++) {
        int total = 0;
        cout << left << setw(13) << alumnos[i];
        for (int j = 0; j < DIAS; j++) {
            cout << asistencia[i][j] << " ";
            total += asistencia[i][j];
        }
        cout << "| " << total << "/5\n";
    }
}
void registrarDia() {
    int dia;
    cout << "Dia (1=Lunes ... 5=Viernes): "; cin >> dia;
    if (dia < 1 || dia > DIAS) { cout << "Dia invalido.\n"; return; }
    dia--;
    for (int i = 0; i < ALUMNOS; i++) {
        int valor;
        cout << alumnos[i] << " asistio? (1=Si, 0=No): "; cin >> valor;
        while (valor != 0 && valor != 1) {
            cout << "Introduzca 1 o 0: "; cin >> valor;
        }
        asistencia[i][dia] = valor;
    }
    guardar(); cout << "Asistencia del dia guardada.\n";
}
void reporteDia() {
    int dia, presentes = 0;
    cout << "Dia (1-5): "; cin >> dia;
    if (dia < 1 || dia > DIAS) { cout << "Dia invalido.\n"; return; }
    for (int i = 0; i < ALUMNOS; i++) presentes += asistencia[i][dia - 1];
    cout << "Presentes: " << presentes << " | Ausentes: " << ALUMNOS - presentes << endl;
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== ASISTENCIA ===\n1. Registrar dia\n2. Ver tabla semanal\n3. Resumen de dia\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrarDia(); break;
            case 2: mostrar(); break;
            case 3: reporteDia(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
