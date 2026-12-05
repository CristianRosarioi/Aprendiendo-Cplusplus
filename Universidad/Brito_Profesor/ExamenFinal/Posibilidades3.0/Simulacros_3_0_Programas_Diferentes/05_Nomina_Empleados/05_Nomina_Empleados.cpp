/*
SIMULACRO 05 - CALCULO DE NOMINA
Registrar empleados, horas trabajadas, horas extra y pago neto.
Practica: struct, arreglos, funciones, switch, calculos y archivos.
Las tasas son supuestos del ejercicio, no reglas laborales oficiales.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int MAX = 50;
struct Empleado { string codigo, nombre; double tarifa, horas; };
Empleado empleados[MAX]; int cantidad = 0;

double sueldoBruto(Empleado e) {
    if (e.horas <= 40) return e.horas * e.tarifa;
    return 40 * e.tarifa + (e.horas - 40) * e.tarifa * 1.5;
}
double descuento(Empleado e) { return sueldoBruto(e) * 0.05; }
double sueldoNeto(Empleado e) { return sueldoBruto(e) - descuento(e); }

void cargar() {
    fstream archivo("nomina.txt", ios::in);
    if (!archivo.is_open()) return;
    while (cantidad < MAX && getline(archivo, empleados[cantidad].codigo)) {
        if (empleados[cantidad].codigo == "") continue;
        if (!getline(archivo, empleados[cantidad].nombre)) break;
        if (!(archivo >> empleados[cantidad].tarifa >> empleados[cantidad].horas)) break;
        archivo.ignore(1000, '\n'); cantidad++;
    }
    archivo.close();
}
void guardar() {
    fstream archivo("nomina.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << empleados[i].codigo << endl << empleados[i].nombre << endl
                << empleados[i].tarifa << " " << empleados[i].horas << endl;
    archivo.close();
}
void registrar() {
    if (cantidad == MAX) { cout << "Limite alcanzado.\n"; return; }
    Empleado e; cin.ignore(1000, '\n');
    cout << "Codigo: "; getline(cin, e.codigo);
    cout << "Nombre: "; getline(cin, e.nombre);
    cout << "Pago por hora: "; cin >> e.tarifa;
    cout << "Horas de la semana: "; cin >> e.horas;
    if (e.codigo == "" || e.nombre == "" || e.tarifa <= 0 || e.horas < 0) { cout << "Datos invalidos.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        if (empleados[i].codigo == e.codigo) { cout << "Codigo repetido.\n"; return; }
    empleados[cantidad++] = e; guardar(); cout << "Empleado agregado.\n";
}
void reporte() {
    double total = 0;
    cout << fixed << setprecision(2);
    cout << left << setw(23) << "Empleado" << right << setw(12) << "Bruto" << setw(12) << "Descuento" << setw(12) << "Neto" << endl;
    for (int i = 0; i < cantidad; i++) {
        cout << left << setw(23) << empleados[i].nombre
             << right << setw(12) << sueldoBruto(empleados[i]) << setw(12) << descuento(empleados[i])
             << setw(12) << sueldoNeto(empleados[i]) << endl;
        total += sueldoNeto(empleados[i]);
    }
    cout << "TOTAL A PAGAR: RD$ " << total << endl;
}
void actualizarHoras() {
    string codigo; cin.ignore(1000, '\n');
    cout << "Codigo del empleado: "; getline(cin, codigo);
    for (int i = 0; i < cantidad; i++) {
        if (empleados[i].codigo == codigo) {
            double horas; cout << "Nuevas horas: "; cin >> horas;
            if (horas < 0) { cout << "Horas invalidas.\n"; return; }
            empleados[i].horas = horas; guardar(); cout << "Horas actualizadas.\n"; return;
        }
    }
    cout << "No encontrado.\n";
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== NOMINA SEMANAL ===\n1. Registrar empleado\n2. Cambiar horas\n3. Ver nomina\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrar(); break;
            case 2: actualizarHoras(); break;
            case 3: reporte(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
