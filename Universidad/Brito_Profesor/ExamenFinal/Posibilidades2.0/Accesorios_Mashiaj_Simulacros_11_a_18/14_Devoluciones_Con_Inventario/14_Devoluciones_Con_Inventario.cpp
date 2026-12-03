/*
Universidad Autónoma de Santo Domingo UASD
Centro UASD San Pedro, Escuela de informatica 5100-29
Introduccion a la Programacion
Cristian Rosario
Matricula: 100806653
*/

/*
VERSION 10 - PANEL DE ADMINISTRACION COMPLETO.
A diferencia de la etapa 6, el Dueno puede agregar, cambiar y eliminar
productos, manejar existencias y precios, crear/editar usuarios, ver reportes,
consultar ventas y clientes. El Vendedor solo vende y consulta el inventario.
Ambos pueden cambiar su propia clave. Los datos siguen en archivos .txt.
*/

/*
SIMULACRO 14 - DEVOLUCIONES DE PRODUCTOS.
CAMBIO PRINCIPAL: El Dueno busca recibos, devuelve cantidades al inventario y guarda reembolsos.
Basado en Accesorios Mashiaj - Etapa 6.
*/

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// Arreglos del menu original y existencias del inventario
const int MAX_PRODUCTOS = 20;
string nombresPerfumes[MAX_PRODUCTOS];
double preciosPerfumes[MAX_PRODUCTOS];
int existencias[MAX_PRODUCTOS] = {0};
int totalProductos = 0;

// Arreglos para usuarios: nombre, clave y perfil
const int MAX_USUARIOS = 30;
string nombresUsuarios[MAX_USUARIOS];
string clavesUsuarios[MAX_USUARIOS];
string perfilesUsuarios[MAX_USUARIOS];
int totalUsuarios = 0;

// Datos del usuario que inicio sesion
string usuarioActivo;
string perfilActivo;

// Prototipos de las funciones que ya teniamos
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

// NUEVAS FUNCIONES - menus, usuarios, inventario y consultas
int leerEntero(string mensaje, int minimo, int maximo);
double leerPrecio(string mensaje);
string leerTexto(string mensaje, int maximo);
bool cargarUsuarios();
bool guardarUsuarios();
int buscarUsuario(string nombre);
int contarDuenos();
void administrarUsuarios();
void listarUsuarios();
void cambiarMiClave();
bool cargarInventario();
bool guardarInventario();
bool guardarMenuArchivo();
void mostrarInventario();
void administrarProductos();
void mostrarExistenciasBajas();
void mostrarValorInventario();
void consultarVentas();
void buscarVenta();
void reporteVentas();
void consultarClientes();
void registrarAccion(string accion);
void realizarVenta();
void menuPrincipal();

bool guardarDetalleVenta(int numeroRecibo, int cantidades[]);
void registrarDevolucion();
int main() {
    // Cargar y validar usuarios antes de permitir acceso
    if (!cargarUsuarios()) {
        return 0;
    }
    if (!validarUsuario()) {
        return 0;
    }

    // Limpiar la pantalla despues de entrar (Windows y Mac/Linux)
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

    // Cargar productos de menu.txt y existencias de inventario.txt
    if (!cargarMenu()) {
        return 0;
    }
    if (!cargarInventario()) {
        return 0;
    }

    mostrarNegocio();
    menuPrincipal();
    return 0;
}

// Leer un entero sin quedarse atrapado si escriben letras
int leerEntero(string mensaje, int minimo, int maximo) {
    int numero;
    while (true) {
        cout << mensaje;
        cin >> numero;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Debe introducir un numero." << endl;
        } else {
            cin.ignore(1000, '\n');
            if (numero >= minimo && numero <= maximo) {
                return numero;
            }
            cout << "Numero fuera del rango permitido." << endl;
        }
    }
}

// Leer un precio valido sin usar librerias avanzadas
double leerPrecio(string mensaje) {
    double precio;
    while (true) {
        cout << mensaje;
        cin >> precio;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Debe introducir un numero." << endl;
        } else {
            cin.ignore(1000, '\n');
            if (precio > 0 && precio <= 100000000) {
                return precio;
            }
            cout << "Introduzca un precio mayor que cero." << endl;
        }
    }
}

// Leer una linea de texto, con limite para las columnas del reporte
string leerTexto(string mensaje, int maximo) {
    string texto;
    do {
        cout << mensaje;
        getline(cin, texto);
        if (texto == "" || (int)texto.length() > maximo) {
            cout << "El texto debe tener de 1 a " << maximo << " caracteres." << endl;
        }
    } while (texto == "" || (int)texto.length() > maximo);
    return texto;
}

