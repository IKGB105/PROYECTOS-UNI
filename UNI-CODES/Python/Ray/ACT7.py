import numpy as np
import matplotlib.pyplot as plt

# Parámetro
T = 1000

# --- Definición de intervalos ---
t1 = np.arange(0, T, 0.1)             # 0 < t < T
t2 = np.arange(T, 2*T, 0.1)           # T < t < 2T
t3 = np.arange(2*T, 3*T, 0.1)         # 2T < t < 3T

# --- Definición de las funciones por tramos ---
y1 = 0.5 * t1**2
y2 = T*t2 - 0.5*T**2
y3 = -0.5*(t3**2) + T*t3 + 1.5*(T**2)

# Concatenar
t = np.concatenate([t1, t2, t3])
y = np.concatenate([y1, y2, y3])

# --- Graficar ---
plt.figure(figsize=(8,5))
plt.plot(t, y, label="y(t)", color="black")
plt.axhline(0, color='gray', linestyle='--', linewidth=0.8)
plt.axvline(0, color='gray', linestyle='--', linewidth=0.8)

plt.title("Salida del sistema y(t) = x(t)*h(t)")
plt.xlabel("t")
plt.ylabel("y(t)")
plt.grid(True)
plt.legend()
plt.show()
