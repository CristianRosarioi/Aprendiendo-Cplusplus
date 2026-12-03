# Posibilidades de un siguiente ejercicio o examen

Son ideas de práctica, NO requisitos confirmados por el profesor.

1. **Descuento autorizado por el dueño.** Solamente el perfil `Dueno` puede aplicar un porcentaje antes de calcular el ITBIS; el porcentaje, descuento y total deben aparecer en factura y `ventas.txt`.
2. **Cierre de caja por fecha.** Consultar `ventas.txt`, contar las ventas del día y sumar sus totales con ITBIS.
3. **Reporte por vendedor.** Buscar en `ventas.txt` las operaciones de un usuario específico y calcular cuánto vendió.
4. **Devoluciones y anulaciones.** Solicitar número de recibo, validar autorización del dueño, devolver existencias y registrar la devolución sin borrar silenciosamente la venta original. Es más difícil que las anteriores.
5. **Registro de proveedores.** Crear `proveedores.txt` con nombre, teléfono y proveedor de cada perfume; buscar datos usando `fstream`.
6. **Alerta al iniciar sesión.** Mostrar al dueño una advertencia si un producto tiene 0 a 3 unidades (ya existe `mostrarExistenciasBajas()`, solo habría que llamarla al inicio).
7. **Buscar producto por nombre.** Introducir una palabra, recorrer `nombresPerfumes[]` y mostrar coincidencias con sus precios y existencias.
8. **Exportar ventas a CSV.** Crear `ventas.csv`, separar columnas con `;` y abrirlo en Excel. Es una adaptación sencilla de `guardarVenta()`; el contenido de prueba no debería contener el mismo separador en nombres.
9. **Historial de cambios de precios.** Cada vez que el dueño cambie el precio, agregar a `precios_historial.txt` producto, precio anterior, precio nuevo, usuario y fecha.
10. **Límites de descuento o stock mínimo.** Condiciones `if`, arreglos y persistencia para configurar reglas del dueño.

La versión 10 ya contiene el panel administrativo, gestión de usuarios, alertas de pocas existencias, valoración del inventario, auditoría básica, consultas y cambios de claves. Para el examen, enfócate en entender las funciones y trasladar únicamente las que correspondan al enunciado.