// Leer usuarios.txt. Acepta registros antiguos SIN perfil (usa Vendedor).
bool cargarUsuarios() {
    fstream archivo("usuarios.txt", ios::in);
    if (!archivo.is_open()) {
        cout << "Error: no existe usuarios.txt. Cree primero un Dueno." << endl;
        return false;
    }
    totalUsuarios = 0;
    string nombre, clave, perfil;
    while (getline(archivo, nombre)) {
        if (nombre == "") {
            continue;
        }
        if (totalUsuarios >= MAX_USUARIOS || !getline(archivo, clave)) {
            cout << "Error de formato o exceso de usuarios en usuarios.txt" << endl;
            archivo.close();
            return false;
        }
        // En la version antigua la tercera linea era vacia
        if (!getline(archivo, perfil) || perfil == "") {
            perfil = "Vendedor";
        }
        if (perfil != "Dueno" && perfil != "Vendedor") {
            perfil = "Vendedor"; // Sin privilegios para perfiles desconocidos
        }
        nombresUsuarios[totalUsuarios] = nombre;
        clavesUsuarios[totalUsuarios] = clave;
        perfilesUsuarios[totalUsuarios] = perfil;
        totalUsuarios++;
    }
    archivo.close();
    if (totalUsuarios == 0) {
        cout << "No hay usuarios registrados." << endl;
        return false;
    }
    return true;
}

// Sobrescribir usuarios.txt solo cuando el Dueno administra usuarios
bool guardarUsuarios() {
    fstream archivo("usuarios.txt", ios::out);
    if (!archivo.is_open()) {
        cout << "Error al guardar usuarios.txt" << endl;
        return false;
    }
    for (int i = 0; i < totalUsuarios; i++) {
        archivo << nombresUsuarios[i] << endl;
        archivo << clavesUsuarios[i] << endl;
        archivo << perfilesUsuarios[i] << endl << endl;
    }
    bool correcto = archivo.good();
    archivo.close();
    return correcto;
}

// Buscar un nombre de usuario. Devuelve -1 si no existe.
int buscarUsuario(string nombre) {
    for (int i = 0; i < totalUsuarios; i++) {
        if (nombresUsuarios[i] == nombre) {
            return i;
        }
    }
    return -1;
}

// Contar cuantos Dueno quedan para proteger la ultima cuenta administradora
int contarDuenos() {
    int cantidad = 0;
    for (int i = 0; i < totalUsuarios; i++) {
        if (perfilesUsuarios[i] == "Dueno") {
            cantidad++;
        }
    }
    return cantidad;
}

// Validar nombre y clave; 3 intentos como practica adicional
bool validarUsuario() {
    for (int intento = 1; intento <= 3; intento++) {
        string usuario, clave;
        cout << "\nIntento " << intento << " de 3" << endl;
        cout << "Introduzca su Usuario: ";
        getline(cin, usuario);
        cout << "Introduzca su Clave: ";
        getline(cin, clave);

        int posicion = buscarUsuario(usuario);
        if (posicion != -1 && clavesUsuarios[posicion] == clave) {
            usuarioActivo = nombresUsuarios[posicion];
            perfilActivo = perfilesUsuarios[posicion];
            cout << "Acceso exitoso. Perfil: " << perfilActivo << endl;
            return true;
        }
        cout << "Usuario o clave incorrectos." << endl;
    }
    cout << "Ha agotado los 3 intentos. Acceso denegado." << endl;
    return false;
}

// Leer los nombres y precios originales desde menu.txt
bool cargarMenu() {
    fstream archivo("menu.txt", ios::in);
    if (!archivo.is_open()) {
        cout << "Error al abrir menu.txt" << endl;
        return false;
    }
    totalProductos = 0;
    while (totalProductos < MAX_PRODUCTOS &&
           getline(archivo, nombresPerfumes[totalProductos])) {
        // Lineas en blanco: ignorar, igual que en la etapa 5 corregida
        if (nombresPerfumes[totalProductos] == "") {
            continue;
        }
        if (!(archivo >> preciosPerfumes[totalProductos]) ||
            preciosPerfumes[totalProductos] <= 0) {
            cout << "Error en los datos de menu.txt" << endl;
            archivo.close();
            return false;
        }
        archivo.ignore(1000, '\n');
        totalProductos++;
    }
    // No se permite superar MAX_PRODUCTOS
    if (totalProductos == MAX_PRODUCTOS) {
        string texto;
        while (getline(archivo, texto)) {
            if (texto != "") {
                cout << "Demasiados productos en menu.txt" << endl;
                archivo.close();
                return false;
            }
        }
    }
    archivo.close();
    if (totalProductos == 0) {
        cout << "No hay productos en menu.txt" << endl;
        return false;
    }
    return true;
}

