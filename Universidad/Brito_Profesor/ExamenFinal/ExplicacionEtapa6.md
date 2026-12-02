# **Accesorios Mashiaj — Etapa 6: Registro de ventas y numeración de recibos**

¡Vamos con la etapa 6! Esta es una ampliación importante porque ahora podremos identificar **quién realizó cada venta, cuándo se hizo, cuánto se cobró y qué número de recibo le corresponde**.

Partí de nuestra etapa 5 corregida y conservé el sistema de compras, los cinco perfumes, el ITBIS del 18 %, los datos de los clientes y el formato de las facturas.

## **1. Qué incorporamos**

| Funcionalidad         | Comportamiento                                        |
| --------------------- | ----------------------------------------------------- |
| `ventas.txt`          | Guarda todas las ventas, una debajo de otra           |
| Número de recibo      | Consecutivo: 1, 2, 3, 4…                              |
| Control de numeración | Consulta `ventas.txt` para encontrar el último número |
| Perfiles de usuario   | Dueño y vendedor, con distintos nombres de usuario    |
| Facturas              | Muestran número, fecha, usuario y perfil              |
| Fecha                 | Se obtiene automáticamente del equipo                 |
| Historial             | No se borran las ventas anteriores                    |

Una decisión importante: **mantendremos exactamente cinco columnas en&#x20;**`ventas.txt`. Para mostrar también el perfil, la columna Usuario contendrá algo como `Cristian (Dueno)` o `Eddy (Vendedor)`.

### **Así quedará&#x20;**`ventas.txt`

```cpp
Recibo      Usuario (perfil)           Nombre del cliente            Fecha         Total con ITBIS
------------------------------------------------------------------------------------------
1           Cristian (Vendedor)        Randy                         02/12/2026    18762.00
2           Maria (Dueno)              Ana Lopez                     02/12/2026     5900.00
```

Ejemplo con dos ventas de prueba. Los datos y totales dependerán de las compras realizadas.

También mantendremos compatibles los usuarios que ya guardaste en `usuarios.txt`, de manera que no tengas que borrar ese archivo ni empezar de cero.

## **2. Descarga los archivos de la etapa 6**

**Descargar Etapa 6 completa**

Código principal, registro de usuarios, menú e instrucciones

AccMashEtapa6.cpp

GuardarUsuario.cpp

menu.txt

El programa principal tiene el código completo de todas las etapas anteriores, más las funciones nuevas. No necesitas unir fragmentos manualmente.

La carpeta de trabajo quedará así:

```cpp
AccesoriosMashiaj/
├── AccMashEtapa6.cpp
├── GuardarUsuario.cpp
├── usuarios.txt
├── menu.txt
├── ventas.txt
├── cliente.txt
└── recibo.txt
```

**No borres tus archivos actuales.** `ventas.txt` se creará automáticamente cuando registres la primera venta.

## **3. Programa completo para crear usuarios con perfiles**

Este reemplaza el anterior `GuardarUsuario.cpp`. Mantiene `ios::app`, pero agrega una opción para indicar si el usuario es dueño o vendedor.

```cpp

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Prototipo de la funcion
void guardarUsuario(string Usuario, string Clave, string Perfil);

int main() {

    string Usuario;
    string Clave;
    string Perfil;
    int opcion;

    cout << "\nIntroduzca su Usuario: ";
    getline(cin, Usuario);

    cout << "Introduzca su Clave: ";
    getline(cin, Clave);

    cout << "\nSeleccione el perfil del usuario:" << endl;
    cout << "1. Dueno" << endl;
    cout << "2. Vendedor" << endl;
    cout << "Opcion: ";
    cin >> opcion;

    while (opcion < 1 || opcion > 2) {
        cout << "Opcion invalida. Introduzca 1 o 2: ";
        cin >> opcion;
    }

    if (opcion == 1) {
        Perfil = "Dueno";
    } else {
        Perfil = "Vendedor";
    }

    guardarUsuario(Usuario, Clave, Perfil);

    return 0;
}

// Funcion para guardar usuarios con su perfil
void guardarUsuario(string Usuario, string Clave, string Perfil) {

    fstream archivo("usuarios.txt", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo usuarios.txt" << endl;
        return;
    }

    archivo << Usuario << endl;
    archivo << Clave << endl;
    archivo << Perfil << endl << endl;

    archivo.close();

    cout << "\nUsuario y perfil guardados en usuarios.txt" << endl;
}

```

