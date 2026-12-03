# SIMULACRO 16 - Historial de cambios de precios realizados por el Dueno

Versión **completa e independiente** basada en la etapa 6, con inventario del simulacro 10.

**Para Windows:**
```bat
g++ -std=c++17 16_Historial_Cambios_Precios.cpp -o Programa.exe
.\Programa.exe
```

Para Mac: cambia `system("cls")` por `system("clear")` (las versiones con inventario ya detectan el sistema).

Usuarios de prueba (solo para esta carpeta): `DuenoDemo / 1234` (Dueno) y `VendedorDemo / 5678` (Vendedor).

**Recuerda:** los .txt de esta carpeta son datos de prueba. No los mezcles con tus datos reales. Ejecuta desde esta carpeta para que encuentre `menu.txt` y `usuarios.txt`. `ventas.txt` se creará al registrar ventas.

La administracion de productos procede de la version 10. Solo el Dueno puede cambiar precios. Cada cambio agrega una linea en precios_historial.txt y actualiza menu.txt.
