# Accesorios Mashiaj — Etapa 5: Control de acceso y menú desde archivos

¡Perfecto! Ya tenemos la nueva versión del proyecto, partiendo exactamente del código que me acabas de enviar.

Conservé las compras, los cálculos, el ITBIS, las facturas, los datos del cliente, los comentarios y el diseño de la tabla. Solo modifiqué lo necesario para incorporar las dos funcionalidades que pidió el profesor Brito.

Además, compilé el programa y probé el acceso correcto e incorrecto, las compras y la lectura del menú desde el archivo.

Descargar Etapa 5 completa

Incluye los dos programas C++ y menu.txt

AccMash.cpp

GuardarUsuario.cpp

menu.txt

## 1. Cómo queda organizado el proyecto

```
AccesoriosMashiaj/
│
├── AccMash.cpp
├── GuardarUsuario.cpp
├── usuarios.txt
├── menu.txt
├── cliente.txt
└── recibo.txt
```

`usuarios.txt` lo crea tu programa `GuardarUsuario.cpp`. Los archivos `cliente.txt` y `recibo.txt` se generan cuando terminas una compra.

## 2. El nuevo archivo `menu.txt`

Los cinco perfumes y sus precios ahora se encuentran aquí, no escritos directamente dentro de las funciones de C++.

```
One Million 3.4 oz
5000
Armani Acqua di Gio 3.4 oz
7500
Dolce Gabbana Light Blue 4.2 oz
4200
Nautica Voyage 3.4 oz
2500
Valentino Born in Roma 3.4 oz
6500
```

Cada producto ocupa dos líneas: la primera contiene el nombre y la segunda contiene su precio.

Así podemos leer el nombre utilizando `getline()` y el precio utilizando `>>`.

Más adelante podrás editar, agregar o quitar perfumes desde ese archivo. Preparé el programa para reconocer automáticamente cuántos contiene, con una capacidad máxima de 20 productos, sin utilizar vectores.

## 3. Programa para registrar usuarios — `GuardarUsuario.cpp`

Es prácticamente el mismo que ya creamos y probamos en tu Mac. La diferencia principal es que ahora guarda en `usuarios.txt`.

```

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Prototipo de la funcion
void guardarUsuario(string Usuario, string Clave);

int main() {

    string Usuario;
    string Clave;

    cout << "\nIntroduzca su Usuario: ";
    getline(cin, Usuario);

    cout << "Introduzca su Clave: ";
    getline(cin, Clave);

    guardarUsuario(Usuario, Clave);

    return 0;
}

// Funcion para guardar usuarios
void guardarUsuario(string Usuario, string Clave) {

    fstream archivo("usuarios.txt", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo usuarios.txt" << endl;
        return;
    }

    archivo << Usuario << endl;
    archivo << Clave << endl << endl;

    archivo.close();
}

```

La instrucción fundamental es:

```
fstream archivo("usuarios.txt", ios::app);
```

Utilizamos `ios::app` porque queremos conservar los usuarios anteriores y agregar los nuevos al final.

El archivo tendrá este formato:

```
admin
1234

vendedor
5678
```

Esos son datos de prueba. Recuerda que este almacenamiento de contraseñas en texto plano es solo para el ejercicio universitario; no lo utilices para una aplicación real ni subas contraseñas auténticas a GitHub.

# 4. Código completo principal — `AccMash.cpp`

Aquí tienes la versión actualizada. También la tienes disponible para descargar en el enlace anterior.