### **Cómo será ahora&#x20;**`usuarios.txt`

```cpp
Cristian
1234
Dueno

Eddy
5678
Vendedor

Maria
9999
Vendedor
```

Cada usuario tiene tres líneas de información y una línea vacía para separar los registros.

Los usuarios antiguos que guardaste con dos líneas seguirán funcionando y tendrán el perfil `Vendedor` por defecto.

Para asignarle el perfil `Dueno` a un usuario antiguo, puedes insertar manualmente `Dueno` como tercera línea, antes de la línea vacía. No crees otro registro con el mismo nombre.

## **4. Código principal —&#x20;**`AccMashEtapa6.cpp`

Este es el código completo que debes usar. Está también en el archivo descargable.

```cpp

/*
Universidad Autónoma de Santo Domingo UASD
Centro UASD San Pedro, Escuela de informatica 5100-29
Introduccion a la Programacion
Cristian Rosario
Matricula: 100806653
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
    mostrarFactura(cantidades, nombreCliente, telefonoCliente,
                   numeroRecibo, fecha);

    // Guardar los datos del cliente
    guardarCliente(nombreCliente, telefonoCliente);

    // Guardar la factura en el archivo recibo.txt
    guardarRecibo(cantidades, nombreCliente, telefonoCliente,
                  numeroRecibo, fecha);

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
bool guardarVenta(int numeroRecibo, string nombreCliente,
                  string fecha, double totalVenta) {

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

        archivo << "------------------------------------------------------------------------------------------"
                << endl;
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

    cout << "\nVenta No. " << numeroRecibo
         << " registrada en ventas.txt" << endl;

    return true;
}

// Funcion que genera la factura
void mostrarFactura(int cantidades[], string nombreCliente,
                    string telefonoCliente, int numeroRecibo, string fecha) {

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
void guardarRecibo(int cantidades[], string nombreCliente,
                   string telefonoCliente, int numeroRecibo, string fecha) {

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

```

## **5. Explicación completa de lo nuevo**

### **A. Los perfiles de usuario**

Agregamos estas dos variables:

```cpp
string usuarioActivo;
string perfilActivo;
```

Su función es conservar los datos de la persona que inició sesión.

Dentro de `validarUsuario()`, cuando el usuario y la contraseña coinciden, hacemos lo siguiente:

```cpp
usuarioActivo = usuarioGuardado;
perfilActivo = perfilGuardado;
```

De esa manera, el programa recuerda quién está atendiendo la venta.

Cuando se muestre el menú, aparecerá:

```cpp
===============================================================
                       ACCESORIOS MASHIAJ
                     Tu perfumeria preferida
===============================================================
Usuario: Cristian
Perfil: Dueno
```

Estos perfiles sirven, por ahora, para **identificar al responsable de cada operación**. No hemos agregado permisos diferentes para dueños y vendedores, porque el profesor no lo ha solicitado.

### **B. La función&#x20;**`obtenerFecha()`

```cpp
string obtenerFecha() {

    time_t ahora = time(0);
    tm *fechaActual = localtime(&ahora);
    char fecha[11];

    strftime(fecha, 11, "%d/%m/%Y", fechaActual);

    return fecha;
}
```

Esta función utiliza la biblioteca `<ctime>`.

- `time(0)` obtiene el momento actual.
- `localtime()` convierte esa información a la fecha local configurada en la computadora.
- `strftime()` coloca la fecha en el formato día/mes/año.
- `return fecha` devuelve el resultado al programa.

Por ejemplo, el 2 de diciembre de 2026 devolvería `02/12/2026`.

No tienes que escribir la fecha manualmente en cada venta.

### **C. La función&#x20;**`obtenerNumeroRecibo()`

Esta es una de las partes más importantes de la etapa 6.

