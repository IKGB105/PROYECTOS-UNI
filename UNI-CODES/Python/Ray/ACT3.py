import numpy as np
import matplotlib.pyplot as plt

# ======================================================
# ACTIVIDAD 1: Graficar las secuencias dadas
# ======================================================

# x1[n] = 0.96^(n-5),  1 ≤ n ≤ 20
n1 = np.arange(1, 21)
x1 = 0.96**(n1 - 5)

# x2[n] = 0.88^n,  -15 ≤ n ≤ 15
n2 = np.arange(-15, 16)
x2 = 0.88**n2

# x3[n] = 1.58^(n-333),  300 ≤ n ≤ 350
n3 = np.arange(300, 351)
x3 = 1.58**(n3 - 333)

# x4[n] = 4.56^(n+7),  -10 ≤ n ≤ 0
n4 = np.arange(-10, 1)
x4 = 4.56**(n4 + 7)

# Graficar
plt.figure(figsize=(12,8))

plt.subplot(2,2,1)
plt.stem(n1, x1)
plt.title("x1[n] = 0.96^(n-5), 1 ≤ n ≤ 20")
plt.xlabel("n"); plt.ylabel("x1[n]"); plt.grid(True)

plt.subplot(2,2,2)
plt.stem(n2, x2)
plt.title("x2[n] = 0.88^n, -15 ≤ n ≤ 15")
plt.xlabel("n"); plt.ylabel("x2[n]"); plt.grid(True)

plt.subplot(2,2,3)
plt.stem(n3, x3)
plt.title("x3[n] = 1.58^(n-333), 300 ≤ n ≤ 350")
plt.xlabel("n"); plt.ylabel("x3[n]"); plt.grid(True)

plt.subplot(2,2,4)
plt.stem(n4, x4)
plt.title("x4[n] = 4.56^(n+7), -10 ≤ n ≤ 0")
plt.xlabel("n"); plt.ylabel("x4[n]"); plt.grid(True)

plt.tight_layout()
plt.show()

# ======================================================
# ACTIVIDAD 2: Señal suma en -20 < n < 350
# ======================================================
n_total = np.arange(-20, 351)
x_total = np.zeros_like(n_total, dtype=float)

# Colocar cada señal en el vector extendido
for n, x in [(n1,x1), (n2,x2), (n3,x3), (n4,x4)]:
    for i, ni in enumerate(n):
        idx = np.where(n_total == ni)[0]
        if len(idx) > 0:
            x_total[idx] += x[i]

plt.figure(figsize=(10,4))
plt.stem(n_total, x_total)
plt.title("Señal total = x1 + x2 + x3 + x4 en -20 < n < 350")
plt.xlabel("n"); plt.ylabel("x[n]"); plt.grid(True)
plt.show()

# ======================================================
# ACTIVIDAD 3: Tren de impulsos periódicos (T=5, longitud 50)
# ======================================================
T = 5
L = 50
n_imp = np.arange(0, L)
impulsos = np.zeros(L)
impulsos[::T] = 1  

plt.figure(figsize=(10,3))
plt.stem(n_imp, impulsos)
plt.title("Tren de impulsos periódicos (T=5, longitud 50)")
plt.xlabel("n"); plt.ylabel("δ[n]")
plt.grid(True)
plt.show()

print("Número de impulsos =", int(np.sum(impulsos)))

# ======================================================
# ACTIVIDAD 4: Señal discreta senoidal con muestreo 0.5T
# ======================================================
# Generamos una senoide discreta arbitraria con periodo 0.5T
# Tomamos frecuencia angular ω = 2π / (0.5T) = 4π/T
n_sen = np.arange(0, L)
omega = 4*np.pi/T
x_sen = np.sin(omega * n_sen)

# Muestra con el tren de impulsos
x_muestreada = x_sen * impulsos

plt.figure(figsize=(12,4))
plt.subplot(1,2,1)
plt.stem(n_sen, x_sen)
plt.title("Señal senoidal discreta, periodo 0.5T")
plt.xlabel("n"); plt.ylabel("x[n]"); plt.grid(True)

plt.subplot(1,2,2)
plt.stem(n_sen, x_muestreada)
plt.title("Senoide muestreada con el tren de impulsos")
plt.xlabel("n"); plt.ylabel("x[n]*δ[n]"); plt.grid(True)

plt.tight_layout()
plt.show()
