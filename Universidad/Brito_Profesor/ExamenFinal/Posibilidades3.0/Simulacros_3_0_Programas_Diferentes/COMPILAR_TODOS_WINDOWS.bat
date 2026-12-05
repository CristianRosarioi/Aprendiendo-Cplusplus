@echo off
cd /d "%~dp0"
for /d %%D in (*) do (
  for %%F in ("%%D\*.cpp") do (
    echo Compilando %%F
    g++ -std=c++17 "%%F" -o "%%D\Programa.exe"
  )
)
echo Finalizado.
pause
