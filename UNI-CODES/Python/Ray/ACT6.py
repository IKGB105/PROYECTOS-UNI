import numpy as np
import matplotlib.pyplot as plt

n = np.arange(0, 51)
r = n / 20
theta = 40 * np.pi / 180  # 40 grados en radianes

xn = np.exp(1j*2*np.pi*n/25 - 1j*theta - r)

plt.figure(figsize=(10,6))

plt.subplot(2,1,1)
plt.stem(n, xn.real)
plt.title('PARTE REAL')
plt.xlabel('Indice (n)')
plt.ylabel('Re{x[n]}')

plt.subplot(2,1,2)
plt.stem(n, xn.imag)
plt.title('PARTE IMAGINARIA')
plt.xlabel('Indice (n)')
plt.ylabel('Im{x[n]}')

plt.tight_layout()
plt.show()