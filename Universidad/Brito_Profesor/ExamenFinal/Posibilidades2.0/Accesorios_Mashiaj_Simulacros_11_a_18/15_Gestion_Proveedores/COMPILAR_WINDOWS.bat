@echo off
g++ -std=c++17 15_Gestion_Proveedores.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