// Leer inventario.txt: cada producto ocupa dos lineas (nombre y unidades)
// Si el archivo no existe, crear con cero unidades sin inventar existencias.
bool cargarInventario() {
    for (int i = 0; i < totalProductos; i++) {
        existencias[i] = 0;
    }
    fstream archivo("inventario.txt", ios::in);
    if (!archivo.is_open()) {
        cout << "No existe inventario.txt: se creara con stock cero." << endl;
        return guardarInventario();
    }
    string nombre;
    int unidades;
    while (getline(archivo, nombre)) {
        if (nombre == "") {
            continue;
        }
        if (!(archivo >> unidades) || unidades < 0) {
            cout << "Error en los datos de inventario.txt" << endl;
            archivo.close();
            return false;
        }
        archivo.ignore(1000, '\n');
        for (int i = 0; i < totalProductos; i++) {
            if (nombresPerfumes[i] == nombre) {
                existencias[i] = unidades;
                break;
            }
        }
    }
    archivo.close();
    return true;
}

// Guardar inventario: usado cuando se compra o el Dueno modifica existencias
bool guardarInventario() {
    fstream archivo("inventario.txt", ios::out);
    if (!archivo.is_open()) {
        cout << "Error al abrir inventario.txt" << endl;
        return false;
    }
    for (int i = 0; i < totalProductos; i++) {
        archivo << nombresPerfumes[i] << endl;
        archivo << existencias[i] << endl << endl;
    }
    bool correcto = archivo.good();
    archivo.close();
    return correcto;
}

// Guardar el catalogo al agregar, editar o borrar productos
bool guardarMenuArchivo() {
    fstream archivo("menu.txt", ios::out);
    if (!archivo.is_open()) {
        cout << "Error al abrir menu.txt para guardar" << endl;
        return false;
    }
    for (int i = 0; i < totalProductos; i++) {
        archivo << nombresPerfumes[i] << endl;
        archivo << fixed << setprecision(2) << preciosPerfumes[i] << endl;
    }
    bool correcto = archivo.good();
    archivo.close();
    return correcto;
}

// Guardar una anotacion simple cuando el Dueno modifica datos
void registrarAccion(string accion) {
    fstream archivo("auditoria.txt", ios::app);
    if (archivo.is_open()) {
        archivo << obtenerFecha() << " | " << usuarioActivo
                << " | " << accion << endl;
        archivo.close();
    }
}

// Menu principal: Vendedor vende, Dueno vende y administra
void menuPrincipal() {
    int opcion;
    do {
        cout << "\n============= MENU PRINCIPAL =============" << endl;
        cout << "Usuario: " << usuarioActivo << " | Perfil: " << perfilActivo << endl;
        cout << "1. Realizar una venta" << endl;
        cout << "2. Ver productos y existencias" << endl;
        if (perfilActivo == "Dueno") {
            cout << "3. Administrar productos e inventario" << endl;
            cout << "4. Administrar usuarios" << endl;
            cout << "5. Consultar historial de ventas" << endl;
            cout << "6. Reporte de ventas" << endl;
            cout << "7. Buscar venta por recibo" << endl;
            cout << "8. Consultar clientes" << endl;
        }
        cout << "9. Cambiar mi propia clave" << endl;
        if (perfilActivo == "Dueno") cout << "10. Registrar devolucion" << endl;
        cout << "0. Cerrar sesion" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 10);

        if (((opcion >= 3 && opcion <= 8) || opcion == 10) && perfilActivo != "Dueno") {
            cout << "Acceso denegado. Solo el Dueno puede administrar." << endl;
            continue;
        }
        switch (opcion) {
            case 1: realizarVenta(); break;
            case 2: mostrarInventario(); break;
            case 3: administrarProductos(); break;
            case 4: administrarUsuarios(); break;
            case 5: consultarVentas(); break;
            case 6: reporteVentas(); break;
            case 7: buscarVenta(); break;
            case 8: consultarClientes(); break;
            case 9: cambiarMiClave(); break;
            case 10: registrarDevolucion(); break;
            case 0: cout << "Sesion finalizada." << endl; break;
        }
    } while (opcion != 0);
}

