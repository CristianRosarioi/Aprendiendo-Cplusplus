/*
SIMULACRO 13 - FACTURACION DE ENERGIA ELECTRICA
Calcular factura segun consumo kWh, guardar y consultar historial.
Practica: funciones con return, if/else, switch, fstream, setw.
Tarifas ficticias para el ejercicio: NO son tarifas oficiales.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

double calcularConsumo(double kwh) {
    // Tramos simulados: primeros 100 a 6, siguientes 100 a 8, resto a 10.
    if (kwh <= 100) return kwh * 6;
    if (kwh <= 200) return 100 * 6 + (kwh - 100) * 8;
    return 100 * 6 + 100 * 8 + (kwh - 200) * 10;
}
double calcularTotal(double kwh) { return calcularConsumo(kwh) + 150; } // Cargo fijo ficticio

void generarFactura() {
    string cliente, contrato; double anterior, actual;
    cin.ignore(1000, '\n');
    cout << "Numero de contrato: "; getline(cin, contrato);
    cout << "Nombre del cliente: "; getline(cin, cliente);
    cout << "Lectura anterior: "; cin >> anterior;
    cout << "Lectura actual: "; cin >> actual;
    if (contrato == "" || cliente == "" || anterior < 0 || actual < anterior) {
        cout << "Lecturas o datos invalidos.\n"; return;
    }
    double kwh = actual - anterior;
    double base = calcularConsumo(kwh);
    double total = calcularTotal(kwh);
    cout << fixed << setprecision(2);
    cout << "\n========== FACTURA ELECTRICA ==========" << endl;
    cout << "Contrato: " << contrato << endl << "Cliente: " << cliente << endl;
    cout << "Consumo: " << kwh << " kWh" << endl;
    cout << "Energia: RD$ " << base << endl;
    cout << "Cargo fijo: RD$ 150.00" << endl;
    cout << "TOTAL: RD$ " << total << endl;
    fstream archivo("facturas_electricas.txt", ios::app);
    if (!archivo.is_open()) { cout << "Error al guardar la factura.\n"; return; }
    archivo << contrato << endl << cliente << endl << fixed << setprecision(2)
            << kwh << " " << base << " " << total << endl;
    archivo.close(); cout << "Factura agregada al historial.\n";
}
void consultarHistorial() {
    fstream archivo("facturas_electricas.txt", ios::in);
    if (!archivo.is_open()) { cout << "No hay facturas guardadas.\n"; return; }
    string contrato, cliente; double kwh, base, total;
    cout << left << setw(15) << "Contrato" << setw(24) << "Cliente" << setw(12) << "kWh" << "Total\n";
    cout << fixed << setprecision(2);
    while (getline(archivo, contrato)) {
        if (contrato == "") continue;
        if (!getline(archivo, cliente)) break;
        if (!(archivo >> kwh >> base >> total)) break;
        archivo.ignore(1000, '\n');
        cout << left << setw(15) << contrato << setw(24) << cliente << setw(12) << kwh << total << endl;
    }
    archivo.close();
}
int main() {
    int opcion;
    do {
        cout << "\n=== ENERGIA ELECTRICA ===\n1. Calcular y guardar factura\n2. Ver facturas anteriores\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: generarFactura(); break;
            case 2: consultarHistorial(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
