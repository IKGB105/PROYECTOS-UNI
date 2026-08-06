import numpy as np
import matplotlib.pyplot as plt

# -----------------------------
# PARTE INICIAL (parámetros)
# -----------------------------
periodos = 2
puntos = 1024
Voff1 = 0
Voff2 = 0
A1 = 120
A2 = 120
f1 = 1000
f2 = 1000
teta1 = 0 * np.pi / 180
teta2 = 0 * np.pi / 180

T1 = 1 / f1
T2 = 1 / f2
w1 = 2 * np.pi * f1
w2 = 2 * np.pi * f2

inc = periodos * T1 / puntos
t = np.arange(0, inc * puntos, inc)  # vector de tiempo

# -----------------------------
# DEFINICIÓN DE SEÑALES
# -----------------------------
x1t = Voff1 + A1 * np.sin(w1 * t + teta1)   # señal impar
x2t = Voff2 + A2 * np.cos(w2 * t + teta2)   # señal par
x12t = x1t + x2t                            # suma

# -----------------------------
# GRAFICA 1 (continuas)
# -----------------------------
plt.figure(1)
plt.plot(t, x1t, '-b', label='x1(t) = sen() (impar)')
plt.plot(t, x2t, '-r', label='x2(t) = cos() (par)')
plt.plot(t, x12t, '-g', label='x1(t)+x2(t)')
plt.grid(True)
plt.xlabel("Tiempo [s]")
plt.ylabel("x(t)")
plt.title("Gráfica de la práctica 1")
plt.legend()
plt.show()

# -----------------------------
# ACTIVIDAD 1: descomposición en PAR e IMPAR
# -----------------------------
# Usamos la definición:
#   x_par(t)   = (x(t) + x(-t)) / 2
#   x_impar(t) = (x(t) - x(-t)) / 2

x12_par = (x12t + np.flip(x12t)) / 2
x12_impar = (x12t - np.flip(x12t)) / 2

plt.figure(3)
plt.plot(t, x12_par, '-m', label='Parte PAR de x12(t)')
plt.plot(t, x12_impar, '-c', label='Parte IMPAR de x12(t)')
plt.grid(True)
plt.xlabel("Tiempo [s]")
plt.ylabel("x(t)")
plt.title("Descomposición en par e impar")
plt.legend()
plt.show()

# -----------------------------
# ACTIVIDAD 2: Proponer otras señales
# -----------------------------
# Ejemplo: exponencial par + exponencial impar
t2 = np.linspace(-2, 2, 1000)
x_par = np.cos(2*np.pi*t2)              # señal par
x_impar = np.sin(2*np.pi*t2)            # señal impar
x_sum = x_par + x_impar

plt.figure(4)
plt.plot(t2, x_par, '-r', label="cos(2πt) (par)")
plt.plot(t2, x_impar, '-b', label="sen(2πt) (impar)")
plt.plot(t2, x_sum, '-g', label="suma (par+impar)")
plt.grid(True)
plt.xlabel("Tiempo [s]")
plt.ylabel("x(t)")
plt.title("Ejemplo con coseno y seno")
plt.legend()
plt.show()
