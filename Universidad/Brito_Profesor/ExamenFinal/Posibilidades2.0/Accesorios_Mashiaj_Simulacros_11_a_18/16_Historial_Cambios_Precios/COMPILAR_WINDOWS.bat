@echo off
g++ -std=c++17 16_Historial_Cambios_Precios.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
