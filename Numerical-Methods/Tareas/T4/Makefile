# Makefile para Tarea 4 - Métodos Iterativos (Jacobi y Gauss-Seidel)
# Autor: Iker Emiliano Garcia Barrera

# Compilador y flags
CC = gcc
CC_WIN = x86_64-w64-mingw32-gcc
CFLAGS = -Wall -Wextra -g -std=c99
LDFLAGS = -lm

# Archivos
TARGET = Tarea4
TARGET_WIN = Tarea4.exe
SOURCE = Tarea4.c
OBJECT = Tarea4.o

# Regla por defecto
all: $(TARGET)

# Regla para compilar el ejecutable (Linux)
$(TARGET): $(SOURCE)
	@echo "Compilando $(TARGET) para Linux..."
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET) $(LDFLAGS)
	@echo "Compilación exitosa!"

# Regla para compilar para Windows (.exe)
windows: $(SOURCE)
	@echo "Compilando para Windows..."
	$(CC_WIN) $(CFLAGS) $(SOURCE) -o $(TARGET_WIN) $(LDFLAGS)
	@echo "Compilación para Windows exitosa! ($(TARGET_WIN))"

# Regla para compilar ambas versiones
both: $(TARGET) windows
	@echo "Compilaciones completadas (Linux y Windows)!"

# Regla para ejecutar el programa
run: $(TARGET)
	@echo "Ejecutando $(TARGET)..."
	./$(TARGET)

# Regla para ejecutar con el ejemplo del circuito (Jacobi)
test-jacobi: $(TARGET)
	@echo "Ejecutando prueba con Metodo de Jacobi..."
	@echo -e "1\n1e-6\n100\n1\n0" | ./$(TARGET)

# Regla para ejecutar con el ejemplo del circuito (Gauss-Seidel)
test-gauss: $(TARGET)
	@echo "Ejecutando prueba con Metodo de Gauss-Seidel..."
	@echo -e "1\n1e-6\n100\n2\n0\n4" | ./$(TARGET)

# Regla para ejecutar comparacion de metodos
test-compare: $(TARGET)
	@echo "Ejecutando comparacion de metodos..."
	@echo -e "1\n1e-6\n100\n3\n4" | ./$(TARGET)

# Regla para limpiar archivos generados
clean:
	@echo "Limpiando archivos..."
	rm -f $(TARGET) $(TARGET_WIN) $(OBJECT) *~
	@echo "Limpieza completa!"

# Regla para recompilar desde cero
rebuild: clean all

# Regla para verificar sintaxis sin compilar completamente
check:
	$(CC) $(CFLAGS) -fsyntax-only $(SOURCE)
	@echo "Verificación de sintaxis completada!"

# Ayuda
help:
	@echo "Makefile para Tarea 4 - Métodos Iterativos"
	@echo ""
	@echo "Uso: make [objetivo]"
	@echo ""
	@echo "Objetivos disponibles:"
	@echo "  all           - Compila el programa para Linux (por defecto)"
	@echo "  windows       - Compila el programa para Windows (.exe)"
	@echo "  both          - Compila para Linux y Windows"
	@echo "  run           - Compila y ejecuta el programa"
	@echo "  test-jacobi   - Ejecuta prueba con Jacobi"
	@echo "  test-gauss    - Ejecuta prueba con Gauss-Seidel"
	@echo "  test-compare  - Ejecuta comparación de métodos"
	@echo "  clean         - Elimina archivos generados"
	@echo "  rebuild       - Limpia y recompila"
	@echo "  check         - Verifica sintaxis sin compilar"
	@echo "  help          - Muestra esta ayuda"

.PHONY: all run test-jacobi test-gauss test-compare clean rebuild check help windows both