```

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
using namespace std;

// Arreglos para guardar los productos leidos del archivo menu.txt
const int MAX_PRODUCTOS = 20;
string nombresPerfumes[MAX_PRODUCTOS];
double preciosPerfumes[MAX_PRODUCTOS];
int totalProductos = 0;

// Prototipos de las funciones
bool validarUsuario();
bool cargarMenu();
void mostrarNegocio();
void mostrarMenu();
string obtenerPerfume(int opcion);
double obtenerPrecio(int opcion);
double calcularITBIS(double subtotal);
void mostrarFactura(int cantidades[]);
void guardarRecibo(int cantidades[], string nombreCliente, string telefonoCliente);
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

    // Leer los productos del archivo menu.txt
    if (!cargarMenu()) {
        return 0;
    }

    mostrarNegocio();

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

    // Solicitar los datos del cliente
    cin.ignore(1000, '\n');

    cout << "\nIntroduzca el nombre del cliente: ";
    getline(cin, nombreCliente);

    cout << "Introduzca el numero de telefono: ";
    getline(cin, telefonoCliente);

    // Mostrar factura al finalizar
    mostrarFactura(cantidades);

    // Guardar los datos del cliente
    guardarCliente(nombreCliente, telefonoCliente);

    // Guardar la factura en el archivo recibo.txt
    guardarRecibo(cantidades, nombreCliente, telefonoCliente);

    return 0;
}

// Funcion que valida el usuario y la clave guardados en usuarios.txt
bool validarUsuario() {

    string Usuario;
    string Clave;
    string usuarioGuardado;
    string claveGuardada;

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

    // Leer cada usuario y su clave del archivo
    while (getline(archivo, usuarioGuardado)) {

        // Ignorar las lineas vacias entre registros
        if (usuarioGuardado != "") {

            if (!getline(archivo, claveGuardada)) {
                break;
            }

            // Comprobar que el usuario y su clave coincidan
            if (Usuario == usuarioGuardado &&
                Clave == claveGuardada) {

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

        if (nombresPerfumes[totalProductos] == "" ||
            !(archivo >> preciosPerfumes[totalProductos]) ||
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

        if (getline(archivo, extra)) {

            cout << "Error: menu.txt permite un maximo de "
                 << MAX_PRODUCTOS << " productos." << endl;

            archivo.close();

            return false;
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

// Funcion que genera la factura
void mostrarFactura(int cantidades[]) {

    double subtotal = 0;
    double itbis;
    double totalGeneral;
    double importe;

    int totalUnidades = 0;

    cout << "\n\n========================================================================" << endl;
    cout << "                       ACCESORIOS MASHIAJ" << endl;
    cout << "                         FACTURA DE COMPRA" << endl;
    cout << "========================================================================" << endl;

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
void guardarRecibo(int cantidades[], string nombreCliente, string telefonoCliente) {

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

    archivo << "========================================================================" << endl;

    archivo << "Gracias por comprar en Accesorios Mashiaj." << endl;

    // Cerrar el archivo
    archivo.close();

    cout << "\nFactura guardada en recibo.txt" << endl;
}

// Funcion que guarda los datos del cliente
void guardarCliente(string nombreCliente, string telefonoCliente) {

    // Abrir el archivo cliente.txt en modo salida
    fstream archivo("cliente.txt", ios::out);

    // Validar que el archivo se haya abierto
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo cliente.txt" << endl;
        return;
    }

    // Escribir los datos del cliente
    archivo << "DATOS DEL CLIENTE" << endl;
    archivo << "Nombre: " << nombreCliente << endl;
    archivo << "Telefono: " << telefonoCliente << endl;

    // Cerrar el archivo
    archivo.close();

    cout << "\nDatos del cliente guardados en cliente.txt" << endl;
}

```

# 5. Explicación de las nuevas funciones

## A. `validarUsuario()` — Control de acceso

```
bool validarUsuario();
```

La función es de tipo `bool` porque necesita devolver uno de dos resultados:

- `true`: usuario y contraseña correctos.
- `false`: acceso denegado.

La primera instrucción de `main()` que controla el acceso es:

```
if (!validarUsuario()) {
    return 0;
}
```

### ¿Qué significa?

Primero se llama a `validarUsuario()`.

Esta función abre:

```
fstream archivo("usuarios.txt", ios::in);
```

Después utiliza un ciclo:

```
while (getline(archivo, usuarioGuardado))
```

Para recorrer los usuarios registrados.

Como nuestro programa de registro guarda una línea con el usuario, otra con la contraseña y una línea vacía, comprobamos que la línea del usuario no esté vacía:

```
if (usuarioGuardado != "")
```

Después leemos su contraseña:

```
getline(archivo, claveGuardada);
```

Y hacemos la comparación:

```
if (Usuario == usuarioGuardado &&
    Clave == claveGuardada)
```

Este `&&` es fundamental. Significa que las dos condiciones deben cumplirse: el usuario y su contraseña deben coincidir con el mismo registro.

Si la función devuelve `false`, el operador `!` hace que la condición de `main()` sea verdadera y el programa termina sin mostrar la perfumería.

Si devuelve `true`, el programa continúa normalmente.

## B. `cargarMenu()` — Leer los perfumes desde el archivo

Esta es la segunda función nueva:

```
bool cargarMenu();
```

Su trabajo es abrir `menu.txt`, leer los nombres y precios y guardarlos en arreglos.

Agregamos estas variables:

```
const int MAX_PRODUCTOS = 20;

string nombresPerfumes[MAX_PRODUCTOS];
double preciosPerfumes[MAX_PRODUCTOS];

int totalProductos = 0;
```

Las declaramos fuera de las funciones porque `cargarMenu()`, `mostrarMenu()`, `obtenerPerfume()` y `obtenerPrecio()` necesitan compartir esos datos. Son variables globales sencillas, que ya podemos manejar con los conocimientos de arreglos y funciones.

