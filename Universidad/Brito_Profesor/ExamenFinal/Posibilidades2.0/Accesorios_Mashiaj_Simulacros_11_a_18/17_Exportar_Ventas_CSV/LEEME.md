# SIMULACRO 17 - Exportar ventas a CSV para Excel

Versión **completa e independiente** basada en la etapa 6.

**Para Windows:**
```bat
g++ -std=c++17 17_Exportar_Ventas_CSV.cpp -o Programa.exe
.\Programa.exe
```

Para Mac: cambia `system("cls")` por `system("clear")` (las versiones con inventario ya detectan el sistema).

Usuarios de prueba (solo para esta carpeta): `DuenoDemo / 1234` (Dueno) y `VendedorDemo / 5678` (Vendedor).

**Recuerda:** los .txt de esta carpeta son datos de prueba. No los mezcles con tus datos reales. Ejecuta desde esta carpeta para que encuentre `menu.txt` y `usuarios.txt`. `ventas.txt` se creará al registrar ventas.

El CSV usa punto y coma y protege campos con comillas. El .txt original se conserva. Requiere el formato de anchos fijos de la etapa 6.
