# Reporte de revisión — Simulacros 3.0

Se compiló cada uno de los 16 archivos `.cpp` por separado con:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic archivo.cpp -o Programa
```

Se ejecutaron pruebas automáticas con entradas de ejemplo y se revisó la salida. Cuando el programa guardaba datos en un archivo, se cerró y ejecutó otra vez para verificar la lectura.

| Programa | Compila | Prueba de ejecución |
|---|---|---|
| 01 Estudiantes | Sí | Alta, promedio y reapertura |
| 02 Almacén | Sí | Alta, reposición, despacho y stock persistente |
| 03 Cajero | Sí | Entrada, depósito, retiro, transferencia y saldos persistentes |
| 04 Contactos | Sí | Alta, búsqueda y lectura persistente |
| 05 Nómina | Sí | Cálculo de horas extra y neto |
| 06 Biblioteca | Sí | Alta, préstamo, devolución y reapertura |
| 07 Hotel | Sí | Entrada, cobro y salida |
| 08 Citas | Sí | Agendar, listar, consultar al reiniciar |
| 09 Cine | Sí | Compra y ocupación de asientos persistente |
| 10 Parqueo | Sí | Entrada, salida, cobro y total persistente |
| 11 Vectores | Sí | Registro, puntos y clasificación ordenada |
| 12 Encuesta | Sí | Conteo, porcentaje y persistencia |
| 13 Electricidad | Sí | Cálculo por tramo y consulta de historial |
| 14 Inscripciones | Sí | Inscripción, consulta y reapertura |
| 15 Matriz asistencia | Sí | Registro de un día y total de presentes |
| 16 Punteros | Sí | Promedio, extremos, ordenamiento y guardar |

**Alcance:** estas pruebas cubren recorridos representativos; no demuestran ausencia de todos los errores. Se compiló con GCC C++17, no con Borland BCC55. Las entradas alfabéticas cuando el programa espera un número necesitan validación adicional si el profesor la exige. No uses datos personales o contraseñas reales para estos ejercicios.
