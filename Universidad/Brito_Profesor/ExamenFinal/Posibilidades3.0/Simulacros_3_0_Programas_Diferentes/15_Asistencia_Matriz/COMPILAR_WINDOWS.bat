@echo off
cd /d "%~dp0"
g++ -std=c++17 "15_Asistencia_Matriz.cpp" -o "Programa.exe"
if errorlevel 1 (
  echo Error de compilacion. Comprueba que g++ este instalado.
  pause
  exit /b 1
)
echo ==== EJECUTANDO ====
"Programa.exe"
pause
