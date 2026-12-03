@echo off
g++ -std=c++17 12_Cierre_Caja_Diario.cpp -o Programa.exe
if errorlevel 1 pause & exit /b 1
Programa.exe
pause
