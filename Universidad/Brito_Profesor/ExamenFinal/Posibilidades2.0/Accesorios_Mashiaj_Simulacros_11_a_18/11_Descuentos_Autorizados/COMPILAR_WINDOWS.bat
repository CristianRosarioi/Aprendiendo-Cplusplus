@echo off
g++ -std=c++17 11_Descuentos_Autorizados.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
