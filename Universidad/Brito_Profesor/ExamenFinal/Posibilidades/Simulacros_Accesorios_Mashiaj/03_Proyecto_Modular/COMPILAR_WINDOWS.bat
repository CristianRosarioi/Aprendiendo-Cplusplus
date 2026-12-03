@echo off
g++ -std=c++17 main.cpp usuarios.cpp productos.cpp ventas.cpp facturas.cpp clientes.cpp -o AccMash_Modular.exe
if errorlevel 1 pause