// Realizar ventas conservando la logica de la etapa 6
void realizarVenta() {
    if (totalProductos == 0) {
        cout << "No hay productos disponibles." << endl;
        return;
    }
    int cantidades[MAX_PRODUCTOS] = {0};
    int opcion, cantidad;
    do {
        mostrarMenu();
        opcion = leerEntero("\nSeleccione una opcion: ", 0, totalProductos);
        if (opcion != 0) {
            int disponible = existencias[opcion - 1] - cantidades[opcion - 1];
            cout << "\nPerfume seleccionado: " << obtenerPerfume(opcion) << endl;
            cout << "Precio: RD$ " << obtenerPrecio(opcion) << endl;
            cout << "Unidades disponibles: " << disponible << endl;
            if (disponible == 0) {
                cout << "No hay suficientes unidades de este producto." << endl;
                continue;
            }
            cantidad = leerEntero("Cantidad que desea comprar: ", 1, disponible);
            cantidades[opcion - 1] += cantidad;
            cout << "\nProducto agregado a su pedido." << endl;
            cout << "Puede seguir comprando o elegir 0 para finalizar." << endl;
        }
    } while (opcion != 0);

    int totalUnidades = 0;
    for (int i = 0; i < totalProductos; i++) {
        totalUnidades += cantidades[i];
    }
    if (totalUnidades == 0) {
        cout << "No se realizo ninguna compra." << endl;
        return;
    }

    string nombreCliente = leerTexto("\nIntroduzca el nombre del cliente: ", 29);
    string telefonoCliente = leerTexto("Introduzca el numero de telefono: ", 30);
    int numeroRecibo = obtenerNumeroRecibo();
    string fecha = obtenerFecha();
    double totalVenta = calcularTotalVenta(cantidades);

    // Comprobar y actualizar existencias ANTES de registrar la venta
    for (int i = 0; i < totalProductos; i++) {
        existencias[i] -= cantidades[i];
    }
    if (!guardarInventario()) {
        cout << "No se pudo actualizar el inventario. Venta cancelada." << endl;
        for (int i = 0; i < totalProductos; i++) {
            existencias[i] += cantidades[i];
        }
        return;
    }

    // Guardar el nuevo recibo con el numero consecutivo
    if (!guardarVenta(numeroRecibo, nombreCliente, fecha, totalVenta)) {
        // Intentar restaurar existencias si falla registrar la venta
        for (int i = 0; i < totalProductos; i++) {
            existencias[i] += cantidades[i];
        }
        guardarInventario();
        cout << "La venta no fue registrada." << endl;
        return;
    }

    // NUEVO: guardar detalles de productos por numero de recibo.
    // ventas.txt no incluye articulos; este archivo permite devolverlos despues.
    if (!guardarDetalleVenta(numeroRecibo, cantidades)) {
        cout << "AVISO: sin detalle guardado; no se podra devolver esta venta." << endl;
    }
    mostrarFactura(cantidades, nombreCliente, telefonoCliente, numeroRecibo, fecha);
    guardarCliente(nombreCliente, telefonoCliente);
    guardarRecibo(cantidades, nombreCliente, telefonoCliente, numeroRecibo, fecha);
    registrarAccion("Realizo una venta");
}

// Mostrar productos, precios y cantidades existentes
void mostrarInventario() {
    cout << "\n==================== INVENTARIO ====================" << endl;
    cout << left << setw(7) << "Opcion" << setw(40) << "Producto"
         << right << setw(12) << "Precio" << setw(10) << "Unidades" << endl;
    cout << "---------------------------------------------------------------------" << endl;
    for (int i = 0; i < totalProductos; i++) {
        cout << left << setw(7) << i + 1 << setw(40) << nombresPerfumes[i]
             << right << setw(12) << fixed << setprecision(2) << preciosPerfumes[i]
             << setw(10) << existencias[i] << endl;
    }
}

// Mostrar productos que tienen de 0 a 3 unidades
void mostrarExistenciasBajas() {
    cout << "\n===== PRODUCTOS CON POCAS EXISTENCIAS (0 A 3) =====" << endl;
    bool hay = false;
    for (int i = 0; i < totalProductos; i++) {
        if (existencias[i] <= 3) {
            cout << nombresPerfumes[i] << ": " << existencias[i] << " unidades" << endl;
            hay = true;
        }
    }
    if (!hay) {
        cout << "No hay productos con existencias bajas." << endl;
    }
}

