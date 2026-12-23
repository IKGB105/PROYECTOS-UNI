# Tarea 7: Integración Numérica (Trapecio y Simpson)

## Descripción
Este programa implementa dos métodos clásicos de integración numérica:
- **Regla Compuesta del Trapecio**
- **Regla Compuesta de Simpson**

El usuario puede seleccionar el método, definir los límites de integración, el número de subintervalos y elegir entre tres funciones predefinidas.

## Características Principales

### Menú Interactivo
- Opción 1: Regla Compuesta del Trapecio
- Opción 2: Regla Compuesta de Simpson  
- Opción 3: Salir

### Funciones Disponibles
1. f(x) = sin(x)
2. f(x) = exp(-x²)
3. f(x) = x³ + 2x² - x + 1

### Entrada de Datos
- **Límite inferior (a)**: Valor numérico real
- **Límite superior (b)**: Valor numérico real (b > a)
- **Número de subintervalos (n)**: Entero positivo
  - Para Simpson: n debe ser par (el programa solicita corrección si no lo es)

### Salida del Programa
- Valor aproximado de la integral
- Tabla con los puntos xᵢ y sus valores f(xᵢ)
- Para Simpson: Tabla incluye los pesos (1, 4 o 2)
- Reporte de h (ancho del subintervalo) y n

## Fórmulas Implementadas

### Trapecio Compuesto
```
I ≈ (h/2)[f(a) + 2∑f(a+ih) + f(b)]
donde h = (b-a)/n, i = 1 a n-1
```

### Simpson Compuesto
```
I ≈ (h/3)[f(a) + 4∑f(a+ih) + 2∑f(a+ih) + f(b)]
donde:
  - h = (b-a)/n
  - Primera sumatoria: i = 1, 3, 5, ..., n-1 (índices impares)
  - Segunda sumatoria: i = 2, 4, 6, ..., n-2 (índices pares)
```

## Validaciones Implementadas
✓ Comprueba que b > a  
✓ Verifica que n > 0  
✓ Para Simpson, valida que n sea par  
✓ Maneja entradas inválidas con mensajes de error  
✓ Permite reintentos de entrada de datos  

## Compilación

```bash
gcc -Wall -Wextra -g Tarea7.c -o Tarea7 -lm
```

## Ejecución

```bash
./Tarea7
```

## Ejemplo de Uso

```
#################################################################
#  TAREA METODOS NUMERICOS: INTEGRACION NUMERICA (TRAPECIO Y   #
#                          SIMPSON)                            #
#                 Iker Emiliano Garcia Barrera                  #
#################################################################

========================================
MENU PRINCIPAL
========================================
1. Regla Compuesta del Trapecio
2. Regla Compuesta de Simpson
3. Salir

Seleccione una opcion: 1

========================================
INGRESO DE PARAMETROS
========================================

FUNCIONES DISPONIBLES:
1. f(x) = sin(x)
2. f(x) = exp(-x^2)
3. f(x) = x^3 + 2x^2 - x + 1
Seleccione una funcion (1-3): 1

Funcion seleccionada: f(x) = sin(x)

Ingrese el limite inferior (a): 0
Ingrese el limite superior (b): 3.14159265
Ingrese el numero de subintervalos (n): 4

========================================
RESULTADOS - REGLA DEL TRAPECIO
========================================
Funcion: f(x) = sin(x)
Intervalo [a, b]: [0.000000, 3.141593]
Numero de subintervalos (n): 4
Ancho de cada subintervalo (h): 0.785398

>>> VALOR APROXIMADO DE LA INTEGRAL: 1.9739210 <<<

TABLA DE PUNTOS UTILIZADOS:
========================================
Indice     x_i             f(x_i)    
========================================
0          0.00000000      0.00000000
1          0.78539816      0.70710678
2          1.57079633      1.00000000
3          2.35619449      0.70710678
4          3.14159265      0.00000000
========================================
```

## Notas Técnicas
- La librería math.h incluye las funciones sin(), exp() necesarias
- Se utiliza la librería string.h para manipular strings
- El programa es interactivo y solicita reingresar datos si son inválidos
- Se incluye una función de pausa para mejor visualización de resultados

## Autor
Iker Emiliano Garcia Barrera
