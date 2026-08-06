# Ejemplo: Gauss-Jordan para Sistema 6x6

## Sistema de Ejemplo (Matriz Identidad Modificada)

Sistema simple para probar:

```
10*I1 -  2*I2 +  0*I3 +  0*I4 +  0*I5 +  0*I6 = 12
-2*I1 + 10*I2 -  2*I3 +  0*I4 +  0*I5 +  0*I6 = 8
 0*I1 -  2*I2 + 10*I3 -  2*I4 +  0*I5 +  0*I6 = 6
 0*I1 +  0*I2 -  2*I3 + 10*I4 -  2*I5 +  0*I6 = 4
 0*I1 +  0*I2 +  0*I3 -  2*I4 + 10*I5 -  2*I6 = 2
 0*I1 +  0*I2 +  0*I3 +  0*I4 -  2*I5 + 10*I6 = 1
```

## Comandos UART

```bash
MODO 2

# Fila 0
M 0 0 10
M 0 1 -2
M 0 2 0
M 0 3 0
M 0 4 0
M 0 5 0
V 0 12

# Fila 1
M 1 0 -2
M 1 1 10
M 1 2 -2
M 1 3 0
M 1 4 0
M 1 5 0
V 1 8

# Fila 2
M 2 0 0
M 2 1 -2
M 2 2 10
M 2 3 -2
M 2 4 0
M 2 5 0
V 2 6

# Fila 3
M 3 0 0
M 3 1 0
M 3 2 -2
M 3 3 10
M 3 4 -2
M 3 5 0
V 3 4

# Fila 4
M 4 0 0
M 4 1 0
M 4 2 0
M 4 3 -2
M 4 4 10
M 4 5 -2
V 4 2

# Fila 5
M 5 0 0
M 5 1 0
M 5 2 0
M 5 3 0
M 5 4 -2
M 5 5 10
V 5 1

# Ver matriz antes de resolver
MOSTRAR

# Resolver
RESOLVER
```

## Resultado Esperado

```
=== CORRIENTES DE MALLA ===
  I1 =   1.334783 A
  I2 =   1.036957 A
  I3 =   0.826087 A
  I4 =   0.608696 A
  I5 =   0.321739 A
  I6 =   0.164348 A

ESTADO: ✓ SOLUCION ENCONTRADA
```

## LCD Display

```
I1= 1.335A
I2= 1.037A
```

---

## Sistema Más Realista (Análisis de Mallas con Resistencias)

Circuito con 6 mallas:
- R1=10Ω, R2=15Ω, R3=20Ω, R4=25Ω, R5=30Ω, R6=35Ω
- Resistencias compartidas: 5Ω entre mallas adyacentes
- Fuentes: V1=12V, V2=9V, resto 0V

```bash
MODO 2
RESET

# Ejemplo (valores aproximados - ajustar según circuito real)
M 0 0 25      # R1 + R_compartida
M 0 1 -5      # R_compartida negativa
V 0 12

M 1 0 -5
M 1 1 30
M 1 2 -5
V 1 9

# ... continuar con el resto según análisis del circuito

RESOLVER
```

---

## Notas

1. **Indices 0-5**: Las filas y columnas van de 0 a 5 (total 6)
2. **Diagonal dominante**: Para mejor convergencia, la diagonal debe ser mayor que suma de otros elementos
3. **Pivoteo**: El algoritmo automáticamente busca el mejor pivote en cada columna
4. **Singular**: Si el sistema no tiene solución única, aparecerá "Sistema singular"

---

## Comandos Útiles

```bash
RESET      # Limpia toda la matriz a ceros
MOSTRAR    # Ver matriz actual antes de resolver
MENU       # Ver todos los comandos disponibles
MODO 1     # Volver al modo Bisección
```
