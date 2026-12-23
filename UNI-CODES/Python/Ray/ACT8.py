import numpy as np
import matplotlib.pyplot as plt

# ==========================================================
# 1) CONVOLUCIÓN DISCRETA BÁSICA
# ==========================================================

# a) Definir vectores x[n] y h[n] (puedes modificarlos si quieres)
x = np.array([1, 2, 1, 0, 0, 0])     # señal de entrada
h = np.array([1, -1, 2, 0, 0, 0])    # respuesta al impulso

n_x = np.arange(len(x))
n_h = np.arange(len(h))

# Graficar x[n] y h[n]
plt.figure(figsize=(10,4))
plt.subplot(1,2,1)
plt.stem(n_x, x, basefmt=" ")
plt.title('x[n]')
plt.xlabel('n'); plt.ylabel('Amplitud')

plt.subplot(1,2,2)
plt.stem(n_h, h, basefmt=" ")
plt.title('h[n]')
plt.xlabel('n'); plt.ylabel('Amplitud')
plt.tight_layout()
plt.show()

# ----------------------------------------------------------
# b) Graficar h[n - k] para 0 ≤ n ≤ 5
# ----------------------------------------------------------
N = 6
plt.figure(figsize=(10,6))
for n in range(N):
    k = np.arange(len(h))
    h_shifted = np.roll(h[::-1], n)   # h[-k] desplazada n
    plt.subplot(N,1,n+1)
    plt.stem(k, h_shifted, basefmt=" ")
    plt.title(f'h[n - k] para n={n}')
    plt.xlabel('k')
    plt.ylabel('h[n-k]')
plt.tight_layout()
plt.show()

# ----------------------------------------------------------
# c) Obtener ecos g[k] = x[k] * h[n - k]
# ----------------------------------------------------------
# Visualizar productos para cada n
plt.figure(figsize=(10,10))
for n in range(N):
    h_shifted = np.roll(h[::-1], n)
    g = x * h_shifted
    plt.subplot(N,1,n+1)
    plt.stem(np.arange(len(g)), g, basefmt=" ")
    plt.title(f'g[k] = x[k]*h[n−k] para n={n}')
    plt.xlabel('k')
    plt.ylabel('g[k]')
plt.tight_layout()
plt.show()

# ----------------------------------------------------------
# d) Convolución teórica y[n] = x[n] * h[n]
# ----------------------------------------------------------
y_theoretical = np.convolve(x, h)
n_y = np.arange(len(y_theoretical))

plt.figure()
plt.stem(n_y, y_theoretical, basefmt=" ")
plt.title('y[n] = x[n] * h[n] (convolve)')
plt.xlabel('n')
plt.ylabel('y[n]')
plt.show()

# ----------------------------------------------------------
# f) Convolución con ciclos for (manual)
# ----------------------------------------------------------
Nx = len(x)
Nh = len(h)
Ny = Nx + Nh - 1
y_manual = np.zeros(Ny)

for n in range(Ny):
    for k in range(Nx):
        if 0 <= n-k < Nh:
            y_manual[n] += x[k] * h[n - k]

# g) Comparación
plt.figure()
plt.stem(n_y, y_theoretical, linefmt='b-', markerfmt='bo', basefmt=" ", label='np.convolve')
plt.stem(n_y, y_manual, linefmt='r--', markerfmt='ro', basefmt=" ", label='manual for')
plt.title('Comparación de convoluciones')
plt.xlabel('n')
plt.ylabel('y[n]')
plt.legend()
plt.show()

# ==========================================================
# 2) RESPUESTA AL IMPULSO DE UN SISTEMA IIR
# ==========================================================

# Ecuación en diferencias:
# y[n] + 0.9*y[n−2] = 0.3*x[n] + 0.6*x[n−1] + 0.3*x[n−2]

# Coeficientes (para usar en filtro digital)
# a[0] = 1 siempre
a = np.array([1, 0, 0.9])       # términos de y (orden 2)
b = np.array([0.3, 0.6, 0.3])   # términos de x (orden 2)

# ----------------------------------------------------------
# b) Respuesta analítica a x[n] = δ[n]
# ----------------------------------------------------------
# Creamos impulso unitario
N_imp = 128
x_imp = np.zeros(N_imp)
x_imp[0] = 1  # delta[n]

# Inicializamos salida
y_imp = np.zeros(N_imp)

# Calculamos respuesta usando la ecuación en diferencias directamente
for n in range(N_imp):
    # parte b*x[n-l]
    for l in range(len(b)):
        if n - l >= 0:
            y_imp[n] += b[l] * x_imp[n - l]
    # parte -a*y[n-k]
    for k in range(1, len(a)):
        if n - k >= 0:
            y_imp[n] -= a[k] * y_imp[n - k]

# ----------------------------------------------------------
# d) Graficar respuesta al impulso
# ----------------------------------------------------------
plt.figure()
plt.stem(np.arange(N_imp), y_imp, basefmt=" ")
plt.title('Respuesta al impulso h[n] del sistema IIR')
plt.xlabel('n')
plt.ylabel('h[n]')
plt.show()
