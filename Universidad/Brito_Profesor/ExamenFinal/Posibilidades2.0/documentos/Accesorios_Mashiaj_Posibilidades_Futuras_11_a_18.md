# Accesorios Mashiaj — Posibilidades futuras 11 a 18

**Guía de estudio para el examen final de Introducción a la Programación (C++).**

**Base de referencia:** Accesorios Mashiaj, etapa 6, y simulacro 10 de administración. Estas son **posibilidades de práctica**, no instrucciones confirmadas del profesor.

## Resumen rápido

| N.º | Posibilidad | Prioridad de práctica |
|---|---|---|
| 11 | Descuentos autorizados | Alta |
| 12 | Cierre de caja diario | Muy alta |
| 13 | Reporte de ventas por vendedor | Alta |
| 14 | Devoluciones de productos | Media |
| 15 | Registro y consulta de proveedores | Media |
| 16 | Historial de cambios de precios | Media |
| 17 | Exportar ventas a un archivo CSV | Alta |
| 18 | Buscar productos por nombre | Muy alta |

## Cómo utilizar este documento

Cada propuesta describe el enunciado que podría aparecer, las funciones para practicar, los archivos que serían necesarios, un ejemplo y pruebas recomendadas. No son implementaciones completas; utiliza el código de la etapa 6 o del simulacro 10 como punto de partida. Conserva una copia independiente antes de cambiarlo.

## 11. Descuentos autorizados

**Posible enunciado:** Permitir descuentos porcentuales o en pesos, pero únicamente cuando el usuario activo tenga perfil de Dueno.

**Requisitos que podrían pedir:**

- Vendedor: realiza ventas sin poder modificar el descuento.
- Dueno: puede introducir descuento y confirmar que no supere el subtotal.
- La factura y recibo.txt muestran subtotal, descuento, base para ITBIS, ITBIS y total final.
- ventas.txt registra el total final realmente cobrado.

**Funciones de referencia (prototipos orientativos):**

```cpp
double calcularDescuento(double subtotal, double porcentaje);
double calcularTotalConDescuento(int cantidades[], double descuento);
```

**Archivos:** AccMash.cpp, recibo.txt, ventas.txt (opcional: descuentos.txt).

**Ejemplo:** Subtotal RD$ 5,000; descuento 10 % = RD$ 500; base RD$ 4,500; ITBIS 18 % = RD$ 810; total RD$ 5,310.

**Cómo probarlo:** Prueba un vendedor intentando descontar; descuento 0 %; descuento 100 %; cobro y recibo con valores iguales.

**Detalle importante:** Para esta práctica asumimos que el descuento reduce la base sobre la cual se calcula el ITBIS; confirma el criterio del profesor.

## 12. Cierre de caja diario

**Posible enunciado:** Revisar todas las ventas del día y mostrar cuántas fueron y cuánto dinero ingresó.

**Requisitos que podrían pedir:**

- Leer ventas.txt fila por fila y comparar la fecha con la fecha actual.
- Sumar el total de las ventas del día y contar sus recibos.
- Presentar un reporte de caja y, si se pide, guardarlo en cierre_caja.txt.
- Restringir la consulta al Dueno, si el enunciado indica ese permiso.

**Funciones de referencia (prototipos orientativos):**

```cpp
void cierreCaja();
string obtenerFecha();
```

**Archivos:** ventas.txt; opcional cierre_caja.txt.

**Ejemplo:** Fecha: 03/12/2026 | Cantidad de ventas: 3 | Total del día: RD$ 21,358.00.

**Cómo probarlo:** Registrar dos ventas hoy, una con fecha anterior y verificar que el cierre sume solamente las de hoy.

**Detalle importante:** El formato de cada fila de ventas.txt debe mantenerse consistente para leer las columnas correctamente.

## 13. Reporte de ventas por vendedor

**Posible enunciado:** Buscar un usuario en ventas.txt y calcular cuánto vendió y cuántas facturas realizó.

**Requisitos que podrían pedir:**

