# Guía rápida: ¿qué archivo abro si el profesor pide...?

| Si pide... | Revisa primero | Funciones / concepto |
|---|---|---|
| Registrar personas con notas y promedios | 01 Estudiantes | `registrar`, `promedio`, `guardar` |
| Actualizar cantidades o precios | 02 Inventario | `movimiento`, `guardar` |
| Inicio de sesión con 3 intentos, saldo o retiro | 03 Cajero | `iniciarSesion`, `retirar`, `transferir` |
| Buscar nombres y eliminar registros | 04 Contactos | `buscar`, `eliminar` |
| Horas extra, porcentajes y sueldos | 05 Nómina | `sueldoBruto`, `sueldoNeto` |
| Prestar/devolver recursos disponibles | 06 Biblioteca | `movimiento` |
| Reservar/liberar habitaciones | 07 Hotel | `reservar`, `salida` |
| Asignar numeración y evitar horarios duplicados | 08 Citas | `agendar`, `cancelar` |
| Matrices de asientos, filas y columnas | 09 Cine | `asientos[FILAS][COLUMNAS]` |
| Control de parqueo y tiempos | 10 Parqueo | `entrada`, `salida` |
| Vector que crece y ordenación | 11 Torneo | `push_back`, `clasificacion` |
| Contadores y porcentajes | 12 Encuesta | `votos[]`, `reporte` |
| Tarifas por rangos y facturas acumuladas | 13 Electricidad | `calcularConsumo`, `ios::app` |
| Cupos, matrículas y materias | 14 Cursos | `inscribir`, `retirar` |
| Matriz de asistencia y ciclos anidados | 15 Asistencia | `asistencia[i][j]` |
| `new[]`, `delete[]`, punteros y ordenamiento | 16 Puntajes | `*(p+i)`, `ordenar` |

## Cómo reutilizar un fragmento en otro programa

1. Ubica las `#include` necesarias al principio.
2. Copia el prototipo de la función antes de `main()` o coloca la función completa antes de `main()`.
3. Comprueba si la función utiliza un arreglo o variable global y declara lo necesario.
4. Copia la llamada apropiada desde `main()`; no copies un segundo `main()`.
5. Si usas `fstream`, conserva el formato de registros que escribe y lee el propio código.
6. Compila y haz una prueba de entrada correcta y otra incorrecta.

## Recordatorios de archivos

```cpp
fstream archivo("datos.txt", ios::in);   // Leer
fstream archivo2("datos2.txt", ios::out); // Reemplazar
fstream archivo3("datos3.txt", ios::app); // Agregar al final
```

**Precaución:** `ios::out` sobrescribe el archivo. Haz copias de los `.txt` que quieras conservar.

## Recordatorios de memoria dinámica

```cpp
int cantidad = 5;
int *valores = new int[cantidad];
valores[0] = 10;
cout << *(valores + 0);
delete[] valores;
```

El programa 16 muestra el proceso completo, con funciones y ordenamiento.