// Calcular valor de todos los productos disponibles (precio de venta x stock)
void mostrarValorInventario() {
    double valor = 0;
    int unidades = 0;
    for (int i = 0; i < totalProductos; i++) {
        valor += preciosPerfumes[i] * existencias[i];
        unidades += existencias[i];
    }
    cout << "\nUnidades en inventario: " << unidades << endl;
    cout << "Valor a precios de venta: RD$ " << fixed << setprecision(2)
         << valor << endl;
}

// El Dueno administra altas, precios, nombres, existencias y bajas
void administrarProductos() {
    if (perfilActivo != "Dueno") {
        cout << "Acceso denegado." << endl;
        return;
    }
    int opcion;
    do {
        cout << "\n========= ADMINISTRAR PRODUCTOS =========" << endl;
        cout << "1. Ver inventario" << endl;
        cout << "2. Agregar producto" << endl;
        cout << "3. Cambiar precio" << endl;
        cout << "4. Recibir mercancia (sumar existencias)" << endl;
        cout << "5. Ajustar existencias" << endl;
        cout << "6. Cambiar nombre de producto" << endl;
        cout << "7. Eliminar producto sin existencias" << endl;
        cout << "8. Consultar existencias bajas" << endl;
        cout << "9. Valor del inventario" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Opcion: ", 0, 9);
        if (opcion == 0) break;
        if (opcion == 1) { mostrarInventario(); continue; }
        if (opcion == 8) { mostrarExistenciasBajas(); continue; }
        if (opcion == 9) { mostrarValorInventario(); continue; }

        if (opcion == 2) {
            if (totalProductos >= MAX_PRODUCTOS) {
                cout << "Limite de productos alcanzado." << endl;
                continue;
            }
            string nombre = leerTexto("Nombre del perfume: ", 40);
            bool repetido = false;
            for (int i = 0; i < totalProductos; i++) {
                if (nombresPerfumes[i] == nombre) repetido = true;
            }
            if (repetido) {
                cout << "Ese perfume ya existe." << endl;
                continue;
            }
            double precio = leerPrecio("Precio: RD$ ");
            int stock = leerEntero("Existencias iniciales: ", 0, 1000000);
            nombresPerfumes[totalProductos] = nombre;
            preciosPerfumes[totalProductos] = precio;
            existencias[totalProductos] = stock;
            totalProductos++;
            if (guardarMenuArchivo() && guardarInventario()) {
                cout << "Producto agregado y guardado." << endl;
                registrarAccion("Creo producto " + nombre);
            } else {
                cout << "Revise menu.txt e inventario.txt." << endl;
            }
            continue;
        }

        mostrarInventario();
        int indice = leerEntero("Numero del producto (0 para cancelar): ",
                               0, totalProductos);
        if (indice == 0) continue;
        indice--;

        if (opcion == 3) {
            double precio = leerPrecio("Nuevo precio: RD$ ");
            preciosPerfumes[indice] = precio;
            if (guardarMenuArchivo()) {
                cout << "Precio actualizado." << endl;
                registrarAccion("Cambio precio " + nombresPerfumes[indice]);
            }
        }
        if (opcion == 4) {
            int unidades = leerEntero("Unidades que entraron: ", 1, 1000000);
            if (existencias[indice] > 1000000 - unidades) {
                cout << "Se excede el limite de existencias." << endl;
                continue;
            }
            existencias[indice] += unidades;
            if (guardarInventario()) {
                cout << "Existencias actualizadas." << endl;
                registrarAccion("Recibio inventario " + nombresPerfumes[indice]);
            }
        }
        if (opcion == 5) {
            int nuevo = leerEntero("Nueva cantidad disponible: ", 0, 1000000);
            existencias[indice] = nuevo;
            if (guardarInventario()) {
                cout << "Existencias ajustadas." << endl;
                registrarAccion("Ajusto inventario " + nombresPerfumes[indice]);
            }
        }
        if (opcion == 6) {
            string nuevo = leerTexto("Nuevo nombre: ", 40);
            bool repetido = false;
            for (int i = 0; i < totalProductos; i++) {
                if (i != indice && nombresPerfumes[i] == nuevo) repetido = true;
            }
            if (repetido) {
                cout << "Ya existe un producto con ese nombre." << endl;
                continue;
            }
            string anterior = nombresPerfumes[indice];
            nombresPerfumes[indice] = nuevo;
            if (guardarMenuArchivo() && guardarInventario()) {
                cout << "Nombre actualizado." << endl;
                registrarAccion("Renombro " + anterior + " a " + nuevo);
            }
        }
        if (opcion == 7) {
            if (existencias[indice] > 0) {
                cout << "No se puede eliminar: tiene existencias." << endl;
                continue;
            }
            if (totalProductos == 1) {
                cout << "Debe existir al menos un producto." << endl;
                continue;
            }
            string nombre = nombresPerfumes[indice];
            for (int i = indice; i < totalProductos - 1; i++) {
                nombresPerfumes[i] = nombresPerfumes[i + 1];
                preciosPerfumes[i] = preciosPerfumes[i + 1];
                existencias[i] = existencias[i + 1];
            }
            totalProductos--;
            if (guardarMenuArchivo() && guardarInventario()) {
                cout << "Producto eliminado." << endl;
                registrarAccion("Elimino producto " + nombre);
            }
        }
    } while (opcion != 0);
}

