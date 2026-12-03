¡Listo! 💪 Preparé un **paquete de práctica para el examen final de Introducción a la Programación**, utilizando nuestra última versión de **Accesorios Mashiaj — Etapa 6**.

Hice las cuatro posibilidades que me pediste y agregué cinco más que considero bastante probables. Cada posibilidad tiene su propio código completo, con comentarios que identifican las partes nuevas, para que puedas estudiar y copiar las funciones necesarias durante el examen.

**Compilé todas las versiones con C++17 y probé las funcionalidades principales.**

## **1. Descarga todo el material**

Paquete completo de simulacros

Etapa 6 original + 9 posibilidades + archivos de práctica + guía

Descargar todos los simulacros (.zip)⁠

Proyecto modular por separado

Etapa 6 dividida en archivos .cpp y .h

Descargar proyecto modular (.zip)⁠

## **2. Todas las posibilidades que preparé**

| N.º | Posibilidad                                | Código completo            |
| --- | ------------------------------------------ | -------------------------- |
| 1   | Permisos de dueño y vendedor               | 01_Permisos.cpp⁠           |
| 2   | Máximo 3 intentos de contraseña            | 02_Tres_Intentos.cpp⁠      |
| 3   | Proyecto dividido en módulos               | Descargar carpeta⁠         |
| 4   | Dueño agrega, modifica y elimina productos | 04_Editar_Productos.cpp⁠   |
| 5   | Buscar una venta por número de recibo      | 05_Buscar_Recibo.cpp⁠      |
| 6   | Reporte de ventas y dinero recaudado       | 06_Reporte_Ventas.cpp⁠     |
| 7   | Realizar varias ventas sin cerrar sesión   | 07_Varias_Ventas.cpp⁠      |
| 8   | Buscar clientes registrados                | 08_Buscar_Clientes.cpp⁠    |
| 9   | Guardar historial completo de facturas     | 09_Historial_Facturas.cpp⁠ |

Todas son **versiones independientes** basadas en la etapa 6. No mezclé las nueve funcionalidades en un solo programa.

## **3. Cómo funcionan las cuatro que me pediste**

### **Posibilidad 1 — Permisos diferentes**

El vendedor puede realizar ventas, pero no consultar el historial general. El dueño puede hacer ambas cosas.

La condición principal es:

```cpp
if (perfilActivo == "Dueno") {
    consultarVentas();
} else {
    cout << "Acceso denegado: solo el Dueno puede consultar ventas.";
}
```

Se utiliza la variable `perfilActivo` que ya tenemos desde la etapa 6.

### **Posibilidad 2 — Tres intentos**

El programa solicita usuario y contraseña hasta tres veces.

```cpp
for (int intento = 1; intento <= 3; intento++) {
    // Pedir usuario y contrasena
    // Consultar usuarios.txt
    // Validar los datos
}
```

Si el usuario se equivoca tres veces, aparece:

```cpp
Ha agotado los 3 intentos. Acceso bloqueado.
El programa finalizara.
```

Si introduce los datos correctos en cualquiera de los tres intentos, entra normalmente a la perfumería.

### **Posibilidad 3 — Proyecto dividido en módulos**

Esta la preparé exactamente como querías: **una carpeta que contiene todas las partes del programa separadas**.

