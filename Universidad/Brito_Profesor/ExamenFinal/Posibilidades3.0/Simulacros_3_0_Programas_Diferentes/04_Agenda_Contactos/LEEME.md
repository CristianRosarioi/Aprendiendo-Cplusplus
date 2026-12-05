# Simulacro 04 — Agenda de contactos

## ¿Qué podría pedir el profesor?

> Desarrolle un programa en C++ que permita lo siguiente: Guardar contactos con nombre, teléfono y correo. Buscar por parte del nombre y eliminar desplazando los elementos del arreglo.

Este es **un programa completo independiente**, no una modificación de Accesorios Mashiaj. Es un ejercicio de práctica, no un examen real confirmado.

## Temas que practicas

struct, arreglos, getline, búsqueda con string::find, eliminación, fstream.

Se utiliza únicamente programación introductoria: variables, condicionales, funciones, ciclos, arreglos o vectores según el caso, y archivos de texto cuando corresponde. No necesitas bases de datos, clases con métodos ni bibliotecas externas.

## Archivos de esta carpeta

- `04_Agenda_Contactos.cpp` — código fuente con `main()` y funciones comentadas.
- `contactos.txt` — datos del programa. Se crea o actualiza automáticamente al usarlo.
- `COMPILAR_WINDOWS.bat` — compila y ejecuta con `g++` de MinGW en Windows.
- `LEEME.md` — esta explicación.

No copies un archivo `.txt` de otra carpeta: cada sistema tiene un formato distinto.

## Funciones principales

`registrar(), listar(), buscar(), eliminar(), cargar(), guardar()`.

Para estudiar el código, comienza por `main()`, observa el `switch`, sigue la llamada a cada función y revisa dónde se utiliza `fstream` y el modo `ios::in`, `ios::out` o `ios::app`.

## Cómo compilar

Desde la terminal situada en esta carpeta, en **Windows con g++**:

```bash
g++ -std=c++17 04_Agenda_Contactos.cpp -o Programa.exe
./Programa.exe
```

En **Mac con clang++**:

```bash
clang++ -std=c++17 04_Agenda_Contactos.cpp -o Programa
./Programa
```

El `.txt` se lee o guarda en el **directorio de trabajo actual**. Ejecuta desde esta carpeta para no mezclar datos de otros simulacros.

## Prueba práctica paso a paso

Registrar Ana María con teléfono y correo. Buscar Ana, eliminar el contacto y comprobar que el archivo ya no lo contiene.

Realiza una segunda ejecución cuando se indique para verificar que la información se conserva en el archivo. Puedes abrir los `.txt` en Bloc de notas o VS Code para ver el formato.

## Una ampliación que también podrían pedir

Modificar teléfonos, ordenar alfabéticamente, contar contactos.

## Cómo convertirlo en respuesta de examen

1. Lee el enunciado y subraya las entradas, cálculos y salidas solicitados.
2. Identifica las funciones que se relacionan con el ejercicio.
3. Conserva un solo `main()`; no pegues dos programas completos juntos.
4. Cambia nombres de variables, mensajes y validaciones según lo pedido.
5. Compila, ejecuta un caso normal y otro inválido, y comprueba el archivo si lo hay.

**Importante:** las tarifas, porcentajes, claves de demostración y capacidades son ficticios cuando el ejercicio lo indica. Estos sistemas son educativos y no deben utilizarse para administrar información real sensible.
