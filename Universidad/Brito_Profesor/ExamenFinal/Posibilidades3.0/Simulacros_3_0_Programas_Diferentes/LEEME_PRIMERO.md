# SIMULACROS 3.0 — Programas diferentes para el examen final de C++

Este paquete contiene **16 sistemas independientes**, cada uno con un programa `.cpp` completo y su propio `main()`; no son versiones de la perfumería Accesorios Mashiaj.

Son **posibilidades de práctica**: no conocemos el enunciado real que pondrá el profesor. Se eligieron para repasar lo trabajado en Introducción a la Programación de la UASD: funciones, `for`, `while`, `do-while`, `switch`, `if/else`, `struct`, arreglos, vectores, matrices, punteros, memoria dinámica y archivos con `<fstream>`.

## Índice de los programas

| Carpeta | Sistema | Herramienta más importante |
|---|---|---|
| `01_...` | Sistema de estudiantes y notas | struct |
| `02_...` | Inventario de almacén | struct |
| `03_...` | Cajero automático | struct |
| `04_...` | Agenda de contactos | struct |
| `05_...` | Nómina de empleados | struct |
| `06_...` | Biblioteca y préstamos | struct |
| `07_...` | Reservas de hotel | arreglos |
| `08_...` | Citas médicas | struct |
| `09_...` | Venta de entradas al cine | matriz 5x6 |
| `10_...` | Control de parqueo | struct |
| `11_...` | Torneo con vectores | vector<Jugador> |
| `12_...` | Encuesta de preferencias | arreglo contador |
| `13_...` | Facturación de electricidad | funciones con return |
| `14_...` | Inscripción a cursos | arreglos de struct |
| `15_...` | Control de asistencia con matriz | matriz 5x5 |
| `16_...` | Análisis de puntajes con punteros | punteros |


## Pasos para usar desde tu USB

1. Descomprime el ZIP completo. **No muevas todos los `.cpp` a una sola carpeta**, porque cada uno tiene su propio `main()` y cada sistema usa distintos archivos de datos.
2. Abre una carpeta de práctica (por ejemplo, `01_Estudiantes_Notas`).
3. Abre una terminal en esa carpeta, o entra allí desde VS Code.
4. Compila con `g++ -std=c++17 NombreDelArchivo.cpp -o Programa.exe` y ejecuta `./Programa.exe`. También puedes usar `COMPILAR_WINDOWS.bat` si tienes `g++` configurado en Windows.
5. Lee `LEEME.md` de la carpeta. Haz los ejercicios, cierra el programa y vuelve a abrirlo para verificar los datos guardados.

### En macOS

```bash
clang++ -std=c++17 NombreDelArchivo.cpp -o Programa
./Programa
```

### En la universidad

Los ejemplos se probaron con **g++ C++17**. Si el laboratorio utiliza el antiguo **Borland BCC55**, puede haber diferencias de compatibilidad de compilador; no asumas que acepta exactamente las mismas opciones de compilación. Prueba de antemano el compilador permitido y usa los comandos indicados por el profesor.

## Lo más importante para el examen

- Lee el `main()` y localiza el `switch` que decide las opciones.
- Reconoce el propósito de cada función y sus parámetros.
- Diferencia arreglos fijos, `vector` y arreglos dinámicos creados con `new[]`.
- Recuerda: `ios::in` lee; `ios::out` sobrescribe; `ios::app` agrega registros.
- Las funciones que devuelven un resultado usan `return`; las `void` realizan una tarea sin devolver valor.
- Antes de copiar código, identifica si necesitas nuevos prototipos, variables y librerías.
- No combines dos `main()` ni compartas archivos de texto entre ejercicios distintos.

## Limitaciones de los ejemplos

Son simulacros didácticos, no soluciones de producción. Las validaciones cubren principalmente rangos numéricos y casos habituales; introducir letras donde se esperan números puede necesitar tratamiento adicional con `cin.clear()` y `cin.ignore()`. Algunos sistemas usan tarifas ficticias, fechas ingresadas manualmente y contraseñas de prueba. No los uses para guardar datos personales o financieros reales.

Consulta también `GUIA_BUSQUEDA_RAPIDA.md` y `ENUNCIADOS_PARA_PRACTICAR.md`.