| Variable            | Responsabilidad                         |
| ------------------- | --------------------------------------- |
| `MAX_PRODUCTOS`     | Capacidad máxima de los arreglos        |
| `nombresPerfumes[]` | Almacenar los nombres leídos            |
| `preciosPerfumes[]` | Almacenar los precios leídos            |
| `totalProductos`    | Contar los productos realmente cargados |

La lectura se realiza mediante:

```
getline(archivo, nombresPerfumes[totalProductos]);
```

Para obtener el nombre completo, incluidos sus espacios.

Después:

```
archivo >> preciosPerfumes[totalProductos];
```

Para obtener el precio.

Y:

```
archivo.ignore(1000, '\n');
```

Para descartar el salto de línea restante antes de leer el nombre del siguiente perfume.

Finalmente:

```
totalProductos++;
```

Aumenta el número de productos registrados.

### ¿Por qué ya no necesitamos el `switch` de los perfumes?

Antes teníamos algo como:

```
case 1:
    return "One Million 3.4 oz";
```

Eso significaba que el nombre estaba escrito directamente dentro del programa.

Ahora utilizamos:

```
return nombresPerfumes[opcion - 1];
```

Y para los precios:

```
return preciosPerfumes[opcion - 1];
```

Las funciones `obtenerPerfume()` y `obtenerPrecio()` siguen existiendo, pero ahora consultan los arreglos que cargamos desde el archivo.

Esto también garantiza que los importes y la factura utilicen los mismos precios que aparecen en el menú.

# 6. ¿Qué se modificó en el código anterior?

| Parte del proyecto                   | Cambio                           |
| ------------------------------------ | -------------------------------- |
| Nombre y presentación del negocio    | Ninguno                          |
| Diseño del menú con `setw()` y `\\|` | Conservado                       |
| Productos y precios                  | Se leen desde `menu.txt`         |
| `obtenerPerfume()`                   | Ahora consulta el arreglo        |
| `obtenerPrecio()`                    | Ahora consulta el arreglo        |
| Cantidades                           | Se almacenan igual, con `+=`     |
| `do-while` de compras                | Conservado                       |
| ITBIS del 18 %                       | Sin cambios                      |
| Factura                              | Conserva su formato y cálculos   |
| `cliente.txt`                        | Sin cambios                      |
| `recibo.txt`                         | Sigue utilizando `ios::out`      |
| Control de acceso                    | Nueva función `validarUsuario()` |

También reemplazamos los límites fijos de cinco productos por `totalProductos`, para que agregar o quitar un perfume desde `menu.txt` no deje opciones incorrectas en el programa.

# 7. Cómo compilarlo y probarlo en tu Mac

Primero compila los dos programas:

```
clang++ -std=c++17 GuardarUsuario.cpp -o GuardarUsuario
clang++ -std=c++17 AccMash.cpp -o AccMash
```

Registra un usuario:

```
./GuardarUsuario
```

Después ejecuta la perfumería:

```
./AccMash
```

La primera pantalla será algo como esto:

```
Introduzca su Usuario: admin
Introduzca su Clave: 1234

Acceso exitoso.

===============================================================
                       ACCESORIOS MASHIAJ
                     Tu perfumeria preferida
===============================================================
```

Si introduces una contraseña incorrecta:

```
Introduzca su Usuario: admin
Introduzca su Clave: 9999

Usuario o clave incorrectos. Acceso denegado.
```

El programa termina sin mostrar el menú.

Para comprobar `menu.txt`, puedes editar temporalmente un precio, por ejemplo el de Nautica Voyage, de `2500` a `3000`. Al volver a ejecutar la perfumería, ese nuevo precio aparecerá en el menú y se utilizará también para calcular la factura.

Probé igualmente agregar un sexto producto y dejar solamente uno: en ambos casos se adaptaron las opciones automáticamente.

Importante: los archivos `.txt` se buscan en el directorio desde el que ejecutas el programa. Ejecuta los dos programas desde la carpeta raíz del proyecto.

## 8. Lo que debes aprender de esta etapa

Esta nueva etapa combina directamente lo visto en las Unidades V, VI y VII.

El control de acceso utiliza una función `bool`, condiciones `if`, el operador `&&`, ciclos y lectura de archivos con `ios::in`.

La carga del menú utiliza dos arreglos, un contador, `getline()`, `>>` y una función que devuelve `true` o `false` según se hayan cargado correctamente los productos.

Y la parte más importante es que separamos los datos del programa: los perfumes y precios están en `menu.txt`, mientras que el código C++ contiene las instrucciones que utilizan esos datos.

Así avanzamos hacia un programa más flexible, sin agregar todavía la funcionalidad para editar el menú desde la propia aplicación.

Esta queda como nuestra Etapa 5 de Accesorios Mashiaj, con el acceso controlado y el menú externo, conservando el sistema de ventas y facturación anterior.