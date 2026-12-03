# Simulacros de Accesorios Mashiaj - C++

**Base:** Etapa 6, conservando el formato de menu.txt, el historial ventas.txt y los recibos. Se usan funciones, ciclos, arreglos, `fstream` y `setw` al nivel de la asignatura.

## Carpetas y posibilidades

| Carpeta | Para que sirve | Archivo principal |
|---|---|---|
| 00_Base_Etapa6_Original | Etapa 6 intacta para comparar | AccMashEtapa6.cpp |
| 01_Permisos_Dueno_Vendedor | Dueno consulta ventas; vendedor solo vende | 01_Permisos_Dueno_Vendedor.cpp |
| 02_Tres_Intentos_Login | Tras tres credenciales incorrectas, termina | 02_Tres_Intentos_Login.cpp |
| 03_Proyecto_Modular | Etapa 6 dividida en main, funciones y cabeceras | main.cpp y demas .cpp |
| 04_Editar_Productos_Dueno | Dueno agrega, cambia precio y elimina productos | 04_Editar_Productos_Dueno.cpp |
| 05_Buscar_Venta_Recibo | Busca una venta por numero en ventas.txt | 05_Buscar_Venta_Recibo.cpp |
| 06_Reporte_Ventas_Dueno | Dueno ve total de ventas y recaudacion | 06_Reporte_Ventas_Dueno.cpp |
| 07_Varias_Ventas_Sesion | Varias ventas tras iniciar sesion una vez | 07_Varias_Ventas_Sesion.cpp |
| 08_Buscar_Clientes | Busca nombres y telefonos de cliente.txt | 08_Buscar_Clientes.cpp |
| 09_Historial_Facturas | Mantiene todas las facturas completas en recibo.txt | 09_Historial_Facturas.cpp |

## Como compilar UNA posibilidad

Abre la terminal **dentro de la carpeta de esa posibilidad**. Por ejemplo:

```bash
g++ -std=c++17 02_Tres_Intentos_Login.cpp -o Programa.exe
./Programa.exe
```

Para la carpeta modular, **todos los archivos .cpp de modulos deben compilarse juntos**, excepto `GuardarUsuario.cpp` (tiene su propio `main`):

```bash
g++ -std=c++17 main.cpp usuarios.cpp productos.cpp ventas.cpp facturas.cpp clientes.cpp -o AccMash_Modular.exe
./AccMash_Modular.exe
```

## Archivos .txt y datos de prueba

Cada carpeta incluye `menu.txt` y un `usuarios.txt` **de demostracion**, con credenciales:

- `DuenoDemo` / `1234` / `Dueno`
- `VendedorDemo` / `5678` / `Vendedor`

**No copies los archivos de prueba encima de tu carpeta real.** Trabaja en una copia aislada para cada simulacro. No subas usuarios reales ni claves verdaderas a GitHub.

`ventas.txt`, `cliente.txt` y `recibo.txt` se generan solos tras las compras. Si quieres probar busquedas o reportes, registra primero una venta en esa misma carpeta.

## Notas importantes

- Todas las posibilidades **son independientes**, no estan fusionadas. Se hicieron a partir de etapa 6.
- En `04`, "inventario" significa **catalogo de nombres y precios**, no control de cantidades fisicas de stock.
- En `05`, buscar por recibo muestra la **fila de ventas.txt**, no el detalle historico de cada perfume.
- En `06`, el reporte suma la columna final de la tabla de ancho fijo de etapa 6. Nombres demasiado largos pueden desalinear esa tabla, asi que usa nombres breves durante la practica.
- En `09`, `recibo.txt` pasa a ser historial de facturas, por lo que su contenido ya no sera solo el ultimo recibo.
- `system("cls")` limpia terminal Windows. En Mac cambia por `system("clear")`. Para compilar sin borrar la pantalla, puedes comentar esa linea.
- Este es un ejercicio universitario: guarda contrasenas en texto claro solo para practica; no representa un sistema de seguridad real.
- Para combinar dos posibilidades, **no pegues dos main()**: copia solo las funciones nuevas, sus prototipos y el cambio puntual en el menu principal.
