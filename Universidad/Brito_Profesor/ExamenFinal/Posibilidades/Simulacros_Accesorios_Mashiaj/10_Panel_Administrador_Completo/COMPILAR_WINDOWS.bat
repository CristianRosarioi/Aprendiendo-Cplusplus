@echo off
g++ -std=c++17 10_Panel_Administrador_Completo.cpp -o AdminMashiaj.exe
if errorlevel 1 (
  echo Hubo un error de compilacion.
  pause
  exit /b 1
)
AdminMashiaj.exe
pause