**03_Proyecto_Modular/**

main.cpp

Ejecuta y coordina el programa

usuarios.cpp / usuarios.h

Inicio de sesión y perfiles

productos.cpp / productos.h

Menú y productos

ventas.cpp / ventas.h

Ventas, numeración, fecha e ITBIS

facturas.cpp / facturas.h

Factura en pantalla y archivo

clientes.cpp / clientes.h

Guarda datos de los clientes

datos.h

Variables compartidas

GuardarUsuario.cpp

Registro independiente de usuarios

menu.txt / usuarios.txt

Datos para practicar

COMPILAR_WINDOWS.bat

Comando de compilación

Para compilar el programa modular debes incluir todos los `.cpp` que componen la aplicación:

```cpp
g++ -std=c++17 main.cpp usuarios.cpp productos.cpp ventas.cpp facturas.cpp clientes.cpp -o AccMash_Modular.exe
```

`GuardarUsuario.cpp` se compila aparte porque tiene su propio `main()`.

**Esta versión conserva la funcionalidad original de la etapa 6.** Su objetivo es practicar cómo separar las funciones, sin agregar los cambios de las otras posibilidades.

### **Posibilidad 4 — Administrar productos**

Solo el dueño puede entrar en este menú:

```cpp
===== ADMINISTRAR PRODUCTOS =====

1. Agregar producto
2. Cambiar precio
3. Eliminar producto
4. Ver productos
0. Volver
```

Por ejemplo, puede agregar:

```cpp
Nombre del nuevo perfume: Hugo Boss 3.4 oz
Precio: 4500
```

El programa agrega el producto al arreglo y actualiza `menu.txt`. Si modifica un precio o elimina un perfume, también guarda el cambio.

No utilizamos bases de datos ni librerías avanzadas: simplemente arreglos, `fstream`, funciones y ciclos.

Aquí llamamos inventario al **catálogo de productos y precios**. Todavía no estamos controlando las unidades disponibles de cada perfume.

## **4. Otras posibilidades que agregué**

**Buscar un recibo:** el usuario escribe el número y el programa busca la venta correspondiente en `ventas.txt`.

**Reporte de ventas:** el dueño puede ver cuántas ventas se han registrado y cuánto dinero se ha recaudado, con ITBIS incluido.

**Varias ventas por sesión:** después de generar una factura, el programa pregunta si deseas registrar otra compra. No es necesario volver a introducir usuario y contraseña.

**Buscar clientes:** permite consultar un nombre registrado en `cliente.txt` y mostrar su teléfono.

**Historial de facturas:** utiliza `ios::app` para conservar las facturas completas en `recibo.txt`, en lugar de reemplazar la anterior. La numeración sigue funcionando mediante `ventas.txt`.

## **5. Cómo practicar y utilizar las versiones**

Cada carpeta contiene su propio `menu.txt` y un `usuarios.txt` con dos cuentas ficticias para las pruebas.

| Usuario        | Contraseña | Perfil   |
| -------------- | ---------- | -------- |
| `DuenoDemo`    | `1234`     | Dueno    |
| `VendedorDemo` | `5678`     | Vendedor |

Abre la terminal dentro de la carpeta de la versión que quieras probar y compila su `.cpp`. Por ejemplo:

```cpp
g++ -std=c++17 02_Tres_Intentos_Login.cpp -o Programa.exe
./Programa.exe
```

En Windows funciona `system("cls")`. Si pruebas una versión en tu Mac, cambia esa instrucción por `system("clear")`.

**No reemplaces tus archivos reales con los datos de prueba.** Cada versión debe ejecutarse en su propia carpeta para evitar mezclar los historiales de ventas.

También te dejé estas dos guías:

Leer instrucciones de todos los simulacros⁠

Guía para identificar y copiar funciones⁠

## **6. Lo que te recomiendo estudiar primero**

Yo daría prioridad a **tres posibilidades**: los tres intentos de contraseña, la administración del menú por parte del dueño y la división del proyecto en módulos.

Las dos primeras requieren modificar funciones y agregar condiciones que ya conoces. La tercera exige entender cómo se relacionan los archivos `.h`, los `.cpp` y el `main()`.

Recuerda que durante el examen no debes copiar dos programas completos uno debajo del otro, porque terminarías con dos funciones `main()`. Debes elegir la versión más parecida al enunciado y trasladar únicamente las funciones, prototipos y cambios que necesites.

**Ya tienes una buena colección de referencias para llevar en el USB**, con el código completo y las modificaciones señaladas. Así puedes concentrarte en entender la lógica y adaptarla a lo que realmente pida el profesor.