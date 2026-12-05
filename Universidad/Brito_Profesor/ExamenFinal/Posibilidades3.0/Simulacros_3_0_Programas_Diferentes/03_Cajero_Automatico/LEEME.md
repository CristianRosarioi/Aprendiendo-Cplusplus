# Simulacro 03 — Cajero automático

## ¿Qué podría pedir el profesor?

> Desarrolle un programa en C++ que permita lo siguiente: Autenticar una cuenta ficticia. Consultar saldo, depositar, retirar y transferir entre usuarios. Tres intentos de acceso.

Este es **un programa completo independiente**, no una modificación de Accesorios Mashiaj. Es un ejercicio de práctica, no un examen real confirmado.

## Temas que practicas

struct, arreglo de cuentas, login, for, switch, fstream, operaciones.

Se utiliza únicamente programación introductoria: variables, condicionales, funciones, ciclos, arreglos o vectores según el caso, y archivos de texto cuando corresponde. No necesitas bases de datos, clases con métodos ni bibliotecas externas.

## Archivos de esta carpeta

- `03_Cajero_Automatico.cpp` — código fuente con `main()` y funciones comentadas.
- `cuentas.txt` — datos del programa. Se crea o actualiza automáticamente al usarlo.
- `COMPILAR_WINDOWS.bat` — compila y ejecuta con `g++` de MinGW en Windows.
- `LEEME.md` — esta explicación.

No copies un archivo `.txt` de otra carpeta: cada sistema tiene un formato distinto.

## Funciones principales

`iniciarSesion(), depositar(), retirar(), transferir(), cargar(), guardar()`.

Para estudiar el código, comienza por `main()`, observa el `switch`, sigue la llamada a cada función y revisa dónde se utiliza `fstream` y el modo `ios::in`, `ios::out` o `ios::app`.

## Cómo compilar

Desde la terminal situada en esta carpeta, en **Windows con g++**:

```bash
g++ -std=c++17 03_Cajero_Automatico.cpp -o Programa.exe
./Programa.exe
```

En **Mac con clang++**:

```bash
clang++ -std=c++17 03_Cajero_Automatico.cpp -o Programa
./Programa
```

El `.txt` se lee o guarda en el **directorio de trabajo actual**. Ejecuta desde esta carpeta para no mezclar datos de otros simulacros.

## Prueba práctica paso a paso

Entrar con ana / 1111, consultar saldo, depositar RD$100 y transferir a luis / 2222. Volver a abrir el programa y consultar el saldo.

Realiza una segunda ejecución cuando se indique para verificar que la información se conserva en el archivo. Puedes abrir los `.txt` en Bloc de notas o VS Code para ver el formato.

## Una ampliación que también podrían pedir

Agregar historial de movimientos, cambio de clave, límite de retiro.

## Cómo convertirlo en respuesta de examen

1. Lee el enunciado y subraya las entradas, cálculos y salidas solicitados.
2. Identifica las funciones que se relacionan con el ejercicio.
3. Conserva un solo `main()`; no pegues dos programas completos juntos.
4. Cambia nombres de variables, mensajes y validaciones según lo pedido.
5. Compila, ejecuta un caso normal y otro inválido, y comprueba el archivo si lo hay.

**Importante:** las tarifas, porcentajes, claves de demostración y capacidades son ficticios cuando el ejercicio lo indica. Estos sistemas son educativos y no deben utilizarse para administrar información real sensible.
