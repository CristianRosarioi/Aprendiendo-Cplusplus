# Simulacro 10 — Panel de administración integral de Accesorios Mashiaj

Este programa **es una variante independiente de la Etapa 6**. No reemplaza ni altera las otras nueve versiones. Su código completo está en `10_Panel_Administrador_Completo.cpp` y tiene un comentario inicial describiendo la diferencia.

## ¿Qué agrega?

- **Dueño:** puede vender, ver productos, crear y borrar usuarios, cambiar perfiles y contraseñas, agregar/renombrar/quitar perfumes, modificar precios, recibir mercancía, ajustar existencias, ver alertas de poco stock, consultar ventas, buscar recibos, ver clientes y consultar reportes.
- **Vendedor:** puede vender, consultar los productos y existencias y cambiar su propia clave. Si escribe el número de una opción de administración, el programa le niega el acceso.
- **Tres intentos de acceso:** si falla tres veces, el programa termina.
- **Control de inventario real:** lee `inventario.txt`, impide vender más unidades que las disponibles y descuenta las cantidades vendidas.
- **Historial:** conserva `ventas.txt` y `cliente.txt` con `ios::app` y escribe `auditoria.txt` para anotar acciones administrativas.
- **Facturación:** conserva el número consecutivo de recibo, fecha, perfil, ITBIS y `recibo.txt` de la etapa 6.

## Archivos del programa

| Archivo | Propósito |
|---|---|
| `10_Panel_Administrador_Completo.cpp` | Programa completo, con su propio `main()` |
| `menu.txt` | Un nombre y un precio por cada perfume (dos líneas) |
| `inventario.txt` | Un nombre y una cantidad por cada producto (dos líneas, con separadores en blanco) |
| `usuarios.txt` | Usuarios de prueba: usuario, clave, perfil y línea separadora |
| `ventas.txt` | Se crea al registrar ventas; historial acumulado |
| `cliente.txt` | Se crea al registrar clientes; historial acumulado |
| `recibo.txt` | Guarda solo el último recibo detallado, como en la etapa 6 |
| `auditoria.txt` | Se crea al cambiar datos o registrar ventas |
| `GuardarUsuario_Inicial.cpp` | Utilidad original para **crear el primer dueño**; se compila aparte |

## Cuentas ficticias del paquete

| Usuario | Contraseña | Perfil |
|---|---|---|
| `DuenoDemo` | `1234` | `Dueno` |
| `VendedorDemo` | `5678` | `Vendedor` |

**ATENCIÓN:** los usuarios y las claves son de prueba. No copies `usuarios.txt` sobre tu archivo real si deseas conservar las cuentas actuales. No subas contraseñas reales a GitHub: este ejercicio guarda contraseñas en texto plano y no ofrece seguridad de producción.

## Compilar

Desde la carpeta con los archivos `.txt`:

**Windows (MinGW o g++):**

```bash
g++ -std=c++17 10_Panel_Administrador_Completo.cpp -o AdminMashiaj.exe
./AdminMashiaj.exe
```

**Mac:**

```bash
clang++ -std=c++17 10_Panel_Administrador_Completo.cpp -o AdminMashiaj
./AdminMashiaj
```

El programa usa `cls` en Windows y `clear` en Mac/Linux. Todos los archivos se buscan **en el directorio desde el cual ejecutas el programa**.

## Primer uso y existencias

El archivo `inventario.txt` del simulacro tiene 10 unidades por producto para practicar. Si copias solamente el `.cpp` a tu carpeta real y **no existe** `inventario.txt`, el programa lo crea con **0 unidades** para cada producto. Entra como dueño y utiliza `Administrar productos -> Recibir mercancia` para registrar cantidades antes de vender.

Si modificas `menu.txt` manualmente para agregar otro producto, cuando el programa lo cargue, ese producto comenzará con stock 0 hasta que el dueño lo actualice. Los productos se relacionan por su **nombre exacto**.

## Menú del dueño

```text
1. Realizar una venta
2. Ver productos y existencias
3. Administrar productos e inventario
4. Administrar usuarios
5. Consultar historial de ventas
6. Reporte de ventas
7. Buscar venta por recibo
8. Consultar clientes
9. Cambiar mi propia clave
0. Cerrar sesion
```

Dentro de productos, el dueño puede agregar, modificar precio, registrar entrada de mercancía, ajustar existencias, renombrar, eliminar productos de stock 0, consultar existencias bajas y calcular el valor a precios de venta.

Dentro de usuarios, el dueño puede ver nombres y perfiles, crear usuarios, restablecer contraseñas, modificar perfiles y borrar cuentas. El programa protege la cuenta actualmente conectada contra eliminación y evita que desaparezca el último dueño.

## Limitaciones de este ejercicio

Es un programa de clase, no un POS comercial real. Los archivos pueden editarse desde fuera de la aplicación. `GuardarUsuario_Inicial.cpp` sirve solo para crear una primera cuenta, no debe permanecer disponible para empleados como mecanismo seguro. Las contraseñas están en texto plano, no hay bloqueos entre programas ejecutados simultáneamente, no se garantizan escrituras atómicas entre `ventas.txt` e `inventario.txt` y no hay gestión de devoluciones. Haz copias de seguridad antes de practicar.

No mezcles otro archivo que tenga `main()` dentro de esta compilación.
