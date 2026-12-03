/*
POSIBILIDAD 03: VERSION MODULAR COMPLETA DE LA ETAPA 6
Solo organiza las mismas funciones en varios archivos .cpp y .h.
Se compilan todos los .cpp del proyecto juntos.
*/
#include <iostream>
#include <cstdlib>
#include "usuarios.h"
#include "productos.h"
#include "ventas.h"
#include "facturas.h"
#include "clientes.h"
using namespace std;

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
    mostrarFactura(cantidades, nombreCliente, telefonoCliente, numeroRecibo, fecha);

    // Guardar los datos del cliente
    guardarCliente(nombreCliente, telefonoCliente);

    // Guardar la factura en el archivo recibo.txt
    guardarRecibo(cantidades, nombreCliente, telefonoCliente, numeroRecibo, fecha);

    return 0;
}
