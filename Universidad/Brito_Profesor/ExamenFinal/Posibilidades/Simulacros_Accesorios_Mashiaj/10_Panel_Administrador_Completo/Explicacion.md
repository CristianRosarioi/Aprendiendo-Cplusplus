¡Listo! 💪 Ya tenemos la **posibilidad 10: Panel de administración completo de Accesorios Mashiaj**.

Esta es una de las ampliaciones más completas que podría poner el profesor Brito, porque combina prácticamente todo lo que hemos aprendido: funciones, arreglos, condicionales, ciclos, archivos y validaciones.

La preparé como **otro programa independiente**, utilizando nuestra etapa 6 como base. No modifica los otros simulacros ni tu proyecto original.

## **1. Descarga la nueva versión**

**Versión 10 — Panel de administración**

Código completo, menú, usuarios, inventario y guías

Descargar versión 10 (.zip)⁠

**Todos los simulacros actualizados**

Las 10 posibilidades, incluido el proyecto modular de la versión 3

Descargar paquete completo (.zip)⁠

También puedes abrir directamente el código completo de la versión 10⁠.

Arriba del código coloqué el comentario que explica qué hace esta versión diferente, y dejé comentadas las funciones nuevas.

## **2. ¿Qué podrá hacer el dueño?**

Así se verá el menú del dueño

\============= MENU PRINCIPAL =============\
Usuario: DuenoDemo | Perfil: Dueno\
\
1\. Realizar una venta\
2\. Ver productos y existencias\
3\. Administrar productos e inventario\
4\. Administrar usuarios\
5\. Consultar historial de ventas\
6\. Reporte de ventas\
7\. Buscar venta por recibo\
8\. Consultar clientes\
9\. Cambiar mi propia clave\
0\. Cerrar sesion

Dentro de **Administrar productos e inventario**, el dueño podrá agregar perfumes, cambiar precios, registrar mercancía nueva, ajustar existencias, cambiar nombres, eliminar productos sin stock y ver cuáles tienen pocas unidades.

En **Administrar usuarios**, podrá crear vendedores o dueños, restablecer contraseñas, cambiar perfiles, consultar usuarios y eliminar cuentas. Agregué una protección para que no pueda eliminar su propia cuenta mientras está conectado ni borrar al último dueño.

## **3. Diferencias entre dueño y vendedor**

| Funcionalidad                | Dueño | Vendedor |
| ---------------------------- | ----- | -------- |
| Realizar ventas              |       |          |
| Consultar productos y stock  |       |          |
| Agregar y eliminar productos |       |          |
| Cambiar precios              |       |          |
| Registrar mercancía          |       |          |
| Crear y eliminar usuarios    |       |          |
| Consultar reportes de ventas |       |          |
| Cambiar su propia contraseña |       |          |

El vendedor no verá las opciones administrativas. Además, aunque intente escribir manualmente una opción reservada, el programa comprobará su perfil y le denegará el acceso.

## **4. Ahora tenemos control de inventario real**

En la etapa 6 teníamos `menu.txt` con nombres y precios. Ahora agregué un nuevo archivo, `inventario.txt`, que conserva las cantidades disponibles.

Por ejemplo:

```
One Million 3.4 oz
10

Armani Acqua di Gio 3.4 oz
15
```

Si el vendedor intenta comprar 20 unidades de One Million, el programa no lo permitirá porque solamente existen 10.

Cuando vende 3 unidades, el inventario pasa automáticamente a 7, y ese cambio se guarda para la próxima ejecución.

El dueño podrá registrar nuevas unidades cuando llegue mercancía.

También agregué `auditoria.txt`, que conserva un registro sencillo de acciones administrativas, como la creación de usuarios y las modificaciones de productos.

## **5. Qué funciones nuevas puedes estudiar y reutilizar**

Conservamos `mostrarFactura()`, `guardarRecibo()`, `guardarVenta()`, `calcularITBIS()` y las demás funciones principales de la etapa 6.

Las ampliaciones importantes están en `administrarProductos()`, `administrarUsuarios()`, `cargarInventario()`, `guardarInventario()`, `menuPrincipal()` y `realizarVenta()`.

Por ejemplo, esta condición protege las operaciones administrativas:

```
if (perfilActivo != "Dueno") {
    cout << "Acceso denegado." << endl;
    return;
}
```

Y esta operación permite conocer las unidades disponibles antes de una compra:

```
int disponible = existencias[opcion - 1]
                 - cantidades[opcion - 1];
```

Todo está organizado por funciones dentro de un único `.cpp`, como pediste para poder tomar fragmentos durante el examen.

## **6. Cómo probarlo**

El paquete trae dos cuentas ficticias:

Dueño

Usuario: `DuenoDemo`

Clave: `1234`

Vendedor

Usuario: `VendedorDemo`

Clave: `5678`

Compila en Windows:

```
g++ -std=c++17 10_Panel_Administrador_Completo.cpp -o AdminMashiaj.exe
./AdminMashiaj.exe
```

Probé el inicio de sesión, los permisos, las modificaciones del inventario, la creación de usuarios, las ventas y la numeración consecutiva de recibos.

**Importante:** usa esta versión en su propia carpeta. No sobrescribas tu `usuarios.txt`, `ventas.txt` ni `cliente.txt` original con los archivos de prueba. Este sistema guarda contraseñas en texto plano porque es un ejercicio universitario, no un sistema de seguridad real.

## **7. Otras posibilidades para el examen final**

Además de las diez versiones que ya tenemos, considero interesantes estas nuevas posibilidades:

| Posibilidad                         | Qué podría pedir el profesor                                                                  |
| ----------------------------------- | --------------------------------------------------------------------------------------------- |
| **11. Descuentos autorizados**      | Solo el dueño puede aplicar descuentos y la factura debe mostrar el descuento antes del ITBIS |
| **12. Cierre de caja diario**       | Contar las ventas del día y mostrar el dinero recaudado                                       |
| **13. Reporte por vendedor**        | Consultar cuánto vendió cada usuario                                                          |
| **14. Devoluciones**                | Buscar un recibo, registrar una devolución y devolver productos al inventario                 |
| **15. Proveedores**                 | Registrar y consultar proveedores desde un archivo                                            |
| **16. Historial de precios**        | Guardar quién cambió un precio, cuánto era antes y cuál es el nuevo                           |
| **17. Exportar ventas a Excel**     | Generar un archivo `.csv` con las ventas                                                      |
| **18. Buscar productos por nombre** | Escribir parte del nombre y mostrar productos coincidentes                                    |

Estas son propuestas para practicar, no tareas confirmadas del profesor. También las dejé documentadas en Otras posibilidades futuras⁠.

**Mi prioridad para prepararnos sería la versión 10, el cierre de caja diario y los descuentos autorizados.** Con esas tres situaciones, junto con las versiones anteriores, tendríamos cubiertas muchas de las combinaciones de archivos, funciones, arreglos y validaciones que podrían aparecer en un examen práctico.