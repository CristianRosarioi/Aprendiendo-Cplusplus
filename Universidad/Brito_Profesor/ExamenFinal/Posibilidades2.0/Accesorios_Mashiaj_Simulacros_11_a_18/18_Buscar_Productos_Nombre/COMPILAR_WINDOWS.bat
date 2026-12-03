@echo off
g++ -std=c++17 18_Buscar_Productos_Nombre.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
