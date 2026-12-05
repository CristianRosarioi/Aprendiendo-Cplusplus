# Simulacro 02 — Inventario de almacén

## ¿Qué podría pedir el profesor?

> Desarrolle un programa en C++ que permita lo siguiente: Registrar artículos con código, nombre, precio y existencias. Reponer unidades, despachar y cambiar precios.

Este es **un programa completo independiente**, no una modificación de Accesorios Mashiaj. Es un ejercicio de práctica, no un examen real confirmado.

## Temas que practicas

struct, arreglos, búsqueda, switch, validaciones, fstream.

Se utiliza únicamente programación introductoria: variables, condicionales, funciones, ciclos, arreglos o vectores según el caso, y archivos de texto cuando corresponde. No necesitas bases de datos, clases con métodos ni bibliotecas externas.

## Archivos de esta carpeta

- `02_Inventario_Almacen.cpp` — código fuente con `main()` y funciones comentadas.
- `almacen.txt` — datos del programa. Se crea o actualiza automáticamente al usarlo.
- `COMPILAR_WINDOWS.bat` — compila y ejecuta con `g++` de MinGW en Windows.
- `LEEME.md` — esta explicación.

No copies un archivo `.txt` de otra carpeta: cada sistema tiene un formato distinto.

## Funciones principales

`posicion(), agregar(), movimiento(), listar(), cargar(), guardar()`.

Para estudiar el código, comienza por `main()`, observa el `switch`, sigue la llamada a cada función y revisa dónde se utiliza `fstream` y el modo `ios::in`, `ios::out` o `ios::app`.

## Cómo compilar

Desde la terminal situada en esta carpeta, en **Windows con g++**:

```bash
g++ -std=c++17 02_Inventario_Almacen.cpp -o Programa.exe
./Programa.exe
```

En **Mac con clang++**:

```bash
clang++ -std=c++17 02_Inventario_Almacen.cpp -o Programa
./Programa
```

El `.txt` se lee o guarda en el **directorio de trabajo actual**. Ejecuta desde esta carpeta para no mezclar datos de otros simulacros.

## Prueba práctica paso a paso

Registrar P1 Cuaderno, RD$50, 5 unidades; reponer 4; despachar 2; verificar stock de 7 al reiniciar.

Realiza una segunda ejecución cuando se indique para verificar que la información se conserva en el archivo. Puedes abrir los `.txt` en Bloc de notas o VS Code para ver el formato.

## Una ampliación que también podrían pedir

Agregar alerta de stock bajo, aplicar descuentos, impedir códigos duplicados.

## Cómo convertirlo en respuesta de examen

1. Lee el enunciado y subraya las entradas, cálculos y salidas solicitados.
2. Identifica las funciones que se relacionan con el ejercicio.
3. Conserva un solo `main()`; no pegues dos programas completos juntos.
4. Cambia nombres de variables, mensajes y validaciones según lo pedido.
5. Compila, ejecuta un caso normal y otro inválido, y comprueba el archivo si lo hay.

**Importante:** las tarifas, porcentajes, claves de demostración y capacidades son ficticios cuando el ejercicio lo indica. Estos sistemas son educativos y no deben utilizarse para administrar información real sensible.
