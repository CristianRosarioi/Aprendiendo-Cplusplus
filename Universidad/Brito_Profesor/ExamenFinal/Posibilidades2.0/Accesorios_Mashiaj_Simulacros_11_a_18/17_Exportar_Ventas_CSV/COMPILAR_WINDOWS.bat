@echo off
g++ -std=c++17 17_Exportar_Ventas_CSV.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