- Pedir el nombre del vendedor.
- Recorrer el historial y sumar únicamente las ventas de ese usuario.
- Mostrar cantidad de ventas, total vendido y opcionalmente el listado de números de recibo.
- Permitir solo al Dueno consultar ventas de todos los usuarios.

**Funciones de referencia (prototipos orientativos):**

```cpp
void reportePorVendedor(string nombreUsuario);
```

**Archivos:** ventas.txt y usuarios.txt para validar perfiles.

**Ejemplo:** Usuario: Eddy | Ventas: 4 | Total vendido: RD$ 33,158.00.

**Cómo probarlo:** Registrar ventas con dos usuarios y comprobar que el reporte de uno no incluya las ventas del otro.

**Detalle importante:** Usa el mismo formato de usuario en todos los registros; evita mezclar nombres de usuario con perfiles cuando hagas la comparación.

## 14. Devoluciones de productos

**Posible enunciado:** Encontrar una factura existente y registrar una devolución parcial o total.

**Requisitos que podrían pedir:**

- Buscar por número de recibo.
- Solicitar el perfume y la cantidad que se devolverá.
- Validar que la cantidad devuelta no supere la comprada.
- Devolver esas unidades a inventario.txt y registrar la devolución en devoluciones.txt.
- Calcular el importe a reintegrar sin borrar la venta original.

**Funciones de referencia (prototipos orientativos):**

```cpp
bool buscarRecibo(int numeroRecibo);
void registrarDevolucion();
void actualizarInventario();
```

**Archivos:** ventas.txt, recibo.txt o historial de facturas, inventario.txt, devoluciones.txt.

**Ejemplo:** Recibo 12: compra de 2 perfumes; devuelve 1. Se registra la devolución y se suma 1 al inventario.

**Cómo probarlo:** Intentar devolver un recibo inexistente, una cantidad mayor a la vendida y dos veces el mismo artículo.

**Detalle importante:** La etapa 6 solo guarda en recibo.txt la última factura detallada. Para devoluciones de recibos anteriores habría que crear un historial detallado; ventas.txt por sí solo no contiene los artículos.

## 15. Registro y consulta de proveedores

**Posible enunciado:** Guardar los proveedores de la perfumería y permitir buscarlos por nombre o código.

**Requisitos que podrían pedir:**

- Registrar nombre, teléfono, producto que suministra y ciudad.
- Mostrar y buscar proveedores guardados en proveedores.txt.
- Opcional: modificar o eliminar proveedores desde un menú del Dueno.
- Evitar registros con campos vacíos o códigos repetidos.

**Funciones de referencia (prototipos orientativos):**

```cpp
void guardarProveedor();
void consultarProveedores();
bool buscarProveedor(int codigo);
```

**Archivos:** proveedores.txt.

**Ejemplo:** 101 | Distribuidora Centro | 809-555-0000 | Perfumes importados | Santo Domingo.

**Cómo probarlo:** Guardar tres proveedores, buscarlos por código y comprobar que permanezcan al cerrar y abrir el programa.

**Detalle importante:** Para modificar registros puedes leerlos a arreglos, modificar el dato y reescribir todo el archivo con ios::out.

## 16. Historial de cambios de precios

**Posible enunciado:** Conservar un registro de cada precio que modifique el Dueno.

**Requisitos que podrían pedir:**

- Solicitar el producto y su precio nuevo.
- Guardar fecha, usuario, nombre del perfume, precio anterior y precio nuevo.
- Modificar el precio en menu.txt.
- Agregar el movimiento en precios_historial.txt mediante ios::app.

**Funciones de referencia (prototipos orientativos):**

```cpp
void cambiarPrecio();
void guardarCambioPrecio(string perfume, double precioAnterior, double precioNuevo);
```

**Archivos:** menu.txt y precios_historial.txt.

**Ejemplo:** 03/12/2026 | DuenoDemo | Nautica Voyage | 2500.00 | 2750.00.

**Cómo probarlo:** Cambiar dos veces el precio de un perfume y comprobar que ambas modificaciones queden registradas.

