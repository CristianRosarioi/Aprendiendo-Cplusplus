/*
SIMULACRO 12 - ENCUESTA DE PREFERENCIAS
Registrar respuestas, mostrar porcentajes y la opcion mas elegida.
Practica: arreglo contador, funciones, switch, ciclos y archivos.
Encuesta ficticia sobre metodos de transporte, no un sistema electoral.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
const int OPCIONES = 4;
int votos[OPCIONES] = {0, 0, 0, 0};
const char *nombres[OPCIONES] = {"Autobus", "Motor", "Carro", "Bicicleta"};

void cargar() {
    fstream archivo("encuesta.txt", ios::in);
    if (!archivo.is_open()) return;
    for (int i = 0; i < OPCIONES; i++) if (!(archivo >> votos[i])) votos[i] = 0;
    archivo.close();
}
void guardar() {
    fstream archivo("encuesta.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < OPCIONES; i++) archivo << votos[i] << endl;
    archivo.close();
}
void registrar() {
    int opcion;
    cout << "\n¿Que transporte utilizas mas?\n";
    for (int i = 0; i < OPCIONES; i++) cout << i + 1 << ". " << nombres[i] << endl;
    cout << "Respuesta (1-4): "; cin >> opcion;
    if (opcion < 1 || opcion > OPCIONES) { cout << "Respuesta invalida.\n"; return; }
    votos[opcion - 1]++;
    guardar(); cout << "Respuesta registrada.\n";
}
void reporte() {
    int total = 0, mayor = 0, ganador = 0;
    for (int i = 0; i < OPCIONES; i++) total += votos[i];
    if (total == 0) { cout << "Todavia no hay respuestas.\n"; return; }
    cout << fixed << setprecision(2);
    for (int i = 0; i < OPCIONES; i++) {
        double porcentaje = votos[i] * 100.0 / total;
        cout << nombres[i] << ": " << votos[i] << " respuestas (" << porcentaje << "%)\n";
        if (votos[i] > mayor) { mayor = votos[i]; ganador = i; }
    }
    cout << "Total: " << total << " | Mas elegido: " << nombres[ganador] << endl;
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== ENCUESTA ===\n1. Registrar respuesta\n2. Ver resultados\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrar(); break;
            case 2: reporte(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
