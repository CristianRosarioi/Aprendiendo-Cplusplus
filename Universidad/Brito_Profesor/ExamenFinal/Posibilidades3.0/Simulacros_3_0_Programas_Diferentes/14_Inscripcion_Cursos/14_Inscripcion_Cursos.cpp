/*
SIMULACRO 14 - SISTEMA DE INSCRIPCION A CURSOS
Cursos con cupos limitados, inscribir estudiantes y consultar inscritos.
Practica: arreglos de struct, funciones, switch, ciclos y archivos.
*/
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const int CURSOS = 4, MAX_INSCRITOS = 60;
struct Curso { string nombre; int cupo, inscritos; };
struct Inscripcion { string matricula, estudiante; int curso; };
Curso cursos[CURSOS];
Inscripcion registro[MAX_INSCRITOS]; int cantidad = 0;
void iniciar() {
    cursos[0].nombre = "Programacion I"; cursos[0].cupo = 3; cursos[0].inscritos = 0;
    cursos[1].nombre = "Matematica I"; cursos[1].cupo = 4; cursos[1].inscritos = 0;
    cursos[2].nombre = "Fisica I"; cursos[2].cupo = 3; cursos[2].inscritos = 0;
    cursos[3].nombre = "Ingles I"; cursos[3].cupo = 4; cursos[3].inscritos = 0;
}
void cargar() {
    fstream archivo("inscripciones.txt", ios::in);
    if (!archivo.is_open()) return;
    Inscripcion r;
    while (cantidad < MAX_INSCRITOS && getline(archivo, r.matricula)) {
        if (r.matricula == "") continue;
        if (!getline(archivo, r.estudiante)) break;
        if (!(archivo >> r.curso)) break;
        archivo.ignore(1000, '\n');
        if (r.curso < 0 || r.curso >= CURSOS || cursos[r.curso].inscritos >= cursos[r.curso].cupo) continue;
        registro[cantidad++] = r;
        cursos[r.curso].inscritos++;
    }
    archivo.close();
}
void guardar() {
    fstream archivo("inscripciones.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << registro[i].matricula << endl << registro[i].estudiante << endl << registro[i].curso << endl;
    archivo.close();
}
void mostrarCursos() {
    for (int i = 0; i < CURSOS; i++)
        cout << i + 1 << ". " << cursos[i].nombre << " | Disponibles: "
             << cursos[i].cupo - cursos[i].inscritos << endl;
}
void inscribir() {
    if (cantidad >= MAX_INSCRITOS) { cout << "Limite general alcanzado.\n"; return; }
    Inscripcion r;
    cin.ignore(1000, '\n');
    cout << "Matricula: "; getline(cin, r.matricula);
    cout << "Nombre: "; getline(cin, r.estudiante);
    mostrarCursos();
    cout << "Numero de curso: "; cin >> r.curso;
    r.curso--;
    if (r.matricula == "" || r.estudiante == "" || r.curso < 0 || r.curso >= CURSOS) {
        cout << "Datos invalidos.\n"; return;
    }
    if (cursos[r.curso].inscritos >= cursos[r.curso].cupo) { cout << "Curso lleno.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        if (registro[i].matricula == r.matricula && registro[i].curso == r.curso) {
            cout << "Ya inscrito en este curso.\n"; return;
        }
    registro[cantidad++] = r;
    cursos[r.curso].inscritos++;
    guardar(); cout << "Inscripcion completada.\n";
}
void consultar() {
    string matricula; cin.ignore(1000, '\n');
    cout << "Matricula a consultar: "; getline(cin, matricula);
    bool existe = false;
    for (int i = 0; i < cantidad; i++) {
        if (registro[i].matricula == matricula) {
            cout << registro[i].estudiante << " | " << cursos[registro[i].curso].nombre << endl;
            existe = true;
        }
    }
    if (!existe) cout << "Sin inscripciones.\n";
}
void retirar() {
    string matricula; int curso;
    cin.ignore(1000, '\n'); cout << "Matricula: "; getline(cin, matricula);
    mostrarCursos(); cout << "Numero de curso a retirar: "; cin >> curso;
    curso--;
    for (int i = 0; i < cantidad; i++) {
        if (registro[i].matricula == matricula && registro[i].curso == curso) {
            cursos[curso].inscritos--;
            for (int j = i; j < cantidad - 1; j++) registro[j] = registro[j + 1];
            cantidad--; guardar(); cout << "Curso retirado.\n"; return;
        }
    }
    cout << "Inscripcion no encontrada.\n";
}
int main() {
    iniciar(); cargar(); int opcion;
    do {
        cout << "\n=== INSCRIPCIONES ===\n1. Ver cursos\n2. Inscribir\n3. Consultar estudiante\n4. Retirar curso\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: mostrarCursos(); break;
            case 2: inscribir(); break;
            case 3: consultar(); break;
            case 4: retirar(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
