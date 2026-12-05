/*
SIMULACRO 01 - SISTEMA DE ESTUDIANTES Y CALIFICACIONES
Programa independiente: registrar, consultar, listar y calcular promedios.
Practica: struct, arreglos, funciones, switch, ciclos y fstream.
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 50;
struct Estudiante { string matricula, nombre; double nota1, nota2, nota3; };
Estudiante estudiantes[MAX];
int cantidad = 0;

double promedio(Estudiante e) { return (e.nota1 + e.nota2 + e.nota3) / 3.0; }

void cargar() {
    fstream archivo("estudiantes.txt", ios::in);
    if (!archivo.is_open()) return;
    while (cantidad < MAX && getline(archivo, estudiantes[cantidad].matricula)) {
        if (estudiantes[cantidad].matricula == "") continue;
        if (!getline(archivo, estudiantes[cantidad].nombre)) break;
        if (!(archivo >> estudiantes[cantidad].nota1 >> estudiantes[cantidad].nota2 >> estudiantes[cantidad].nota3)) break;
        archivo.ignore(1000, '\n');
        cantidad++;
    }
    archivo.close();
}

void guardar() {
    fstream archivo("estudiantes.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < cantidad; i++) {
        archivo << estudiantes[i].matricula << endl << estudiantes[i].nombre << endl;
        archivo << estudiantes[i].nota1 << " " << estudiantes[i].nota2 << " " << estudiantes[i].nota3 << endl;
    }
    archivo.close();
}

void registrar() {
    if (cantidad == MAX) { cout << "No hay espacio para mas estudiantes.\n"; return; }
    Estudiante e;
    cin.ignore(1000, '\n');
    cout << "Matricula: "; getline(cin, e.matricula);
    for (int i = 0; i < cantidad; i++) {
        if (estudiantes[i].matricula == e.matricula) { cout << "Matricula ya registrada.\n"; return; }
    }
    cout << "Nombre completo: "; getline(cin, e.nombre);
    cout << "Nota 1 (0-100): "; cin >> e.nota1;
    cout << "Nota 2 (0-100): "; cin >> e.nota2;
    cout << "Nota 3 (0-100): "; cin >> e.nota3;
    if (e.nota1 < 0 || e.nota1 > 100 || e.nota2 < 0 || e.nota2 > 100 || e.nota3 < 0 || e.nota3 > 100) {
        cout << "Notas fuera de rango.\n"; return;
    }
    estudiantes[cantidad] = e;
    cantidad++;
    guardar();
    cout << "Estudiante registrado.\n";
}

void mostrarUno(Estudiante e) {
    cout << fixed << setprecision(2);
    cout << e.matricula << " | " << e.nombre << " | Promedio: " << promedio(e);
    if (promedio(e) >= 70) cout << " | Aprobado\n";
    else cout << " | Reprobado\n";
}

void listar() {
    if (cantidad == 0) { cout << "No hay estudiantes.\n"; return; }
    for (int i = 0; i < cantidad; i++) mostrarUno(estudiantes[i]);
}

void buscar() {
    string matricula;
    cin.ignore(1000, '\n');
    cout << "Matricula a consultar: "; getline(cin, matricula);
    for (int i = 0; i < cantidad; i++) {
        if (estudiantes[i].matricula == matricula) { mostrarUno(estudiantes[i]); return; }
    }
    cout << "Estudiante no encontrado.\n";
}

void promedioGrupo() {
    if (cantidad == 0) { cout << "No hay estudiantes.\n"; return; }
    double suma = 0;
    for (int i = 0; i < cantidad; i++) suma += promedio(estudiantes[i]);
    cout << fixed << setprecision(2) << "Promedio del grupo: " << suma / cantidad << endl;
}

int main() {
    cargar();
    int opcion;
    do {
        cout << "\n=== CONTROL DE ESTUDIANTES ===\n1. Registrar\n2. Listar\n3. Buscar matricula\n4. Promedio del grupo\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: promedioGrupo(); break;
            case 0: cout << "Fin del programa.\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
