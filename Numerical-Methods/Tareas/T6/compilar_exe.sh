#!/bin/bash
# Script para compilar Tarea6 como .exe para Windows
# Requiere MinGW instalado

echo "================================================"
echo "COMPILADOR PARA WINDOWS (.exe)"
echo "================================================"
echo ""
echo "Este script compila Tarea6.c como ejecutable de Windows"
echo ""
echo "REQUISITOS:"
echo "- MinGW-w64 instalado"
echo "- En Linux: sudo apt-get install mingw-w64"
echo "- En macOS: brew install mingw-w64"
echo ""

# Detectar sistema operativo
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    COMPILER="x86_64-w64-mingw32-gcc"
    echo "Sistema detectado: Linux"
elif [[ "$OSTYPE" == "darwin"* ]]; then
    COMPILER="x86_64-w64-mingw32-gcc"
    echo "Sistema detectado: macOS"
elif [[ "$OSTYPE" == "cygwin" ]] || [[ "$OSTYPE" == "msys" ]]; then
    COMPILER="gcc"
    echo "Sistema detectado: Windows (Cygwin/MSYS2)"
else
    echo "Sistema desconocido: $OSTYPE"
    exit 1
fi

# Verificar si el compilador está disponible
if ! command -v $COMPILER &> /dev/null; then
    echo "ERROR: $COMPILER no está instalado"
    echo ""
    echo "Para instalar MinGW-w64:"
    echo "  En Ubuntu/Debian: sudo apt-get install mingw-w64"
    echo "  En macOS: brew install mingw-w64"
    exit 1
fi

echo "Compilador encontrado: $COMPILER"
echo ""
echo "Compilando Tarea6.c como .exe..."
echo ""

# Compilar
$COMPILER -Wall -Wextra -g Tarea6.c -o Tarea6.exe -lm

if [ $? -eq 0 ]; then
    echo ""
    echo "✓ Compilación exitosa!"
    echo ""
    echo "Archivo generado: Tarea6.exe"
    echo ""
    ls -lh Tarea6.exe
    echo ""
    echo "Para ejecutar en Windows:"
    echo "  C:\\ruta\\a\\Tarea6.exe"
else
    echo ""
    echo "✗ Error en la compilación"
    exit 1
fi
