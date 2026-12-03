# Guia de fragmentos — posibilidades 11 a 18

Todos los programas son independientes. Para incorporar una funcion, debes llevar tambien su prototipo (encima de `main`), las variables que usa y la llamada desde el flujo principal.

## 11. Descuentos del Dueno

**Que cambia:** Porcentaje 0-100 antes de ITBIS; cambia totales en pantalla, recibo y ventas.

**Que debes copiar:** `porcentajeDescuento`; cambios en `calcularTotalVenta`, `mostrarFactura`, `guardarRecibo` y en `main` tras solicitar cliente.

**Archivo:** `11_Descuentos_Autorizados/11_Descuentos_Autorizados.cpp`

## 12. Cierre de caja diario

**Que cambia:** Lee ventas del dia, cuenta recibos, suma total y guarda cierre_caja.txt.

**Que debes copiar:** `cierreCaja()`, `quitarEspacios()` y la opcion del Dueno despues de `mostrarNegocio()`.

**Archivo:** `12_Cierre_Caja_Diario/12_Cierre_Caja_Diario.cpp`

## 13. Reporte por vendedor

**Que cambia:** Busca ventas por usuario, muestra recibos y total facturado.

**Que debes copiar:** `reportePorVendedor()`, `quitarEspacios()` y la opcion de consulta del Dueno.

**Archivo:** `13_Reporte_Por_Vendedor/13_Reporte_Por_Vendedor.cpp`

## 14. Devoluciones de productos

**Que cambia:** Guarda detalle por recibo, permite devoluciones parciales y recupera stock.

**Que debes copiar:** `guardarDetalleVenta()`, `registrarDevolucion()`, el menu 10, `existencias[]`, `guardarInventario()` y el resto del sistema del simulacro 10. **No se puede copiar solo registrarDevolucion() sin el inventario y detalle.**

**Archivo:** `14_Devoluciones_Con_Inventario/14_Devoluciones_Con_Inventario.cpp`

## 15. Proveedores

**Que cambia:** Registra, consulta y busca proveedores en proveedores.txt.

**Que debes copiar:** `existeCodigoProveedor()`, `listarProveedores()`, `buscarProveedor()`, `administrarProveedores()` y opcion inicial del Dueno.

**Archivo:** `15_Gestion_Proveedores/15_Gestion_Proveedores.cpp`

## 16. Historial de precios

**Que cambia:** Permite cambiar precios y guardar fecha/usuario/precio anterior/nuevo.

**Que debes copiar:** `guardarCambioPrecio()`, `mostrarHistorialPrecios()`, el bloque de cambio de precio de `administrarProductos()` y opcion 10 en el submenu.

**Archivo:** `16_Historial_Cambios_Precios/16_Historial_Cambios_Precios.cpp`

## 17. Exportar a Excel

**Que cambia:** Convierte ventas.txt a ventas.csv sin alterar el historial.

**Que debes copiar:** `quitarEspacios()`, `campoCSV()`, `exportarVentasCSV()` y opcion del Dueno antes de vender.

**Archivo:** `17_Exportar_Ventas_CSV/17_Exportar_Ventas_CSV.cpp`

## 18. Buscar perfumes

**Que cambia:** Busca nombres parciales sin diferenciar mayusculas y minusculas.

**Que debes copiar:** `convertirMinusculas()`, `buscarPerfumes()`, `#include <cctype>` y la pregunta de busqueda antes de comprar.

**Archivo:** `18_Buscar_Productos_Nombre/18_Buscar_Productos_Nombre.cpp`

## Consejos para el examen

- Conserva `#include <iostream>`, `<iomanip>`, `<fstream>`, `<string>`, `<cstdlib>` y `<ctime>` segun las funciones utilizadas. `#include <cctype>` se usa en la busqueda.
- Usa un solo `main()` en el proyecto final.
- Prueba que la factura de pantalla, `recibo.txt` y `ventas.txt` tengan el mismo total.
- Usa `ios::app` cuando el historial debe conservar los registros anteriores.
- Valida permisos con `perfilActivo == "Dueno"` en la propia funcion administrativa, no solo ocultando la opcion del menu.
