/*
SIMULACRO 09 - VENTA DE ENTRADAS DE CINE
Seleccionar asientos, mostrar sala, cancelar entradas y total recaudado.
Practica: matriz int[5][6], for anidados, funciones, switch y fstream.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
const int FILAS = 5, COLUMNAS = 6;
const double PRECIO = 350.00;
int asientos[FILAS][COLUMNAS] = {0};

void cargar() {
    fstream archivo("asientos.txt", ios::in);
    if (!archivo.is_open()) return;
    for (int i = 0; i < FILAS; i++)
        for (int j = 0; j < COLUMNAS; j++) {
            if (!(archivo >> asientos[i][j])) asientos[i][j] = 0;
        }
    archivo.close();
}
void guardar() {
    fstream archivo("asientos.txt", ios::out);
    if (!archivo.is_open()) { cout << "No se pudo guardar la sala.\n"; return; }
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) archivo << asientos[i][j] << " ";
        archivo << endl;
    }
    archivo.close();
}
void mostrarSala() {
    cout << "\n=== PANTALLA ===\n    1 2 3 4 5 6\n";
    for (int i = 0; i < FILAS; i++) {
        cout << "F" << i + 1 << "  ";
        for (int j = 0; j < COLUMNAS; j++) cout << (asientos[i][j] == 0 ? 'L' : 'X') << " ";
        cout << endl;
    }
    cout << "L = libre, X = ocupado | RD$ " << fixed << setprecision(2) << PRECIO << " por entrada\n";
}
void cambiarAsiento(bool comprar) {
    int fila, columna;
    mostrarSala();
    cout << "Fila (1-5): "; cin >> fila;
    cout << "Asiento (1-6): "; cin >> columna;
    if (fila < 1 || fila > FILAS || columna < 1 || columna > COLUMNAS) { cout << "Asiento invalido.\n"; return; }
    fila--; columna--;
    if (comprar) {
        if (asientos[fila][columna] == 1) { cout << "Asiento ocupado.\n"; return; }
        asientos[fila][columna] = 1;
        cout << "Entrada vendida: RD$ " << PRECIO << endl;
    } else {
        if (asientos[fila][columna] == 0) { cout << "Ese asiento ya esta libre.\n"; return; }
        asientos[fila][columna] = 0;
        cout << "Entrada cancelada.\n";
    }
    guardar();
}
void reporte() {
    int ocupados = 0;
    for (int i = 0; i < FILAS; i++)
        for (int j = 0; j < COLUMNAS; j++) if (asientos[i][j] == 1) ocupados++;
    cout << "Ocupados: " << ocupados << " | Libres: " << FILAS * COLUMNAS - ocupados << endl;
    cout << fixed << setprecision(2) << "Valor de los boletos ocupados: RD$ " << ocupados * PRECIO << endl;
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== CINE ===\n1. Mostrar asientos\n2. Comprar entrada\n3. Cancelar entrada\n4. Reporte de sala\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: mostrarSala(); break;
            case 2: cambiarAsiento(true); break;
            case 3: cambiarAsiento(false); break;
            case 4: reporte(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
