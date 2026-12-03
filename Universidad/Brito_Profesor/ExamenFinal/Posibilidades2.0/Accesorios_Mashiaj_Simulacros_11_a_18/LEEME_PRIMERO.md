# Accesorios Mashiaj — 8 programas de practica para el examen final

**Simulacros 11 a 18.** Cada carpeta tiene un `.cpp` COMPLETO e independiente basado en la Etapa 6 (las versiones 14 y 16 usan el panel de inventario de la version 10). Se compilan **uno a la vez**. En la parte superior de cada `.cpp` hay un comentario que indica el cambio principal, y las funciones nuevas tienen comentarios `NUEVO`.

**No son instrucciones oficiales del profesor; son posibilidades para practicar.**

## Contenido

| N. | Programa | Diferencia respecto a la Etapa 6 |
|---|---|---|
| 11 | `11_Descuentos_Autorizados/11_Descuentos_Autorizados.cpp` | Porcentaje 0-100 antes de ITBIS; cambia totales en pantalla, recibo y ventas. |
| 12 | `12_Cierre_Caja_Diario/12_Cierre_Caja_Diario.cpp` | Lee ventas del dia, cuenta recibos, suma total y guarda cierre_caja.txt. |
| 13 | `13_Reporte_Por_Vendedor/13_Reporte_Por_Vendedor.cpp` | Busca ventas por usuario, muestra recibos y total facturado. |
| 14 | `14_Devoluciones_Con_Inventario/14_Devoluciones_Con_Inventario.cpp` | Guarda detalle por recibo, permite devoluciones parciales y recupera stock. |
| 15 | `15_Gestion_Proveedores/15_Gestion_Proveedores.cpp` | Registra, consulta y busca proveedores en proveedores.txt. |
| 16 | `16_Historial_Cambios_Precios/16_Historial_Cambios_Precios.cpp` | Permite cambiar precios y guardar fecha/usuario/precio anterior/nuevo. |
| 17 | `17_Exportar_Ventas_CSV/17_Exportar_Ventas_CSV.cpp` | Convierte ventas.txt a ventas.csv sin alterar el historial. |
| 18 | `18_Buscar_Productos_Nombre/18_Buscar_Productos_Nombre.cpp` | Busca nombres parciales sin diferenciar mayusculas y minusculas. |

## Como ejecutarlos en Windows

1. Descomprime el ZIP.
2. Abre **una** carpeta, por ejemplo `11_Descuentos_Autorizados`.
3. Abre una terminal en esa carpeta. No ejecutes desde otra carpeta porque el programa usa archivos `.txt` relativos.
4. Compila con `g++ -std=c++17 11_Descuentos_Autorizados.cpp -o Programa.exe`.
5. Ejecuta `./Programa.exe`, o haz doble clic en `COMPILAR_WINDOWS.bat` si tienes g++ en PATH.

Para Mac: `clang++ -std=c++17 archivo.cpp -o Programa` y `./Programa`. En las versiones basadas directamente en la etapa 6, cambia `system("cls")` por `system("clear")`.

## Usuarios ficticios para practicar

- **Dueno:** `DuenoDemo` / contraseña `1234`
- **Vendedor:** `VendedorDemo` / contraseña `5678`

Estos datos de prueba son solo para el ejercicio: no los uses como contraseñas reales.

## Archivos y compatibilidad

- Cada carpeta tiene sus propios `menu.txt` y `usuarios.txt`, y las versiones con control de inventario incluyen `inventario.txt`.
- `ventas.txt`, `cliente.txt`, `recibo.txt` y los archivos adicionales se crean durante las operaciones.
- No ejecutes dos versiones desde la misma carpeta, ni mezcles sus historiales.
- **12, 13 y 17** leen las columnas fijas de `ventas.txt` con el formato `setw()` de la etapa 6. Si cambias los anchos o escribes nombres demasiado largos, adapta los indices o limita el texto.
- **14** necesita `detalle_ventas.txt`, creado con ventas nuevas hechas EN ESA version. No sirve para devolver recibos viejos de la etapa 6, que no guardaban articulos. El historial de ventas queda bruto: las devoluciones aparecen en `devoluciones.txt` y NO se descuentan automaticamente de los reportes.
- **16** conserva historial de cambios de precios hechos en ESA version; los cambios anteriores no pueden recuperarse retroactivamente.
- **17** genera CSV con **punto y coma** como separador, para Excel en muchos equipos de idioma espanol. Si Excel no separa columnas, impórtalo seleccionando `;`.
- El proyecto es universitario: almacena claves en texto plano y usa archivos simples; no es adecuado como software comercial real.

## Integrar fragmentos en tu programa principal

NO pegues dos codigos completos juntos: ambos tienen `main()`. Elige la version mas cercana al enunciado, o copia sus nuevas funciones, prototipos, variables y llamadas en tu programa original. Ver `GUIA_PARA_COPIAR_FRAGMENTOS.md`.
