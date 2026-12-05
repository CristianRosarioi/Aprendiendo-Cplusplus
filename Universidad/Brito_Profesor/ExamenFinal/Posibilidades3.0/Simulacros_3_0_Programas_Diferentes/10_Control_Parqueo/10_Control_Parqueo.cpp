/*
SIMULACRO 10 - CONTROL DE PARQUEO
Registrar entradas por placa, salidas con cobro y espacios disponibles.
Practica: struct, arreglos, funciones, while, switch y fstream.
Las horas se introducen manualmente para practicar calculos.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int ESPACIOS = 12;
const double TARIFA_HORA = 80;
struct Vehiculo { string placa; int horaEntrada; bool ocupado; };
Vehiculo espacios[ESPACIOS];
double totalCobrado = 0;
void inicializar() {
    for (int i = 0; i < ESPACIOS; i++) { espacios[i].placa = ""; espacios[i].horaEntrada = 0; espacios[i].ocupado = false; }
}
void cargar() {
    fstream archivo("parqueo.txt", ios::in);
    if (!archivo.is_open()) return;
    if (!(archivo >> totalCobrado)) { archivo.close(); return; }
    for (int i = 0; i < ESPACIOS; i++) {
        int ocupado;
        if (!(archivo >> ocupado >> espacios[i].horaEntrada)) break;
        archivo.ignore(1000, '\n');
        if (!getline(archivo, espacios[i].placa)) break;
        espacios[i].ocupado = ocupado == 1;
    }
    archivo.close();
}
void guardar() {
    fstream archivo("parqueo.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    archivo << totalCobrado << endl;
    for (int i = 0; i < ESPACIOS; i++)
        archivo << espacios[i].ocupado << " " << espacios[i].horaEntrada << endl << espacios[i].placa << endl;
    archivo.close();
}
int buscarPlaca(string placa) {
    for (int i = 0; i < ESPACIOS; i++) if (espacios[i].ocupado && espacios[i].placa == placa) return i;
    return -1;
}
void mostrar() {
    int libres = 0;
    for (int i = 0; i < ESPACIOS; i++) {
        cout << "Espacio " << i + 1 << ": ";
        if (espacios[i].ocupado) cout << espacios[i].placa << " (hora " << espacios[i].horaEntrada << ")\n";
        else { cout << "Libre\n"; libres++; }
    }
    cout << "Espacios disponibles: " << libres << endl;
}
void entrada() {
    string placa; int hora;
    cin.ignore(1000, '\n'); cout << "Placa: "; getline(cin, placa);
    if (placa == "" || buscarPlaca(placa) != -1) { cout << "Placa invalida o ya estacionada.\n"; return; }
    cout << "Hora de entrada (0-23): "; cin >> hora;
    if (hora < 0 || hora > 23) { cout << "Hora invalida.\n"; return; }
    for (int i = 0; i < ESPACIOS; i++) {
        if (!espacios[i].ocupado) {
            espacios[i].placa = placa; espacios[i].horaEntrada = hora; espacios[i].ocupado = true;
            guardar(); cout << "Entrada registrada en espacio " << i + 1 << endl; return;
        }
    }
    cout << "Parqueo lleno.\n";
}
void salida() {
    string placa; int horaSalida;
    cin.ignore(1000, '\n'); cout << "Placa: "; getline(cin, placa);
    int i = buscarPlaca(placa);
    if (i == -1) { cout << "Vehiculo no encontrado.\n"; return; }
    cout << "Hora de salida (0-23): "; cin >> horaSalida;
    if (horaSalida < 0 || horaSalida > 23) { cout << "Hora invalida.\n"; return; }
    int horas = horaSalida - espacios[i].horaEntrada;
    if (horas < 0) horas += 24; // Si la salida ocurre al dia siguiente
    if (horas == 0) horas = 1; // Cobro minimo de una hora
    double cobro = horas * TARIFA_HORA;
    cout << fixed << setprecision(2) << "Horas: " << horas << " | Total RD$ " << cobro << endl;
    totalCobrado += cobro;
    espacios[i].placa = ""; espacios[i].horaEntrada = 0; espacios[i].ocupado = false;
    guardar();
}
int main() {
    inicializar(); cargar(); int opcion;
    do {
        cout << "\n=== PARQUEO ===\n1. Ver espacios\n2. Registrar entrada\n3. Registrar salida\n4. Total cobrado\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: mostrar(); break;
            case 2: entrada(); break;
            case 3: salida(); break;
            case 4: cout << "RD$ " << fixed << setprecision(2) << totalCobrado << endl; break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