```cpp
int obtenerNumeroRecibo() {

    fstream archivo("ventas.txt", ios::in);

    int ultimoRecibo = 0;
    int numero;
    string linea;

    if (archivo.is_open()) {

        getline(archivo, linea);
        getline(archivo, linea);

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
```

**¿Qué hace?**

Primero abre `ventas.txt` para lectura.

Las primeras dos líneas contienen los nombres de las columnas y una línea separadora. Por eso utilizamos dos `getline()` para saltarlas.

Después, el ciclo:

```cpp
while (archivo >> numero)
```

Lee el número que aparece al principio de cada venta.

La instrucción:

```cpp
getline(archivo, linea);
```

Descarta el resto de esa fila y nos deja preparados para leer el siguiente número.

Finalmente:

```cpp
if (numero > ultimoRecibo) {
    ultimoRecibo = numero;
}
```

Guarda el número más alto encontrado.

Supongamos que tenemos los recibos 1, 2, 3 y 4. La función devuelve `5`, porque hace:

```cpp
return ultimoRecibo + 1;
```

Si `ventas.txt` todavía no existe, `ultimoRecibo` se mantiene en cero y el primer recibo será el número 1.

**Ventaja:** no necesitamos crear otro archivo para guardar un contador. El propio historial de ventas sirve para determinar el siguiente número.

### **D. La función&#x20;**`calcularTotalVenta()`

```cpp
double calcularTotalVenta(int cantidades[]) {

    double subtotal = 0;

    for (int i = 0; i < totalProductos; i++) {
        subtotal += cantidades[i] * obtenerPrecio(i + 1);
    }

    return subtotal + calcularITBIS(subtotal);
}
```

Esta función recorre las cantidades compradas y multiplica cada cantidad por su precio.

Después llama a nuestra función original `calcularITBIS()`.

Por ejemplo, si un cliente compra un perfume de RD$5,000:

| Concepto         | Valor       |
| ---------------- | ----------- |
| Subtotal         | RD$5,000.00 |
| ITBIS 18 %       | RD$900.00   |
| Total registrado | RD$5,900.00 |

El valor que almacenamos en `ventas.txt` es **RD$5,900.00**, porque el profesor pidió que incluya el ITBIS.

### **E. La función&#x20;**`guardarVenta()`

Esta función es responsable de escribir una nueva fila en `ventas.txt`.

La instrucción fundamental es:

```cpp
fstream archivo("ventas.txt", ios::app);
```

Recuerda la diferencia:

| Modo       | Función                                             |
| ---------- | --------------------------------------------------- |
| `ios::in`  | Leer un archivo                                     |
| `ios::out` | Escribir reemplazando el contenido anterior         |
| `ios::app` | Agregar información al final sin borrar la anterior |

Como queremos conservar todas las ventas, utilizamos `ios::app`.

También verificamos si el archivo está vacío para escribir los nombres de las columnas solamente una vez.

Y usamos `setw()` para organizar la información:

```cpp
archivo << left
        << setw(12) << numeroRecibo
        << setw(27) << usuarioPerfil
        << setw(30) << nombreCliente
        << setw(14) << fecha
        << fixed << setprecision(2) << totalVenta << endl;
```

Es la misma técnica de formato que ya utilizamos en las facturas.

### **F. El número de recibo en ambas facturas**

Antes teníamos:

```cpp
mostrarFactura(cantidades, nombreCliente, telefonoCliente);
```

Ahora llamamos:

```cpp
mostrarFactura(cantidades, nombreCliente, telefonoCliente,
               numeroRecibo, fecha);
```

Y hacemos el mismo cambio en `guardarRecibo()`.

Esto garantiza que la factura impresa y la guardada tengan el **mismo número de recibo y la misma fecha**.

Además, ambas funciones pueden utilizar `usuarioActivo` y `perfilActivo` para identificar al vendedor.

## **6. Ejemplo de factura con los nuevos datos**

Así aparecerá en pantalla y en `recibo.txt`:

