/*
Universidad Autónoma de Santo Domingo UASD
Centro UASD San Pedro, Escuela de informatica 5100-29
Introduccion a la Programacion
Cristian Rosario
Matricula: 100806653
*/

/*
SIMULACRO 15 - PROVEEDORES.
CAMBIO PRINCIPAL: El Dueno registra, lista y busca proveedores en proveedores.txt.
Basado en Accesorios Mashiaj - Etapa 6.
*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// Arreglos para guardar los productos leidos del archivo menu.txt
const int MAX_PRODUCTOS = 20;
string nombresPerfumes[MAX_PRODUCTOS];
double preciosPerfumes[MAX_PRODUCTOS];
int totalProductos = 0;

// Datos del usuario que inicio sesion
string usuarioActivo;
string perfilActivo;

// Prototipos de las funciones
bool validarUsuario();
bool cargarMenu();
void mostrarNegocio();
void mostrarMenu();
string obtenerPerfume(int opcion);
double obtenerPrecio(int opcion);
double calcularITBIS(double subtotal);
double calcularTotalVenta(int cantidades[]);
string obtenerFecha();
int obtenerNumeroRecibo();
bool guardarVenta(int numeroRecibo, string nombreCliente, string fecha, double totalVenta);
void mostrarFactura(int cantidades[], string nombreCliente, string telefonoCliente,
                    int numeroRecibo, string fecha);
void guardarRecibo(int cantidades[], string nombreCliente, string telefonoCliente,
                   int numeroRecibo, string fecha);
void guardarCliente(string nombreCliente, string telefonoCliente);

void administrarProveedores();
bool existeCodigoProveedor(int codigo);
void listarProveedores();
void buscarProveedor();
int main() {

    int opcion;
    int cantidad;

    // Variables para los datos del cliente
    string nombreCliente;
    string telefonoCliente;

    // Arreglo para guardar las cantidades compradas
    int cantidades[MAX_PRODUCTOS] = {0};

    // Validar usuario y clave antes de dar acceso
    if (!validarUsuario()) {
        return 0;
    }

    // Limpiar la pantalla despues de iniciar sesion correctamente (Windows)
    system("cls");

    // Leer los productos del archivo menu.txt
    if (!cargarMenu()) {
        return 0;
    }

    mostrarNegocio();

    // NUEVO: menu de proveedores solamente para el Dueno.
    if (perfilActivo == "Dueno") {
        int inicial;
        cout << "\n1. Realizar venta" << endl;
        cout << "2. Administrar proveedores" << endl;
        cout << "Seleccione: ";
        cin >> inicial;
        while (cin.fail() || inicial < 1 || inicial > 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Seleccione 1 o 2: ";
            cin >> inicial;
        }
        if (inicial == 2) {
            administrarProveedores();
            return 0;
        }
    }

    // Mostrar quien esta atendiendo la venta
    cout << "Usuario: " << usuarioActivo << endl;
    cout << "Perfil: " << perfilActivo << endl;

    do {
        mostrarMenu();

        cout << "\nSeleccione una opcion (0-" << totalProductos << "): ";
        cin >> opcion;

        // Validar la opcion
        while (opcion < 0 || opcion > totalProductos) {
            cout << "Opcion invalida. Seleccione del 0 al "
                 << totalProductos << ": ";
            cin >> opcion;
        }

        if (opcion != 0) {

            cout << "\nPerfume seleccionado: "
                 << obtenerPerfume(opcion) << endl;

            cout << "Precio: RD$ "
                 << obtenerPrecio(opcion) << endl;

            cout << "Cantidad que desea comprar: ";
            cin >> cantidad;

            // Validar la cantidad
            while (cantidad <= 0) {
                cout << "Cantidad invalida. Introduzca una cantidad mayor que 0: ";
                cin >> cantidad;
            }

            // Acumular las cantidades de cada perfume
            cantidades[opcion - 1] += cantidad;

            cout << "\nProducto agregado a su pedido." << endl;
            cout << "Puede seguir comprando o elegir 0 para finalizar."
                 << endl;
        }

    } while (opcion != 0);

    // No generar una venta sin productos
    int totalUnidades = 0;
    for (int i = 0; i < totalProductos; i++) {
        totalUnidades += cantidades[i];
    }

    if (totalUnidades == 0) {
        cout << "\nNo se realizo ninguna compra." << endl;
        return 0;
    }

    // Solicitar los datos del cliente
    cin.ignore(1000, '\n');

    cout << "\nIntroduzca el nombre del cliente: ";
    getline(cin, nombreCliente);

    cout << "Introduzca el numero de telefono: ";
    getline(cin, telefonoCliente);

    // Obtener el numero consecutivo del recibo y la fecha actual
    int numeroRecibo = obtenerNumeroRecibo();
    string fecha = obtenerFecha();

    // Calcular el total de la venta incluyendo ITBIS
    double totalVenta = calcularTotalVenta(cantidades);

    // Registrar primero la venta para reservar su numero de recibo
    if (!guardarVenta(numeroRecibo, nombreCliente, fecha, totalVenta)) {
        return 0;
    }

    // Mostrar factura al finalizar
    mostrarFactura(cantidades, nombreCliente, telefonoCliente, numeroRecibo, fecha);

    // Guardar los datos del cliente
    guardarCliente(nombreCliente, telefonoCliente);

    // Guardar la factura en el archivo recibo.txt
    guardarRecibo(cantidades, nombreCliente, telefonoCliente, numeroRecibo, fecha);

    return 0;
}

// Funcion que valida el usuario, la clave y obtiene su perfil
bool validarUsuario() {

    string Usuario;
    string Clave;
    string usuarioGuardado;
    string claveGuardada;
    string perfilGuardado;

    cout << "\nIntroduzca su Usuario: ";
    getline(cin, Usuario);

    cout << "Introduzca su Clave: ";
    getline(cin, Clave);

    // Abrir el archivo para lectura
    fstream archivo("usuarios.txt", ios::in);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo usuarios.txt" << endl;
        return false;
    }

    // Leer los registros separados por una linea vacia
    while (getline(archivo, usuarioGuardado)) {

        // Ignorar las lineas vacias entre registros
        if (usuarioGuardado != "") {

            if (!getline(archivo, claveGuardada)) {
                break;
            }

            // Tercera linea: perfil. Los usuarios antiguos no la tienen.
            if (!getline(archivo, perfilGuardado)) {
                perfilGuardado = "";
            }

            if (perfilGuardado == "") {
                perfilGuardado = "Vendedor";
            }

            // Comprobar que el usuario y su clave coincidan
            if (Usuario == usuarioGuardado &&
                Clave == claveGuardada) {

                usuarioActivo = usuarioGuardado;
                perfilActivo = perfilGuardado;

                archivo.close();

                cout << "\nAcceso exitoso." << endl;
                return true;
            }
        }
    }

    archivo.close();

    cout << "\nUsuario o clave incorrectos. Acceso denegado."
         << endl;

    return false;
}

// Funcion que carga del archivo los nombres y precios de los perfumes
bool cargarMenu() {

    fstream archivo("menu.txt", ios::in);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo menu.txt" << endl;
        return false;
    }

    // Cada perfume ocupa dos lineas: nombre y precio
    while (totalProductos < MAX_PRODUCTOS &&
           getline(archivo, nombresPerfumes[totalProductos])) {

        // Ignorar las lineas vacias del archivo
        if (nombresPerfumes[totalProductos] == "") {
            continue;
        }

        // Validar el precio del perfume
        if (!(archivo >> preciosPerfumes[totalProductos]) ||
            preciosPerfumes[totalProductos] <= 0) {

            cout << "Error en los datos del archivo menu.txt" << endl;

            archivo.close();
            return false;
        }

        archivo.ignore(1000, '\n');
        totalProductos++;
    }

    if (totalProductos == MAX_PRODUCTOS) {

        string extra;

        // Revisar si existen mas productos, ignorando lineas vacias
        while (getline(archivo, extra)) {
            if (extra != "") {
                cout << "Error: menu.txt permite un maximo de "
                     << MAX_PRODUCTOS << " productos." << endl;
                archivo.close();
                return false;
            }
        }
    }

    archivo.close();

    if (totalProductos == 0) {
        cout << "El archivo menu.txt no contiene productos." << endl;
        return false;
    }

    return true;
}

// Funcion que muestra los datos del negocio
void mostrarNegocio() {

    cout << "===============================================================" << endl;
    cout << "                       ACCESORIOS MASHIAJ" << endl;
    cout << "                     Tu perfumeria preferida" << endl;
    cout << "===============================================================" << endl;
}

// Funcion que muestra el menu
void mostrarMenu() {

    cout << fixed << setprecision(2);

    cout << "\n                      MENU DE PERFUMES\n" << endl;

    cout << "+--------+------------------------------------------+------------+" << endl;

    cout << "| " << left << setw(6) << "Opcion"
         << " | " << setw(40) << "Perfume"
         << " | " << right << setw(10) << "Precio RD$"
         << " |" << endl;

    cout << "+--------+------------------------------------------+------------+" << endl;

    for (int i = 1; i <= totalProductos; i++) {

        cout << "| " << left << setw(6) << i
             << " | " << setw(40) << obtenerPerfume(i)
             << " | " << right << setw(10) << obtenerPrecio(i)
             << " |" << endl;
    }

    cout << "+--------+------------------------------------------+------------+" << endl;
    cout << "0. Finalizar compra" << endl;
}

// Funcion que devuelve el nombre del perfume
string obtenerPerfume(int opcion) {

    if (opcion >= 1 && opcion <= totalProductos) {
        return nombresPerfumes[opcion - 1];
    }

    return "Perfume no encontrado";
}

// Funcion que devuelve el precio
double obtenerPrecio(int opcion) {

    if (opcion >= 1 && opcion <= totalProductos) {
        return preciosPerfumes[opcion - 1];
    }

    return 0;
}

// Funcion que calcula el ITBIS
double calcularITBIS(double subtotal) {

    double itbis;

    itbis = subtotal * 0.18;

    return itbis;
}

// Funcion que calcula el total de la venta incluyendo el ITBIS
double calcularTotalVenta(int cantidades[]) {

    double subtotal = 0;

    for (int i = 0; i < totalProductos; i++) {
        subtotal += cantidades[i] * obtenerPrecio(i + 1);
    }

    return subtotal + calcularITBIS(subtotal);
}

// Funcion que devuelve la fecha actual del equipo
string obtenerFecha() {

    time_t ahora = time(0);
    tm *fechaActual = localtime(&ahora);
    char fecha[11];

    strftime(fecha, 11, "%d/%m/%Y", fechaActual);

    return fecha;
}

// Funcion que busca el ultimo numero de recibo en ventas.txt
int obtenerNumeroRecibo() {

    fstream archivo("ventas.txt", ios::in);
    int ultimoRecibo = 0;
    int numero;
    string linea;

    if (archivo.is_open()) {

        // Saltar la primera linea de titulos y la linea separadora
        getline(archivo, linea);
        getline(archivo, linea);

        // Leer el primer numero de cada fila
        while (archivo >> numero) {

            getline(archivo, linea);

            if (numero > ultimoRecibo) {
                ultimoRecibo = numero;
            }
        }

        archivo.close();
    }

    return ultimoRecibo + 1;
}

// Funcion que agrega una fila con la venta en ventas.txt
bool guardarVenta(int numeroRecibo, string nombreCliente, string fecha, double totalVenta) {

    bool archivoVacio = true;
    string primeraLinea;

    // Verificar si ya existen registros para no repetir los titulos
    fstream lectura("ventas.txt", ios::in);

    if (lectura.is_open()) {
        if (getline(lectura, primeraLinea)) {
            archivoVacio = false;
        }
        lectura.close();
    }

    // Abrir en modo agregar para conservar las ventas anteriores
    fstream archivo("ventas.txt", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo ventas.txt" << endl;
        return false;
    }

    // Escribir titulos solamente cuando el archivo esta vacio
    if (archivoVacio) {
        archivo << left
                << setw(12) << "Recibo"
                << setw(27) << "Usuario (perfil)"
                << setw(30) << "Nombre del cliente"
                << setw(14) << "Fecha"
                << "Total con ITBIS" << endl;
        archivo << "------------------------------------------------------------------------------------------" << endl;
    }

    // Usuario y perfil ocupan una misma columna
    string usuarioPerfil = usuarioActivo + " (" + perfilActivo + ")";

    archivo << left
            << setw(12) << numeroRecibo
            << setw(27) << usuarioPerfil
            << setw(30) << nombreCliente
            << setw(14) << fecha
            << fixed << setprecision(2) << totalVenta << endl;

    bool guardado = archivo.good();
    archivo.close();

    if (!guardado) {
        cout << "Error al guardar la venta en ventas.txt" << endl;
        return false;
    }

    cout << "\nVenta No. " << numeroRecibo << " registrada en ventas.txt" << endl;

    return true;
}

// Funcion que genera la factura
void mostrarFactura(int cantidades[], string nombreCliente, string telefonoCliente,
                    int numeroRecibo, string fecha) {

    double subtotal = 0;
    double itbis;
    double totalGeneral;
    double importe;

    int totalUnidades = 0;

    cout << "\n\n========================================================================" << endl;
    cout << "                       ACCESORIOS MASHIAJ" << endl;
    cout << "                         FACTURA DE COMPRA" << endl;
    cout << "========================================================================" << endl;

    // Mostrar el numero de recibo, fecha, usuario y perfil
    cout << "Numero de recibo: " << numeroRecibo << endl;
    cout << "Fecha: " << fecha << endl;
    cout << "Usuario: " << usuarioActivo << endl;
    cout << "Perfil: " << perfilActivo << endl;

    // Mostrar los datos del cliente en la factura de pantalla
    cout << "Nombre del cliente: " << nombreCliente << endl;
    cout << "Numero de telefono: " << telefonoCliente << endl;
    cout << endl;

    cout << fixed << setprecision(2);

    cout << left
         << setw(36) << "Perfume"
         << right << setw(10) << "Cantidad"
         << setw(12) << "Precio"
         << setw(14) << "Importe" << endl;

    cout << "------------------------------------------------------------------------" << endl;

    // Recorrer los productos del menu
    for (int i = 0; i < totalProductos; i++) {

        // Mostrar solamente los perfumes comprados
        if (cantidades[i] > 0) {

            importe = cantidades[i] * obtenerPrecio(i + 1);

            cout << left << setw(36) << obtenerPerfume(i + 1)
                 << right << setw(10) << cantidades[i]
                 << setw(12) << obtenerPrecio(i + 1)
                 << setw(14) << importe << endl;

            subtotal += importe;
            totalUnidades += cantidades[i];
        }
    }

    // Llamar la funcion que calcula el ITBIS
    itbis = calcularITBIS(subtotal);

    // Calcular el total general
    totalGeneral = subtotal + itbis;

    cout << "------------------------------------------------------------------------" << endl;
    cout << "Total de unidades: " << totalUnidades << endl;
    cout << "Subtotal: RD$ " << subtotal << endl;
    cout << "ITBIS (18%): RD$ " << itbis << endl;
    cout << "------------------------------------------------------------------------" << endl;
    cout << "TOTAL GENERAL: RD$ " << totalGeneral << endl;
    cout << "========================================================================" << endl;
    cout << "Gracias por comprar en Accesorios Mashiaj." << endl;
}

// Funcion que guarda la factura en el archivo recibo.txt
void guardarRecibo(int cantidades[], string nombreCliente, string telefonoCliente,
                   int numeroRecibo, string fecha) {

    // Abrir el archivo en modo salida
    fstream archivo("recibo.txt", ios::out);

    // Validar que el archivo se haya abierto
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo recibo.txt" << endl;
        return;
    }

    double subtotal = 0;
    double itbis;
    double totalGeneral;
    double importe;

    int totalUnidades = 0;

    // Escribir el encabezado del recibo
    archivo << "\n\n===============================================================" << endl;
    archivo << "                       ACCESORIOS MASHIAJ" << endl;
    archivo << "                         FACTURA DE COMPRA" << endl;
    archivo << "===============================================================" << endl;

    // Escribir el numero de recibo, fecha, usuario y perfil
    archivo << "Numero de recibo: " << numeroRecibo << endl;
    archivo << "Fecha: " << fecha << endl;
    archivo << "Usuario: " << usuarioActivo << endl;
    archivo << "Perfil: " << perfilActivo << endl;

    // Escribir los datos del cliente en el recibo
    archivo << "Nombre del cliente: " << nombreCliente << endl;
    archivo << "Numero de telefono: " << telefonoCliente << endl;
    archivo << endl;

    archivo << fixed << setprecision(2);

    archivo << left
            << setw(36) << "Perfume"
            << right << setw(10) << "Cantidad"
            << setw(12) << "Precio"
            << setw(14) << "Importe" << endl;

    archivo << "------------------------------------------------------------------------" << endl;

    // Recorrer los productos del menu
    for (int i = 0; i < totalProductos; i++) {

        // Mostrar solamente los perfumes comprados
        if (cantidades[i] > 0) {

            importe = cantidades[i] * obtenerPrecio(i + 1);

            archivo << left << setw(36) << obtenerPerfume(i + 1)
                    << right << setw(10) << cantidades[i]
                    << setw(12) << obtenerPrecio(i + 1)
                    << setw(14) << importe << endl;

            subtotal += importe;
            totalUnidades += cantidades[i];
        }
    }

    // Llamar la funcion que calcula el ITBIS
    itbis = calcularITBIS(subtotal);

    // Calcular el total general
    totalGeneral = subtotal + itbis;

    archivo << "------------------------------------------------------------------------" << endl;
    archivo << "Total de unidades: " << totalUnidades << endl;
    archivo << "Subtotal: RD$ " << subtotal << endl;
    archivo << "ITBIS (18%): RD$ " << itbis << endl;
    archivo << "------------------------------------------------------------------------" << endl;
    archivo << "TOTAL GENERAL: RD$ " << totalGeneral << endl;
    archivo << "===============================================================" << endl;
    archivo << "Gracias por comprar en Accesorios Mashiaj." << endl;

    // Cerrar el archivo
    archivo.close();

    cout << "\nFactura guardada en recibo.txt" << endl;
}

// Funcion que guarda los datos del cliente
void guardarCliente(string nombreCliente, string telefonoCliente) {

    // Abrir el archivo cliente.txt en modo agregar
    fstream archivo("cliente.txt", ios::app);

    // Validar que el archivo se haya abierto
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo cliente.txt" << endl;
        return;
    }

    // Escribir los datos del cliente
    archivo << "DATOS DEL CLIENTE" << endl;
    archivo << "Nombre: " << nombreCliente << endl;
    archivo << "Telefono: " << telefonoCliente << endl << endl;

    // Cerrar el archivo
    archivo.close();

    cout << "\nDatos del cliente guardados en cliente.txt" << endl;
}

// NUEVO: recorrer proveedores.txt y determinar si ya se registro este codigo.
bool existeCodigoProveedor(int codigo) {
    fstream archivo("proveedores.txt", ios::in);
    if (!archivo.is_open()) return false;
    int codigoGuardado;
    string nombre, telefono, producto, ciudad, separador;
    while (archivo >> codigoGuardado) {
        archivo.ignore(1000, '\n');
        if (!getline(archivo, nombre) || !getline(archivo, telefono) ||
            !getline(archivo, producto) || !getline(archivo, ciudad)) break;
        getline(archivo, separador);
        if (codigo == codigoGuardado) {
            archivo.close();
            return true;
        }
    }
    archivo.close();
    return false;
}

// NUEVO: mostrar proveedores registrados sin modificar su archivo.
void listarProveedores() {
    fstream archivo("proveedores.txt", ios::in);
    if (!archivo.is_open()) { cout << "No hay proveedores." << endl; return; }
    int codigo;
    string nombre, telefono, producto, ciudad, separador;
    while (archivo >> codigo) {
        archivo.ignore(1000, '\n');
        if (!getline(archivo, nombre) || !getline(archivo, telefono) ||
            !getline(archivo, producto) || !getline(archivo, ciudad)) break;
        getline(archivo, separador);
        cout << "Codigo: " << codigo << " | Nombre: " << nombre
             << " | Telefono: " << telefono
             << " | Producto: " << producto
             << " | Ciudad: " << ciudad << endl;
    }
    archivo.close();
}

// NUEVO: buscar proveedor por codigo usando lectura con fstream.
void buscarProveedor() {
    int codigoBuscado;
    cout << "Codigo que desea buscar: ";
    cin >> codigoBuscado;
    while (cin.fail() || codigoBuscado <= 0) {
        cin.clear(); cin.ignore(1000, '\n');
        cout << "Introduzca un codigo positivo: "; cin >> codigoBuscado;
    }
    fstream archivo("proveedores.txt", ios::in);
    if (!archivo.is_open()) { cout << "No hay proveedores." << endl; return; }
    int codigo;
    bool encontrado = false;
    string nombre, telefono, producto, ciudad, separador;
    while (archivo >> codigo) {
        archivo.ignore(1000, '\n');
        if (!getline(archivo, nombre) || !getline(archivo, telefono) ||
            !getline(archivo, producto) || !getline(archivo, ciudad)) break;
        getline(archivo, separador);
        if (codigo == codigoBuscado) {
            cout << "Proveedor encontrado: " << nombre << endl;
            cout << "Telefono: " << telefono << endl;
            cout << "Producto: " << producto << endl;
            cout << "Ciudad: " << ciudad << endl;
            encontrado = true;
            break;
        }
    }
    archivo.close();
    if (!encontrado) cout << "No se encontro ese codigo." << endl;
}

// NUEVO: menu para crear y consultar proveedores (solo Dueno).
void administrarProveedores() {
    if (perfilActivo != "Dueno") { cout << "Acceso denegado." << endl; return; }
    int opcion;
    do {
        cout << "\n===== PROVEEDORES =====" << endl;
        cout << "1. Registrar proveedor" << endl;
        cout << "2. Mostrar proveedores" << endl;
        cout << "3. Buscar proveedor" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        while (cin.fail() || opcion < 0 || opcion > 3) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Opcion invalida: "; cin >> opcion;
        }
        if (opcion == 1) {
            int codigo;
            cout << "Codigo numerico: "; cin >> codigo;
            while (cin.fail() || codigo <= 0) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Codigo positivo: "; cin >> codigo;
            }
            if (existeCodigoProveedor(codigo)) {
                cout << "Ese codigo ya fue registrado." << endl;
                continue;
            }
            string nombre, telefono, producto, ciudad;
            cin.ignore(1000, '\n');
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Telefono: "; getline(cin, telefono);
            cout << "Producto: "; getline(cin, producto);
            cout << "Ciudad: "; getline(cin, ciudad);
            if (nombre == "" || telefono == "" || producto == "" || ciudad == "") {
                cout << "No se permiten campos vacios." << endl;
                continue;
            }
            fstream archivo("proveedores.txt", ios::app);
            if (!archivo.is_open()) { cout << "Error al guardar." << endl; continue; }
            archivo << codigo << endl << nombre << endl << telefono << endl
                    << producto << endl << ciudad << endl << endl;
            archivo.close();
            cout << "Proveedor registrado." << endl;
        }
        if (opcion == 2) listarProveedores();
        if (opcion == 3) buscarProveedor();
    } while (opcion != 0);
}
