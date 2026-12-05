# Simulacro escrito: 16 posibles enunciados prácticos

Intenta resolver cada uno **sin abrir su `.cpp`** durante los primeros minutos. Después compara con el programa correspondiente.

## 01. Sistema de estudiantes y notas

**Enunciado:** Registrar estudiantes con matrícula y tres calificaciones. Consultar por matrícula, listar quién aprobó y calcular el promedio general.

**Variación del profesor:** Agregar una cuarta nota, mostrar la nota mayor, ordenar los estudiantes por promedio.

**Pista de temas:** struct, arreglos, funciones, if/else, switch, promedio, fstream.

---

## 02. Inventario de almacén

**Enunciado:** Registrar artículos con código, nombre, precio y existencias. Reponer unidades, despachar y cambiar precios.

**Variación del profesor:** Agregar alerta de stock bajo, aplicar descuentos, impedir códigos duplicados.

**Pista de temas:** struct, arreglos, búsqueda, switch, validaciones, fstream.

---

## 03. Cajero automático

**Enunciado:** Autenticar una cuenta ficticia. Consultar saldo, depositar, retirar y transferir entre usuarios. Tres intentos de acceso.

**Variación del profesor:** Agregar historial de movimientos, cambio de clave, límite de retiro.

**Pista de temas:** struct, arreglo de cuentas, login, for, switch, fstream, operaciones.

---

## 04. Agenda de contactos

**Enunciado:** Guardar contactos con nombre, teléfono y correo. Buscar por parte del nombre y eliminar desplazando los elementos del arreglo.

**Variación del profesor:** Modificar teléfonos, ordenar alfabéticamente, contar contactos.

**Pista de temas:** struct, arreglos, getline, búsqueda con string::find, eliminación, fstream.

---

## 05. Nómina de empleados

**Enunciado:** Registrar empleados por código, tarifa por hora y horas trabajadas. Calcular horas extra, descuento ficticio de 5 % y sueldo neto.

**Variación del profesor:** Agregar bonos, pago quincenal, búsqueda por código.

**Pista de temas:** struct, funciones con return, arreglos, cálculos, setw, fstream.

---

## 06. Biblioteca y préstamos

**Enunciado:** Controlar títulos, autores, ejemplares disponibles y prestados. Prestar, devolver y buscar libros.

**Variación del profesor:** Registrar lectores, vencimientos, multas ficticias.

**Pista de temas:** struct, arreglos, búsqueda, contador, switch, fstream.

---

## 07. Reservas de hotel

**Enunciado:** Control sencillo de ocho habitaciones: habitaciones libres u ocupadas, entrada de huéspedes, cálculo de tarifa por noche y salida.

**Variación del profesor:** Agregar habitaciones por categoría, descuentos por noches o datos de documento del huésped.

**Pista de temas:** arreglos, struct, bool, funciones, switch, cálculo de noches, archivos.

---

## 08. Citas médicas

**Enunciado:** Registrar citas con número, nombre de paciente, médico, fecha y hora. Consultar, listar, evitar dos citas del mismo médico a la misma hora y cancelar.

**Variación del profesor:** Agregar especialidades, consultar horarios ocupados, cambiar citas.

**Pista de temas:** struct, arreglos, numeración consecutiva, búsqueda, switch, fstream.

---

## 09. Venta de entradas al cine

**Enunciado:** Representar la sala como matriz. Comprar o cancelar asientos y contar ocupados y libres.

**Variación del profesor:** Diferenciar precios para niños/adultos, varias salas, total cobrado real.

**Pista de temas:** matriz 5x6, for anidados, funciones, switch, archivos.

---

## 10. Control de parqueo

**Enunciado:** Administrar 12 espacios: registrar entrada por placa, calcular el cobro por horas introducidas y liberar el espacio.

**Variación del profesor:** Cobro por fracciones de hora, vehículos VIP, reportes de salida.

**Pista de temas:** struct, arreglo, búsqueda por placa, validación, switch, fstream.

---

## 11. Torneo con vectores

**Enunciado:** Registrar jugadores en un vector de tamaño variable, sumar puntos y ordenarlos por puntuación.

**Variación del profesor:** Registrar partidos ganados/perdidos, empates, filtro por nombre.

**Pista de temas:** vector<Jugador>, struct, push_back, size, bubble sort, fstream.

---

## 12. Encuesta de preferencias

**Enunciado:** Encuesta ficticia sobre transporte. Contabilizar respuestas y calcular porcentajes automáticamente.

**Variación del profesor:** Agregar más categorías, mostrar empates y total acumulado.

**Pista de temas:** arreglo contador, porcentajes, switch, if, archivos.

---

## 13. Facturación de electricidad

**Enunciado:** Calcular consumo entre dos lecturas, facturación por tramos ficticios y cargo fijo. Conservar cada factura en un historial.

**Variación del profesor:** Agregar fecha, búsqueda por contrato, descuentos por consumo.

**Pista de temas:** funciones con return, if/else, tarifas por tramos, ios::app, setw.

---

## 14. Inscripción a cursos

**Enunciado:** Inscribir estudiantes por matrícula en cuatro cursos con cupos limitados, consultar inscripciones y retirar materias.

**Variación del profesor:** Agregar profesores, horarios, choques de secciones, límite de materias.

**Pista de temas:** arreglos de struct, cupos, funciones, switch, archivos.

---

## 15. Control de asistencia con matriz

**Enunciado:** Registrar asistencia de cinco alumnos de lunes a viernes. Mostrar matriz y total de presentes por día.

**Variación del profesor:** Calcular porcentaje de asistencia por alumno y ausencias consecutivas.

**Pista de temas:** matriz 5x5, for anidados, contadores, switch, archivos.

---

## 16. Análisis de puntajes con punteros

**Enunciado:** Reservar dinámicamente N enteros, leer notas, calcular promedio, encontrar extremos, ordenar y guardar resultados.

**Variación del profesor:** Calcular moda, invertir un arreglo, redimensionarlo con new[] y delete[].

**Pista de temas:** punteros, new[], delete[], aritmética *(p+i), ordenamiento burbuja, fstream.

---

## Lista de comprobación antes de entregar un examen

- ¿El programa compila sin errores?
- ¿Cada función tiene su prototipo y definición?
- ¿El menú vuelve a mostrarse después de cada operación?
- ¿Las opciones inválidas reciben un mensaje?
- ¿Los cálculos tienen el resultado esperado?
- ¿Se cierran los archivos después de usarlos?
- ¿Se conservaron los registros anteriores cuando era obligatorio?
- ¿Se liberó con `delete[]` la memoria creada con `new[]`?