```cpp
========================================================================
                       ACCESORIOS MASHIAJ
                         FACTURA DE COMPRA
========================================================================
Numero de recibo: 2
Fecha: 02/12/2026
Usuario: Maria
Perfil: Dueno
Nombre del cliente: Ana Lopez
Numero de telefono: 8091234567

Perfume                               Cantidad      Precio       Importe
------------------------------------------------------------------------
One Million 3.4 oz                           1     5000.00       5000.00
------------------------------------------------------------------------
Total de unidades: 1
Subtotal: RD$ 5000.00
ITBIS (18%): RD$ 900.00
------------------------------------------------------------------------
TOTAL GENERAL: RD$ 5900.00
========================================================================
Gracias por comprar en Accesorios Mashiaj.
```

La diferencia principal es que ahora podemos relacionar la factura con una fila del historial de ventas mediante su número.

`recibo.txt` seguirá guardando solamente la última factura, como en la etapa anterior. **El historial completo de ventas estará en&#x20;**`ventas.txt`**.** Si más adelante el profesor pide conservar todas las facturas detalladas, eso sería otra modificación.

## **7. Cómo probarlo en Windows**

Primero, haz una copia de seguridad de tu carpeta actual, especialmente de `usuarios.txt`, `cliente.txt` y `recibo.txt`.

Compila los dos programas:

```cpp
g++ -std=c++17 AccMashEtapa6.cpp -o AccMashEtapa6.exe
g++ -std=c++17 GuardarUsuario.cpp -o GuardarUsuario.exe
```

Para registrar un vendedor nuevo:

```cpp
./GuardarUsuario.exe
```

Ejemplo:

```cpp
Introduzca su Usuario: Eddy
Introduzca su Clave: 5678

Seleccione el perfil del usuario:
1. Dueno
2. Vendedor
Opcion: 2

Usuario y perfil guardados en usuarios.txt
```

Si `Eddy` ya existe en tu archivo, utiliza un nombre diferente para evitar duplicados.

Ahora ejecuta:

```cpp
./AccMashEtapa6.exe
```

Registra dos compras diferentes, cerrando y volviendo a ejecutar el programa entre ellas.

Luego abre `ventas.txt` y comprueba que aparecen las filas correspondientes a los recibos 1 y 2, sin borrar ninguna.

### **Pruebas que realicé**

Compilé ambos programas con C++17 y comprobé estos casos:

Usuario antiguo de dos líneas: pudo iniciar sesión como Vendedor

Usuario con perfil Dueno: apareció correctamente en la factura

Dos compras consecutivas: recibos 1 y 2

ventas.txt: conservó las dos filas y los totales con ITBIS

cliente.txt: conservó los dos clientes

Contraseña incorrecta: acceso denegado

Finalizar sin productos: no generó una venta

Las pruebas son de funcionamiento básico para el ejercicio universitario. Para un sistema comercial real harían falta controles adicionales, especialmente protección de contraseñas, prevención de registros duplicados y recuperación ante fallos de escritura.

## **8. Lo que conservamos y lo que cambió**

Conservamos los cinco perfumes y sus precios, el menú leído desde `menu.txt`, las compras múltiples, el ITBIS, los cálculos y el formato de facturación. `cliente.txt` sigue agregando registros mediante `ios::app`.

Agregamos las funciones `obtenerFecha()`, `obtenerNumeroRecibo()`, `calcularTotalVenta()` y `guardarVenta()`. También ampliamos `validarUsuario()`, `mostrarFactura()` y `guardarRecibo()` para manejar los nuevos datos.

Hay una pequeña validación adicional: si el usuario selecciona `0` sin comprar ningún producto, el programa termina sin asignar número de recibo. Así evitamos registrar una venta de RD$0.

**Importante para conservar la numeración:** no borres ni reemplaces `ventas.txt` después de comenzar a registrar ventas. Ese archivo es el que utiliza el programa para descubrir cuál fue el último recibo.

Con esto tenemos la **etapa 6 de Accesorios Mashiaj**, con usuarios identificados por perfil, facturas numeradas automáticamente y un historial acumulado de ventas. Todo sigue basado en funciones, arreglos, ciclos, condiciones y archivos de texto, al nivel de Introducción a la Programación.