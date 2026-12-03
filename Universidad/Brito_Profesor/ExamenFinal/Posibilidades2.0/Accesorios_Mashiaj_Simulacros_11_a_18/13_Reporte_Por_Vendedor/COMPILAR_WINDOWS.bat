@echo off
g++ -std=c++17 13_Reporte_Por_Vendedor.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