// Listar nombres y perfiles, nunca mostrar claves en pantalla
void listarUsuarios() {
    cout << "\n===== USUARIOS REGISTRADOS =====" << endl;
    for (int i = 0; i < totalUsuarios; i++) {
        cout << i + 1 << ". " << nombresUsuarios[i]
             << " - " << perfilesUsuarios[i] << endl;
    }
}

// El Dueno crea, modifica perfiles, restablece claves y elimina cuentas
void administrarUsuarios() {
    if (perfilActivo != "Dueno") {
        cout << "Acceso denegado." << endl;
        return;
    }
    int opcion;
    do {
        cout << "\n========= ADMINISTRAR USUARIOS =========" << endl;
        cout << "1. Listar usuarios" << endl;
        cout << "2. Crear usuario" << endl;
        cout << "3. Cambiar clave de usuario" << endl;
        cout << "4. Cambiar perfil (Dueno / Vendedor)" << endl;
        cout << "5. Eliminar usuario" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Opcion: ", 0, 5);
        if (opcion == 0) break;
        if (opcion == 1) { listarUsuarios(); continue; }

        if (opcion == 2) {
            if (totalUsuarios >= MAX_USUARIOS) {
                cout << "Limite de usuarios alcanzado." << endl;
                continue;
            }
            string nombre = leerTexto("Nuevo usuario: ", 15);
            if (buscarUsuario(nombre) != -1) {
                cout << "Ese nombre de usuario ya existe." << endl;
                continue;
            }
            string clave = leerTexto("Clave del nuevo usuario: ", 50);
            int tipo = leerEntero("Perfil (1 Dueno, 2 Vendedor): ", 1, 2);
            nombresUsuarios[totalUsuarios] = nombre;
            clavesUsuarios[totalUsuarios] = clave;
            perfilesUsuarios[totalUsuarios] = (tipo == 1 ? "Dueno" : "Vendedor");
            totalUsuarios++;
            if (guardarUsuarios()) {
                cout << "Usuario creado." << endl;
                registrarAccion("Creo usuario " + nombre);
            }
            continue;
        }

        listarUsuarios();
        int indice = leerEntero("Numero de usuario (0 para cancelar): ", 0, totalUsuarios);
        if (indice == 0) continue;
        indice--;

        if (opcion == 3) {
            string clave = leerTexto("Nueva clave: ", 50);
            clavesUsuarios[indice] = clave;
            if (guardarUsuarios()) {
                cout << "Clave actualizada." << endl;
                registrarAccion("Restablecio clave de " + nombresUsuarios[indice]);
            }
        }
        if (opcion == 4) {
            if (nombresUsuarios[indice] == usuarioActivo) {
                cout << "No puede cambiar su propio perfil mientras esta conectado." << endl;
                continue;
            }
            int tipo = leerEntero("Nuevo perfil (1 Dueno, 2 Vendedor): ", 1, 2);
            if (tipo == 2 && perfilesUsuarios[indice] == "Dueno" && contarDuenos() == 1) {
                cout << "Debe permanecer al menos un Dueno." << endl;
                continue;
            }
            perfilesUsuarios[indice] = (tipo == 1 ? "Dueno" : "Vendedor");
            if (guardarUsuarios()) {
                cout << "Perfil actualizado." << endl;
                registrarAccion("Cambio perfil de " + nombresUsuarios[indice]);
            }
        }
        if (opcion == 5) {
            if (nombresUsuarios[indice] == usuarioActivo) {
                cout << "No puede eliminar la cuenta conectada." << endl;
                continue;
            }
            if (perfilesUsuarios[indice] == "Dueno" && contarDuenos() == 1) {
                cout << "No puede borrar el ultimo Dueno." << endl;
                continue;
            }
            string nombre = nombresUsuarios[indice];
            for (int i = indice; i < totalUsuarios - 1; i++) {
                nombresUsuarios[i] = nombresUsuarios[i + 1];
                clavesUsuarios[i] = clavesUsuarios[i + 1];
                perfilesUsuarios[i] = perfilesUsuarios[i + 1];
            }
            totalUsuarios--;
            if (guardarUsuarios()) {
                cout << "Usuario eliminado." << endl;
                registrarAccion("Elimino usuario " + nombre);
            }
        }
    } while (opcion != 0);
}

