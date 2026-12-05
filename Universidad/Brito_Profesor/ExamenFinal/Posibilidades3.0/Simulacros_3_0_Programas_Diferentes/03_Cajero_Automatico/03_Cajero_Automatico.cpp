/*
SIMULACRO 03 - CAJERO AUTOMATICO
Programa distinto: inicio de sesion, saldo, depositos, retiros y transferencias.
Practica: funciones, struct, arreglos, while, switch, fstream.
Solo simulacion escolar: no guardar contrasenas reales en texto plano.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int MAX = 20;
struct Cuenta { string usuario, clave; double saldo; };
Cuenta cuentas[MAX]; int cantidad = 0;

void cargar() {
    fstream archivo("cuentas.txt", ios::in);
    if (!archivo.is_open()) {
        // Cuentas ficticias para empezar el ejercicio
        cuentas[0].usuario = "ana"; cuentas[0].clave = "1111"; cuentas[0].saldo = 10000;
        cuentas[1].usuario = "luis"; cuentas[1].clave = "2222"; cuentas[1].saldo = 5000;
        cantidad = 2; return;
    }
    while (cantidad < MAX && getline(archivo, cuentas[cantidad].usuario)) {
        if (cuentas[cantidad].usuario == "") continue;
        if (!getline(archivo, cuentas[cantidad].clave)) break;
        if (!(archivo >> cuentas[cantidad].saldo)) break;
        archivo.ignore(1000, '\n'); cantidad++;
    }
    archivo.close();
}

void guardar() {
    fstream archivo("cuentas.txt", ios::out);
    if (!archivo.is_open()) { cout << "No se pudo guardar cuentas.txt\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << cuentas[i].usuario << endl << cuentas[i].clave << endl << cuentas[i].saldo << endl;
    archivo.close();
}

int iniciarSesion() {
    string usuario, clave;
    for (int intento = 1; intento <= 3; intento++) {
        cout << "Usuario: "; cin >> usuario;
        cout << "Clave: "; cin >> clave;
        for (int i = 0; i < cantidad; i++)
            if (cuentas[i].usuario == usuario && cuentas[i].clave == clave) return i;
        cout << "Datos incorrectos. Intento " << intento << " de 3.\n";
    }
    return -1;
}

void depositar(int i) {
    double monto; cout << "Monto a depositar: "; cin >> monto;
    if (monto <= 0) { cout << "Monto invalido.\n"; return; }
    cuentas[i].saldo += monto; guardar(); cout << "Deposito realizado.\n";
}

void retirar(int i) {
    double monto; cout << "Monto a retirar: "; cin >> monto;
    if (monto <= 0 || monto > cuentas[i].saldo) { cout << "Monto invalido o saldo insuficiente.\n"; return; }
    cuentas[i].saldo -= monto; guardar(); cout << "Retiro realizado.\n";
}

void transferir(int i) {
    string destinatario; double monto; int destino = -1;
    cout << "Usuario destinatario: "; cin >> destinatario;
    for (int j = 0; j < cantidad; j++) if (cuentas[j].usuario == destinatario) destino = j;
    if (destino == -1 || destino == i) { cout << "Destinatario invalido.\n"; return; }
    cout << "Monto: "; cin >> monto;
    if (monto <= 0 || monto > cuentas[i].saldo) { cout << "Saldo insuficiente o monto invalido.\n"; return; }
    cuentas[i].saldo -= monto; cuentas[destino].saldo += monto;
    guardar(); cout << "Transferencia realizada.\n";
}

int main() {
    cargar();
    if (cantidad == 0) { cout << "No hay cuentas registradas.\n"; return 0; }
    int i = iniciarSesion();
    if (i == -1) { cout << "Acceso bloqueado.\n"; return 0; }
    int opcion;
    do {
        cout << "\n=== CAJERO: " << cuentas[i].usuario << " ===\n1. Ver saldo\n2. Depositar\n3. Retirar\n4. Transferir\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: cout << fixed << setprecision(2) << "Saldo: RD$ " << cuentas[i].saldo << endl; break;
            case 2: depositar(i); break;
            case 3: retirar(i); break;
            case 4: transferir(i); break;
            case 0: cout << "Sesion terminada.\n"; break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
    return 0;
}
