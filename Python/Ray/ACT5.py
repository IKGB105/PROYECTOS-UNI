import numpy as np
import matplotlib.pyplot as plt

# -----------------------------
# Señal 1: x(t) = 3 cos(4t + pi/3)
# -----------------------------
t = np.linspace(-2*np.pi, 2*np.pi, 1000)
x1 = 3 * np.cos(4*t + np.pi/3)

plt.figure(1)
plt.plot(t, x1, '-b')
plt.grid(True)
plt.xlabel("t")
plt.ylabel("x(t)")
plt.title("x(t) = 3 cos(4t + π/3)")
plt.show()

# -----------------------------
# Señal 2: x(t) = [cos(2t - pi/3)]^2
# -----------------------------
x2 = np.cos(2*t - np.pi/3)**2

plt.figure(2)
plt.plot(t, x2, '-r')
plt.grid(True)
plt.xlabel("t")
plt.ylabel("x(t)")
plt.title("x(t) = [cos(2t - π/3)]²")
plt.show()

# -----------------------------
# Señal 3: sum_{n=-∞}^{∞} exp(-(2t-n))
# Aproximación truncando n desde -N hasta N
# -----------------------------
N = 1000   # número de términos de la suma (ajustable)
x3 = np.zeros_like(t)

for n in range(-N, N+1):
    x3 += np.exp(-(2*t - n))

plt.figure(3)
plt.plot(t, x3, '-g')
plt.grid(True)
plt.xlabel("t")
plt.ylabel("x(t)")
plt.title("x(t) ≈ Σ exp(-(2t - n)), con n ∈ [-{0}, {0}]".format(N))
plt.show()