// Cada usuario puede cambiar SU PROPIA clave dando la anterior
void cambiarMiClave() {
    int indice = buscarUsuario(usuarioActivo);
    if (indice == -1) return;
    string anterior = leerTexto("Clave actual: ", 50);
    if (anterior != clavesUsuarios[indice]) {
        cout << "Clave actual incorrecta." << endl;
        return;
    }
    string nueva = leerTexto("Clave nueva: ", 50);
    string confirmacion = leerTexto("Repetir clave nueva: ", 50);
    if (nueva != confirmacion) {
        cout << "Las claves nuevas no coinciden." << endl;
        return;
    }
    clavesUsuarios[indice] = nueva;
    if (guardarUsuarios()) {
        cout << "Clave cambiada correctamente." << endl;
        registrarAccion("Cambio su propia clave");
    }
}

// Mostrar todas las filas de ventas.txt. Solo Dueno.
void consultarVentas() {
    if (perfilActivo != "Dueno") { cout << "Acceso denegado." << endl; return; }
    fstream archivo("ventas.txt", ios::in);
    if (!archivo.is_open()) { cout << "Todavia no hay ventas." << endl; return; }
    string linea;
    cout << "\n================ HISTORIAL DE VENTAS ================" << endl;
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}

// Buscar una venta por su numero de recibo en ventas.txt
void buscarVenta() {
    if (perfilActivo != "Dueno") { cout << "Acceso denegado." << endl; return; }
    int buscado = leerEntero("Numero de recibo a buscar: ", 1, 100000000);
    fstream archivo("ventas.txt", ios::in);
    if (!archivo.is_open()) { cout << "Todavia no hay ventas." << endl; return; }
    string linea;
    getline(archivo, linea);
    getline(archivo, linea);
    int numero;
    bool encontrado = false;
    while (archivo >> numero) {
        getline(archivo, linea);
        if (numero == buscado) {
            cout << "Recibo: " << numero << " " << linea << endl;
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "No existe ese numero de recibo." << endl;
    archivo.close();
}

// Contar ventas y sumar la ultima columna (total con ITBIS)
void reporteVentas() {
    if (perfilActivo != "Dueno") { cout << "Acceso denegado." << endl; return; }
    fstream archivo("ventas.txt", ios::in);
    if (!archivo.is_open()) { cout << "Todavia no hay ventas." << endl; return; }
    string linea;
    getline(archivo, linea);
    getline(archivo, linea);
    int numero, cantidad = 0;
    double suma = 0;
    while (archivo >> numero) {
        getline(archivo, linea);
        // El total monetario se encuentra al final de cada fila
        size_t posicion = linea.find_last_of(' ');
        string ultimoDato = linea.substr(posicion + 1);
        suma += atof(ultimoDato.c_str());
        cantidad++;
    }
    archivo.close();
    cout << "\n===== REPORTE DE VENTAS =====" << endl;
    cout << "Numero de ventas: " << cantidad << endl;
    cout << "Total recaudado con ITBIS: RD$ "
         << fixed << setprecision(2) << suma << endl;
}

// Leer el archivo de clientes que se ha ido llenando con ios::app
void consultarClientes() {
    if (perfilActivo != "Dueno") { cout << "Acceso denegado." << endl; return; }
    fstream archivo("cliente.txt", ios::in);
    if (!archivo.is_open()) { cout << "Todavia no hay clientes." << endl; return; }
    string linea;
    cout << "\n===== CLIENTES REGISTRADOS =====" << endl;
    while (getline(archivo, linea)) cout << linea << endl;
    archivo.close();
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

// NUEVO: guardar cada producto comprado con su recibo, cantidad y precio unitario.
bool guardarDetalleVenta(int numeroRecibo, int cantidades[]) {
    fstream archivo("detalle_ventas.txt", ios::app);
    if (!archivo.is_open()) {
        cout << "No se pudo abrir detalle_ventas.txt" << endl;
        return false;
    }
    for (int i = 0; i < totalProductos; i++) {
        if (cantidades[i] > 0) {
            archivo << numeroRecibo << endl;
            archivo << nombresPerfumes[i] << endl;
            archivo << cantidades[i] << endl;
            archivo << fixed << setprecision(2) << preciosPerfumes[i] << endl;
            archivo << endl;
        }
    }
    bool correcto = archivo.good();
    archivo.close();
    return correcto;
}

// NUEVO: el Dueno registra una devolucion sin borrar la venta original.
void registrarDevolucion() {
    if (perfilActivo != "Dueno") {
        cout << "Acceso denegado. Solo el Dueno puede registrar devoluciones." << endl;
        return;
    }
    int numeroRecibo = leerEntero("Numero de recibo a devolver: ", 1, 1000000);
    int vendidos[MAX_PRODUCTOS] = {0};
    int devueltos[MAX_PRODUCTOS] = {0};
    double precioVenta[MAX_PRODUCTOS] = {0};
    // Buscar los productos que realmente contenia el recibo.
    fstream detalle("detalle_ventas.txt", ios::in);
    if (!detalle.is_open()) {
        cout << "No existe detalle_ventas.txt. Primero registra una venta." << endl;
        return;
    }
    int numero, cantidad;
    string nombre, separador;
    double precio;
    while (detalle >> numero) {
        detalle.ignore(1000, '\n');
        if (!getline(detalle, nombre)) break;
        if (!(detalle >> cantidad)) break;
        detalle.ignore(1000, '\n');
        if (!(detalle >> precio)) break;
        detalle.ignore(1000, '\n');
        getline(detalle, separador);
        if (numero == numeroRecibo) {
            for (int i = 0; i < totalProductos; i++) {
                if (nombresPerfumes[i] == nombre) {
                    vendidos[i] += cantidad;
                    precioVenta[i] = precio;
                }
            }
        }
    }
    detalle.close();
    // Revisar devoluciones anteriores de este mismo recibo y producto.
    fstream historial("devoluciones.txt", ios::in);
    if (historial.is_open()) {
        double importe;
        while (historial >> numero) {
            historial.ignore(1000, '\n');
            if (!getline(historial, nombre)) break;
            if (!(historial >> cantidad)) break;
            historial.ignore(1000, '\n');
            if (!(historial >> importe)) break;
            historial.ignore(1000, '\n');
            getline(historial, separador);
            if (numero == numeroRecibo) {
                for (int i = 0; i < totalProductos; i++) {
                    if (nombresPerfumes[i] == nombre) devueltos[i] += cantidad;
                }
            }
        }
        historial.close();
    }
    bool hayPendientes = false;
    cout << "\nARTICULOS QUE TODAVIA PUEDEN DEVOLVERSE:" << endl;
    for (int i = 0; i < totalProductos; i++) {
        int pendiente = vendidos[i] - devueltos[i];
        if (pendiente > 0) {
            cout << i + 1 << ". " << nombresPerfumes[i]
                 << " | Pendiente: " << pendiente << endl;
            hayPendientes = true;
        }
    }
    if (!hayPendientes) {
        cout << "Recibo no encontrado, sin detalles, o ya devuelto completamente." << endl;
        return;
    }
    int producto = leerEntero("Numero del producto a devolver (0 cancela): ", 0, totalProductos);
    if (producto == 0) return;
    int indice = producto - 1;
    int pendiente = vendidos[indice] - devueltos[indice];
    if (pendiente <= 0) {
        cout << "Ese producto no tiene unidades pendientes en el recibo." << endl;
        return;
    }
    int devolver = leerEntero("Cantidad a devolver: ", 1, pendiente);
    double reembolso = devolver * precioVenta[indice] * 1.18;
    cout << fixed << setprecision(2) << "Reembolso con ITBIS: RD$ " << reembolso << endl;
    // Primero guardar stock; si falla, restaurar la cantidad anterior.
    existencias[indice] += devolver;
    if (!guardarInventario()) {
        existencias[indice] -= devolver;
        cout << "Error al actualizar el inventario." << endl;
        return;
    }
    fstream archivo("devoluciones.txt", ios::app);
    if (!archivo.is_open()) {
        existencias[indice] -= devolver;
        guardarInventario();
        cout << "Error al abrir devoluciones.txt; operacion cancelada." << endl;
        return;
    }
    archivo << numeroRecibo << endl << nombresPerfumes[indice] << endl
            << devolver << endl << fixed << setprecision(2) << reembolso
            << endl << endl;
    bool correcto = archivo.good();
    archivo.close();
    if (!correcto) {
        cout << "AVISO: error de escritura. Revise devoluciones.txt e inventario.txt." << endl;
        return;
    }
    cout << "Devolucion registrada. Existencias actualizadas." << endl;
    cout << "La venta original permanece en ventas.txt." << endl;
}
