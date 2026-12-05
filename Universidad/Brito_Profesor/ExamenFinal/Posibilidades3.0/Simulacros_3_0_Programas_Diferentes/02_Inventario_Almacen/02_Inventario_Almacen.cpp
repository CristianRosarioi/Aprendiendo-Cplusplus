/*
SIMULACRO 02 - INVENTARIO DE ALMACEN
Sistema nuevo: registrar articulos, reponer, despachar, cambiar precio.
Practica: struct, arreglos, funciones, switch, persistencia en .txt.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int MAX = 40;
struct Producto { string codigo, nombre; double precio; int stock; };
Producto productos[MAX];
int cantidad = 0;

int posicion(string codigo) {
    for (int i = 0; i < cantidad; i++) if (productos[i].codigo == codigo) return i;
    return -1;
}

void cargar() {
    fstream archivo("almacen.txt", ios::in);
    if (!archivo.is_open()) return;
    while (cantidad < MAX && getline(archivo, productos[cantidad].codigo)) {
        if (productos[cantidad].codigo == "") continue;
        if (!getline(archivo, productos[cantidad].nombre)) break;
        if (!(archivo >> productos[cantidad].precio >> productos[cantidad].stock)) break;
        archivo.ignore(1000, '\n'); cantidad++;
    }
    archivo.close();
}

void guardar() {
    fstream archivo("almacen.txt", ios::out);
    if (!archivo.is_open()) { cout << "No se pudo guardar el inventario.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << productos[i].codigo << endl << productos[i].nombre << endl
                << productos[i].precio << " " << productos[i].stock << endl;
    archivo.close();
}

void listar() {
    cout << fixed << setprecision(2);
    cout << left << setw(9) << "Codigo" << setw(25) << "Producto" << setw(12) << "Precio" << "Stock\n";
    for (int i = 0; i < cantidad; i++)
        cout << left << setw(9) << productos[i].codigo << setw(25) << productos[i].nombre
             << setw(12) << productos[i].precio << productos[i].stock << endl;
}

void agregar() {
    if (cantidad >= MAX) { cout << "Inventario lleno.\n"; return; }
    Producto p;
    cin.ignore(1000, '\n');
    cout << "Codigo: "; getline(cin, p.codigo);
    if (p.codigo == "" || posicion(p.codigo) != -1) { cout << "Codigo vacio o repetido.\n"; return; }
    cout << "Nombre: "; getline(cin, p.nombre);
    cout << "Precio: "; cin >> p.precio;
    cout << "Existencia inicial: "; cin >> p.stock;
    if (p.precio <= 0 || p.stock < 0 || p.nombre == "") { cout << "Datos invalidos.\n"; return; }
    productos[cantidad++] = p;
    guardar(); cout << "Producto agregado.\n";
}

void movimiento(int tipo) {
    string codigo;
    cin.ignore(1000, '\n');
    cout << "Codigo del producto: "; getline(cin, codigo);
    int i = posicion(codigo);
    if (i == -1) { cout << "Producto inexistente.\n"; return; }
    if (tipo == 3) {
        double nuevo;
        cout << "Nuevo precio: "; cin >> nuevo;
        if (nuevo <= 0) { cout << "Precio invalido.\n"; return; }
        productos[i].precio = nuevo;
    } else {
        int unidades;
        cout << "Cantidad de unidades: "; cin >> unidades;
        if (unidades <= 0) { cout << "Cantidad invalida.\n"; return; }
        if (tipo == 1) productos[i].stock += unidades;
        else {
            if (unidades > productos[i].stock) { cout << "No hay suficientes unidades.\n"; return; }
            productos[i].stock -= unidades;
        }
    }
    guardar(); cout << "Inventario actualizado.\n";
}

int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== ALMACEN ===\n1. Ver articulos\n2. Nuevo articulo\n3. Reponer unidades\n4. Despachar unidades\n5. Cambiar precio\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: listar(); break;
            case 2: agregar(); break;
            case 3: movimiento(1); break;
            case 4: movimiento(2); break;
            case 5: movimiento(3); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
