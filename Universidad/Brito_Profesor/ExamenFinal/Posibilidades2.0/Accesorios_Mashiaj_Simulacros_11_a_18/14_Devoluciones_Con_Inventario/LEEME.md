# SIMULACRO 14 - Devoluciones de productos con historial detallado

Versión **completa e independiente** basada en la etapa 6, con inventario del simulacro 10.

**Para Windows:**
```bat
g++ -std=c++17 14_Devoluciones_Con_Inventario.cpp -o Programa.exe
.\Programa.exe
```

Para Mac: cambia `system("cls")` por `system("clear")` (las versiones con inventario ya detectan el sistema).

Usuarios de prueba (solo para esta carpeta): `DuenoDemo / 1234` (Dueno) y `VendedorDemo / 5678` (Vendedor).

**Recuerda:** los .txt de esta carpeta son datos de prueba. No los mezcles con tus datos reales. Ejecuta desde esta carpeta para que encuentre `menu.txt` y `usuarios.txt`. `ventas.txt` se creará al registrar ventas.

Esta version usa la base de la version 10 (inventario) para descontar stock en ventas y devolverlo con devoluciones. Crea detalle_ventas.txt (cada producto vendido) y devoluciones.txt. Los reportes de ventas.txt no restan devoluciones: se muestran por separado. Los productos borrados del catalogo no se pueden devolver automaticamente. No ejecutar simultaneamente dos copias.
