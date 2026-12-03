@echo off
g++ -std=c++17 14_Devoluciones_Con_Inventario.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
