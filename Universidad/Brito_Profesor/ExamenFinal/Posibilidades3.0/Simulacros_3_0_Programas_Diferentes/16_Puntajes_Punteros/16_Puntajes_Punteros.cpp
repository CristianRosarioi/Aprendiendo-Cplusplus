/*
SIMULACRO 16 - ANALISIS DE PUNTAJES CON MEMORIA DINAMICA
Pedir N notas, mostrarlas, calcular promedio, mayor, menor y ordenar.
Practica: int*, new[], delete[], aritmetica de punteros, funciones, switch.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

void leerPuntajes(int *p, int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        int valor;
        cout << "Puntaje " << i + 1 << " (0-100): "; cin >> valor;
        while (valor < 0 || valor > 100) {
            cout << "Introduzca un valor entre 0 y 100: "; cin >> valor;
        }
        *(p + i) = valor;  // Equivale a p[i]; usa indireccion del puntero
    }
}
void mostrar(int *p, int cantidad) {
    for (int i = 0; i < cantidad; i++) cout << *(p + i) << " ";
    cout << endl;
}
double promedio(int *p, int cantidad) {
    int suma = 0;
    for (int i = 0; i < cantidad; i++) suma += *(p + i);
    return (double)suma / cantidad;
}
void extremos(int *p, int cantidad) {
    int mayor = *p, menor = *p;
    for (int i = 1; i < cantidad; i++) {
        if (*(p + i) > mayor) mayor = *(p + i);
        if (*(p + i) < menor) menor = *(p + i);
    }
    cout << "Mayor: " << mayor << " | Menor: " << menor << endl;
}
void ordenar(int *p, int cantidad) {
    // Ordenamiento burbuja en el mismo arreglo dinamico
    for (int i = 0; i < cantidad - 1; i++) {
        for (int j = 0; j < cantidad - 1 - i; j++) {
            if (*(p + j) > *(p + j + 1)) {
                int temporal = *(p + j);
                *(p + j) = *(p + j + 1);
                *(p + j + 1) = temporal;
            }
        }
    }
    cout << "Arreglo ordenado.\n";
}
void guardar(int *p, int cantidad) {
    fstream archivo("puntajes.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    archivo << "Cantidad: " << cantidad << endl;
    for (int i = 0; i < cantidad; i++) archivo << *(p + i) << endl;
    archivo << fixed << setprecision(2) << "Promedio: " << promedio(p, cantidad) << endl;
    archivo.close(); cout << "Resultados guardados.\n";
}
int main() {
    int cantidad;
    cout << "¿Cuantos puntajes (1-100)? "; cin >> cantidad;
    while (cantidad < 1 || cantidad > 100) {
        cout << "Introduzca una cantidad entre 1 y 100: "; cin >> cantidad;
    }
    int *puntajes = new int[cantidad]; // Memoria reservada durante la ejecucion
    leerPuntajes(puntajes, cantidad);
    int opcion;
    do {
        cout << "\n=== PUNTAJES ===\n1. Mostrar\n2. Promedio\n3. Mayor y menor\n4. Ordenar\n5. Guardar en archivo\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: mostrar(puntajes, cantidad); break;
            case 2: cout << fixed << setprecision(2) << "Promedio: " << promedio(puntajes, cantidad) << endl; break;
            case 3: extremos(puntajes, cantidad); break;
            case 4: ordenar(puntajes, cantidad); break;
            case 5: guardar(puntajes, cantidad); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    delete[] puntajes; // Liberar la memoria dinamica
    puntajes = 0;
    return 0;
}
