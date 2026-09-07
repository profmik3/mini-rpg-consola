@echo off
REM Compila el juego con g++ (MinGW). Ejecutar haciendo doble clic
REM o desde la terminal, parado en la carpeta del proyecto.

echo Compilando...
g++ -std=c++17 -Wall -Wextra -o mazmorra.exe src/*.cpp

if %errorlevel% neq 0 (
    echo.
    echo Hubo errores de compilacion.
    pause
    exit /b %errorlevel%
)

echo Listo: mazmorra.exe
echo Ejecutando...
echo.
mazmorra.exe
pause
