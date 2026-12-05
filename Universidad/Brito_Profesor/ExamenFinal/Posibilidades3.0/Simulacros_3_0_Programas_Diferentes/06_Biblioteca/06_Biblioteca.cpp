/*
SIMULACRO 06 - PRESTAMOS DE BIBLIOTECA
Registrar libros, prestar ejemplares, devolverlos y buscar titulos.
Practica: struct, arrays, funciones, switch, getline, fstream.
*/
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const int MAX = 40;
struct Libro { string codigo, titulo, autor; int disponibles, prestados; };
Libro libros[MAX]; int cantidad = 0;

int buscarCodigo(string codigo) {
    for (int i = 0; i < cantidad; i++) if (libros[i].codigo == codigo) return i;
    return -1;
}
void cargar() {
    fstream archivo("biblioteca.txt", ios::in);
    if (!archivo.is_open()) return;
    while (cantidad < MAX && getline(archivo, libros[cantidad].codigo)) {
        if (libros[cantidad].codigo == "") continue;
        if (!getline(archivo, libros[cantidad].titulo)) break;
        if (!getline(archivo, libros[cantidad].autor)) break;
        if (!(archivo >> libros[cantidad].disponibles >> libros[cantidad].prestados)) break;
        archivo.ignore(1000, '\n'); cantidad++;
    }
    archivo.close();
}
void guardar() {
    fstream archivo("biblioteca.txt", ios::out);
    if (!archivo.is_open()) { cout << "Error al guardar.\n"; return; }
    for (int i = 0; i < cantidad; i++)
        archivo << libros[i].codigo << endl << libros[i].titulo << endl << libros[i].autor << endl
                << libros[i].disponibles << " " << libros[i].prestados << endl;
    archivo.close();
}
void listar() {
    for (int i = 0; i < cantidad; i++)
        cout << libros[i].codigo << " | " << libros[i].titulo << " | " << libros[i].autor
             << " | Libres: " << libros[i].disponibles << " | Prestados: " << libros[i].prestados << endl;
    if (cantidad == 0) cout << "No hay libros.\n";
}
void registrar() {
    if (cantidad == MAX) { cout << "Catalogo lleno.\n"; return; }
    Libro libro; cin.ignore(1000, '\n');
    cout << "Codigo: "; getline(cin, libro.codigo);
    if (libro.codigo == "" || buscarCodigo(libro.codigo) != -1) { cout << "Codigo invalido o repetido.\n"; return; }
    cout << "Titulo: "; getline(cin, libro.titulo);
    cout << "Autor: "; getline(cin, libro.autor);
    cout << "Ejemplares: "; cin >> libro.disponibles;
    if (libro.titulo == "" || libro.disponibles < 0) { cout << "Datos invalidos.\n"; return; }
    libro.prestados = 0;
    libros[cantidad++] = libro; guardar(); cout << "Libro registrado.\n";
}
void movimiento(bool prestar) {
    string codigo; cin.ignore(1000, '\n');
    cout << "Codigo: "; getline(cin, codigo);
    int i = buscarCodigo(codigo);
    if (i == -1) { cout << "Libro no encontrado.\n"; return; }
    if (prestar) {
        if (libros[i].disponibles == 0) { cout << "Sin ejemplares disponibles.\n"; return; }
        libros[i].disponibles--; libros[i].prestados++;
        cout << "Prestamo registrado.\n";
    } else {
        if (libros[i].prestados == 0) { cout << "No hay prestamos pendientes.\n"; return; }
        libros[i].prestados--; libros[i].disponibles++;
        cout << "Devolucion registrada.\n";
    }
    guardar();
}
void buscarTitulo() {
    string texto; cin.ignore(1000, '\n');
    cout << "Parte del titulo: "; getline(cin, texto);
    bool hay = false;
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].titulo.find(texto) != string::npos) {
            cout << libros[i].codigo << " - " << libros[i].titulo << " (" << libros[i].disponibles << " libres)\n";
            hay = true;
        }
    }
    if (!hay) cout << "Sin resultados.\n";
}
int main() {
    cargar(); int opcion;
    do {
        cout << "\n=== BIBLIOTECA ===\n1. Registrar libro\n2. Listar\n3. Prestar\n4. Devolver\n5. Buscar titulo\n0. Salir\nOpcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1: registrar(); break;
            case 2: listar(); break;
            case 3: movimiento(true); break;
            case 4: movimiento(false); break;
            case 5: buscarTitulo(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
    return 0;
}
