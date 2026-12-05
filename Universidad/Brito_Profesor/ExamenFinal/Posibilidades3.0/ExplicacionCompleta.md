# **Simulacros 3.0 — 16 programas diferentes en C++**

¡Listo! 💪 Ahora tenemos un tercer paquete de preparación para el examen final del profesor Brito, pero esta vez **no son modificaciones de Accesorios Mashiaj**: son 16 programas completamente diferentes que utilizan los fundamentos que hemos estudiado.

Cada programa tiene su propio `main()`, funciones, comentarios y documentación. También incorporé ejemplos con arreglos, `struct`, vectores, matrices, punteros, `switch`, ciclos y archivos.

**Simulacros 3.0 — Paquete completo**

16 programas .cpp, documentación y guías de compilación

Descargar carpeta completa (.zip)

## **Los 16 programas incluidos**

| N.º | Programa                       | Lo que practicarás                                    |
| --- | ------------------------------ | ----------------------------------------------------- |
| 01  | Sistema de estudiantes y notas | `struct`, arreglos, promedios, búsqueda               |
| 02  | Inventario de almacén          | Productos, precios, existencias y archivos            |
| 03  | Cajero automático              | Inicio de sesión, depósitos, retiros y transferencias |
| 04  | Agenda de contactos            | Registrar, buscar y eliminar                          |
| 05  | Nómina de empleados            | Salarios, horas extra y descuentos                    |
| 06  | Biblioteca                     | Registrar, prestar y devolver libros                  |
| 07  | Reservaciones de hotel         | Habitaciones, huéspedes y cálculos                    |
| 08  | Sistema de citas médicas       | Registrar, consultar y cancelar citas                 |
| 09  | Venta de entradas de cine      | Matrices, selección de asientos                       |
| 10  | Control de parqueo             | Vehículos, horas y cobros                             |
| 11  | Torneo de jugadores            | `vector`, puntos y ordenamiento                       |
| 12  | Encuesta de preferencias       | Contadores y porcentajes                              |
| 13  | Facturación de electricidad    | Condicionales, cálculos e historial                   |
| 14  | Inscripción universitaria      | Materias, cupos y estudiantes                         |
| 15  | Control de asistencia          | Matrices y ciclos anidados                            |
| 16  | Análisis de puntajes           | Punteros, `new[]`, `delete[]` y ordenamiento          |

## **¿Cómo está organizada la carpeta?**

Cada programa está separado para que puedas compilarlo sin interferir con los demás.

```
Simulacros_3_0_Programas_Diferentes/
│
├── 01_Estudiantes_Notas/
│   ├── 01_Estudiantes_Notas.cpp
│   ├── LEEME.md
│   └── COMPILAR_WINDOWS.bat
│
├── 02_Inventario_Almacen/
│   ├── 02_Inventario_Almacen.cpp
│   ├── LEEME.md
│   └── COMPILAR_WINDOWS.bat
│
├── 03_Cajero_Automatico/
│   └── ...
│
├── ... carpetas 04 a 15 ...
│
├── 16_Puntajes_Punteros/
│   ├── 16_Puntajes_Punteros.cpp
│   ├── LEEME.md
│   └── COMPILAR_WINDOWS.bat
│
├── LEEME_PRIMERO.md
├── GUIA_BUSQUEDA_RAPIDA.md
├── ENUNCIADOS_PARA_PRACTICAR.md
├── MAPA_DE_TEMAS.md
└── REPORTE_DE_PRUEBAS.md
```

## **Documentación que preparé**

Cada programa tiene un `LEEME.md` que explica el posible enunciado del examen, las funciones principales, los conceptos utilizados, cómo compilarlo, cómo probarlo y qué otras modificaciones podría pedir el profesor.

Además, puedes consultar directamente:

Guía principal de los 16 programas

Guía para encontrar funciones rápidamente

16 enunciados para practicar como examen

Mapa de programas por tema

## **Cómo utilizarlos en el laboratorio**

Entras a la carpeta del programa que quieras ejecutar y lo compilas. Por ejemplo, el sistema de estudiantes:

```
g++ -std=c++17 01_Estudiantes_Notas.cpp -o Estudiantes.exe
./Estudiantes.exe
```

También incluí un archivo `COMPILAR_WINDOWS.bat` para facilitar la compilación en Windows si tienes `g++` instalado.

Los programas utilizan bibliotecas estándar y no necesitan Internet. Se probaron con GCC C++17; si la universidad utiliza Borland BCC55, conviene verificar previamente su compatibilidad.

## **Pruebas realizadas**

**16 de 16 programas compilaron y superaron las pruebas principales de ejecución.**

Probé registros, consultas, cálculos y, donde corresponde, que los datos se conserven después de cerrar y volver a ejecutar el programa. Esto no sustituye probar cada posible entrada inválida.

## **Mi recomendación para prepararte**

Yo empezaría con **estudiantes, inventario y cajero automático**, porque combinan muchas de las cosas que ya hemos utilizado en Accesorios Mashiaj.

Después practicaría el cine y el torneo, para reforzar matrices y vectores. Por último, dedicaría tiempo al programa 16, porque trabaja específicamente con punteros y memoria dinámica.

Con este paquete ya tenemos tres grupos de preparación:

- **1.0:** Posibles ampliaciones de Accesorios Mashiaj.
- **2.0:** Funcionalidades administrativas y ejercicios adicionales del proyecto.
- **3.0:** Programas completamente diferentes, por si el profesor cambia de ejercicio en el examen.

**Guarda el ZIP completo en tu USB y mantén cada proyecto en su carpeta.** Así tendrás programas de referencia y sus explicaciones, organizados por tema, para estudiar y adaptar únicamente lo que permita el profesor durante el examen.