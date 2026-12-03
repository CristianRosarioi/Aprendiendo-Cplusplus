# SIMULACRO 18 - Buscar perfumes por nombre

Versión **completa e independiente** basada en la etapa 6.

**Para Windows:**
```bat
g++ -std=c++17 18_Buscar_Productos_Nombre.cpp -o Programa.exe
.\Programa.exe
```

Para Mac: cambia `system("cls")` por `system("clear")` (las versiones con inventario ya detectan el sistema).

Usuarios de prueba (solo para esta carpeta): `DuenoDemo / 1234` (Dueno) y `VendedorDemo / 5678` (Vendedor).

**Recuerda:** los .txt de esta carpeta son datos de prueba. No los mezcles con tus datos reales. Ejecuta desde esta carpeta para que encuentre `menu.txt` y `usuarios.txt`. `ventas.txt` se creará al registrar ventas.

La busqueda acepta coincidencias parciales ignorando mayusculas/minusculas para letras sin tildes. Luego se puede seguir comprando con el menu original.
