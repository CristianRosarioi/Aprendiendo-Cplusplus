# Guia corta: en que parte copiar cada mejora

Cada posibilidad tiene comentarios `NUEVO` y `CAMBIO` para ubicar los fragmentos.

1. **Permisos:** copiar `consultarVentas()`, agregar su prototipo y añadir el menu de permisos al inicio del `main()` despues de mostrar el perfil. La condicion es `perfilActivo == "Dueno"`.
2. **Tres intentos:** reemplazar `validarUsuario()` por la version con `for (int intento = 1; intento <= 3; intento++)`. No cambia ninguna otra funcion.
3. **Modular:** no se copia una funcion suelta; compilar `main.cpp`, `usuarios.cpp`, `productos.cpp`, `ventas.cpp`, `facturas.cpp` y `clientes.cpp` todos juntos. Los `.h` declaran funciones y datos.
4. **Catalogo editable:** agregar los prototipos `guardarMenuArchivo()` y `administrarProductos()`, añadir ambas funciones y el menu de dueño al comienzo de `main()`.
5. **Buscar recibo:** agregar el prototipo y la funcion `buscarVentaPorRecibo()` y la opcion de consulta en `main()`.
6. **Reporte de ventas:** agregar `reporteVentas()` y una opcion protegida con perfil Dueno.
7. **Varias ventas:** convertir el `main()` original en `realizarUnaVenta()` y crear un `main()` nuevo que valida una sola vez y repite ventas.
8. **Buscar clientes:** agregar `buscarCliente()` y una opcion para llamarla en el `main()`.
9. **Historial facturas:** en `guardarRecibo()` cambiar solamente `fstream archivo("recibo.txt", ios::out);` por `fstream archivo("recibo.txt", ios::app);`.

**Recomendacion:** durante el examen elige la version mas parecida al enunciado y adapta solo lo necesario. No mezcles todas las versiones a la vez.
