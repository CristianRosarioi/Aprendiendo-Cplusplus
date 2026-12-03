# Guía de estudio de la versión 10 — funciones y archivos

## Qué se conserva de la Etapa 6

- `mostrarNegocio()`, `mostrarMenu()`, `obtenerPerfume()`, `obtenerPrecio()`
- `calcularITBIS()`, `calcularTotalVenta()`
- `obtenerFecha()`, `obtenerNumeroRecibo()`, `guardarVenta()`
- `mostrarFactura()`, `guardarRecibo()`, `guardarCliente()`
- Columnas y número de recibo de `ventas.txt` y factura con usuario/perfil

## Qué cambia

1. `main()` ahora llama a `menuPrincipal()` para permitir múltiples operaciones sin reiniciar sesión.
2. `validarUsuario()` usa los usuarios cargados previamente y permite tres intentos.
3. `realizarVenta()` contiene el ciclo de compras que antes estaba directamente en `main()`. Comprueba existencias, registra venta, descuenta stock y genera recibo.
4. `administrarProductos()` está bloqueada si `perfilActivo != "Dueno"`.
5. `administrarUsuarios()` está bloqueada si `perfilActivo != "Dueno"`.
6. `menuPrincipal()` impide seleccionar opciones administrativas si el perfil es Vendedor, aunque este intente teclear directamente sus números.

## Nuevos arreglos

```cpp
int existencias[MAX_PRODUCTOS] = {0};

const int MAX_USUARIOS = 30;
string nombresUsuarios[MAX_USUARIOS];
string clavesUsuarios[MAX_USUARIOS];
string perfilesUsuarios[MAX_USUARIOS];
int totalUsuarios = 0;
```

## Nuevas funciones y su objetivo

| Función | Para qué sirve |
|---|---|
| `leerEntero()` | Validar entradas numéricas |
| `leerPrecio()` | Validar un precio positivo |
| `leerTexto()` | Leer textos con espacios |
| `cargarUsuarios()` | Leer `usuarios.txt` |
| `guardarUsuarios()` | Reescribir usuarios cuando el dueño administra |
| `buscarUsuario()` | Buscar usuario por nombre |
| `contarDuenos()` | Impedir eliminar o degradar al último dueño |
| `administrarUsuarios()` | Crear, borrar, cambiar perfil o clave |
| `cambiarMiClave()` | Cambio de contraseña para usuario conectado |
| `cargarInventario()` | Leer `inventario.txt` |
| `guardarInventario()` | Guardar existencias actualizadas |
| `guardarMenuArchivo()` | Guardar nombres y precios actualizados |
| `mostrarInventario()` | Tabla de productos, precio y stock |
| `administrarProductos()` | Altas, bajas y modificaciones de perfumes |
| `mostrarExistenciasBajas()` | Mostrar stock de 0 a 3 unidades |
| `mostrarValorInventario()` | Sumar existencias por precio de venta |
| `consultarVentas()` | Mostrar todas las filas de `ventas.txt` |
| `buscarVenta()` | Buscar un número de recibo |
| `reporteVentas()` | Sumar registros y totales con ITBIS |
| `consultarClientes()` | Mostrar `cliente.txt` |
| `registrarAccion()` | Escribir acciones en `auditoria.txt` usando `ios::app` |

## Ejemplo de permiso

```cpp
if (perfilActivo != "Dueno") {
    cout << "Acceso denegado." << endl;
    return;
}
```

Esta comprobación aparece **dentro de cada función administrativa**, no solo en el menú.

## Ejemplo de descuento de existencias

```cpp
int disponible = existencias[opcion - 1] - cantidades[opcion - 1];

if (disponible == 0) {
    cout << "Producto sin existencias." << endl;
}
```

Después de confirmar y registrar la compra, se resta la cantidad vendida y se guarda `inventario.txt`. Así el número de unidades se conserva entre ejecuciones.

## Sugerencia para el examen

Usa el archivo completo de esta variante como base **solo si el profesor pide un sistema administrativo grande**. Si pide un cambio pequeño, copia exclusivamente la función que necesitas, su prototipo, las variables compartidas y su llamada; no pegues otro `main()` dentro del programa original.
