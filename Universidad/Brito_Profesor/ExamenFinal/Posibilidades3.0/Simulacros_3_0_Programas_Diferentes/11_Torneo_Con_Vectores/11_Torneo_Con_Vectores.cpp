/*
SIMULACRO 11 - TORNEO DE JUGADORES CON VECTOR
Registrar jugadores, sumar puntos, ordenar resultados y guardar torneo.
Practica: vector, struct, funciones, ciclos, bubble sort, fstream.
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
struct Jugador { string nombre; int puntos; };
vector<Jugador> jugadores;

int buscar(string nombre) {
    for (int i = 0; i < (int)jugadores.size(); i++) if (jugadores[i].nombre == nombre) return i;
    return -1;
}
void cargar() {
    fstream archivo("torneo.txt", ios::in);
    if (!archivo.is_open()) return;
    Jugador j;
    while (getline(archivo, j.nombre)) {
        if (j.nombre == "") continue;
        if (!(archivo >> j.puntos)) break;
        archivo.ignore(1000, '\n');
        jugadores.push_back(j);
    }
    archivo.close();
}
void guardar() {
    fstream archivo("torneo.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < (int)jugadores.size(); i++)
        archivo << jugadores[i].nombre << endl << jugadores[i].puntos << endl;
    archivo.close();
}
void registrar() {
    Jugador j; cin.ignore(1000, '\n');
    cout << "Nombre del jugador: "; getline(cin, j.nombre);
    if (j.nombre == "" || buscar(j.nombre) != -1) { cout << "Nombre vacio o repetido.\n"; return; }
    j.puntos = 0;
    jugadores.push_back(j); guardar(); cout << "Jugador registrado.\n";
}
void sumarPuntos() {
    string nombre; cin.ignore(1000, '\n');
    cout << "Nombre: "; getline(cin, nombre);
    int i = buscar(nombre);
    if (i == -1) { cout << "No existe.\n"; return; }
    int puntos; cout << "Puntos ganados (positivos): "; cin >> puntos;
    if (puntos <= 0) { cout << "Puntos invalidos.\n"; return; }
    jugadores[i].puntos += puntos; guardar(); cout << "Puntuacion actualizada.\n";
}
void clasificacion() {
    // Copia del vector para no modificar el orden de registro original.
    vector<Jugador> ordenados = jugadores;
    for (int i = 0; i < (int)ordenados.size(); i++) {
        for (int j = 0; j + 1 < (int)ordenados.size() - i; j++) {
            if (ordenados[j].puntos < ordenados[j + 1].puntos) {
                Jugador temp = ordenados[j]; ordenados[j] = ordenados[j + 1]; ordenados[j + 1] = temp;
            }
        }
    }
    if (ordenados.empty()) cout << "Sin jugadores.\n";
    for (int i = 0; i < (int)ordenados.size(); i++)
        cout << i + 1 << ". " << ordenados[i].nombre << " - " << ordenados[i].puntos << " puntos\n";
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== TORNEO ===\n1. Registrar jugador\n2. Sumar puntos\n3. Clasificacion\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrar(); break;
            case 2: sumarPuntos(); break;
            case 3: clasificacion(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