**Detalle importante:** El historial debe guardar el precio anterior antes de reemplazarlo dentro del arreglo.

## 17. Exportar ventas a un archivo CSV

**Posible enunciado:** Crear un archivo de ventas que Excel pueda abrir por columnas.

**Requisitos que podrían pedir:**

- Leer las ventas ya registradas y exportarlas con separadores de columnas.
- Generar ventas.csv con encabezados y una fila por operación.
- Conservar ventas.txt como archivo principal sin modificarlo.
- Permitir al Dueno ordenar la exportación desde el menú.

**Funciones de referencia (prototipos orientativos):**

```cpp
void exportarVentasCSV();
```

**Archivos:** ventas.txt y ventas.csv.

**Ejemplo:** Recibo,Usuario,Cliente,Fecha,Total
1,Eddy,Randy,03/12/2026,13806.00

**Cómo probarlo:** Exportar varias ventas, abrir ventas.csv con Excel y verificar que cada valor aparezca en su columna.

**Detalle importante:** Un archivo con setw y espacios no es CSV. Utiliza comas o punto y coma; si los nombres contienen ese separador, habrá que tratarlos con cuidado. En algunas configuraciones de Excel el punto y coma separa mejor las columnas.

## 18. Buscar productos por nombre

**Posible enunciado:** Localizar un perfume escribiendo su nombre completo o una parte del nombre.

**Requisitos que podrían pedir:**

- Pedir un texto de búsqueda con getline().
- Recorrer nombresPerfumes[] y mostrar coincidencias.
- Mostrar número de opción, nombre, precio y existencias si se usa inventario.
- Informar si no hay coincidencias.

**Funciones de referencia (prototipos orientativos):**

```cpp
void buscarProducto(string texto);
```

**Archivos:** menu.txt; opcional inventario.txt.

**Ejemplo:** Buscar "Armani" -> Armani Acqua di Gio 3.4 oz, RD$ 7,500.00.

**Cómo probarlo:** Buscar un nombre existente, uno inexistente y un texto que coincida con varios perfumes.

**Detalle importante:** Se puede usar string::find() para buscar un fragmento. Si el profesor no ha explicado find(), puede comenzarse con la búsqueda por nombre completo usando ==.

## Orden recomendado de práctica

1. **18 — Buscar productos:** sencillo, aprovecha el arreglo que ya tenemos.
2. **11 — Descuentos:** practica permisos, condiciones y cálculos.
3. **12 — Cierre de caja:** recorre `ventas.txt` y acumula totales.
4. **13 — Ventas por vendedor:** filtra registros por nombre.
5. **17 — Exportar CSV:** práctica de escritura con `fstream`.
6. **16 — Historial de precios:** combina edición y `ios::app`.
7. **15 — Proveedores:** CRUD básico de registros.
8. **14 — Devoluciones:** el más complejo; requiere historial detallado e inventario.

## Conceptos comunes que conviene repasar

- `fstream`, `ios::in`, `ios::out`, `ios::app`, `is_open()`, `close()`, `getline()`.
- Arreglos, `for`, `while`, `do-while`, `if`, `else` y `switch`.
- Funciones con parámetros, `return`, `bool`, `int`, `double` y `string`.
- `setw()`, `fixed`, `setprecision(2)` para reportes y facturas.
- Validación de entradas y permisos con `perfilActivo`.
- Coherencia de archivos: no borrar históricos al registrar operaciones.

## Precauciones para el examen y para el USB

- Cada práctica debe trabajarse sobre una copia independiente del proyecto.
- Si combinas funciones de diferentes versiones, no copies dos `main()`.
- Mantén `menu.txt`, `usuarios.txt`, `ventas.txt` y demás archivos en el directorio desde el cual se ejecuta el programa.
- No borres archivos de ventas reales para reiniciar la numeración; usa datos ficticios para practicar.
- Los ejemplos de contraseñas en texto plano solo son apropiados como ejercicio académico.
- No asumas que estas ocho ampliaciones aparecerán: prepara la lógica, no solo memorices el código.
