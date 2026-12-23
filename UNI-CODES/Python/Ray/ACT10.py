import numpy as np
import matplotlib.pyplot as plt
from scipy import signal
import matplotlib.style as style

# Configuración para mejores gráficos
style.use('seaborn-v0_8')
plt.rcParams['figure.figsize'] = [12, 8]

# Parámetros del circuito
R = 1e-6  # 1kΩ 1000
C = 1000 # 1μF 1e-6

# Frecuencia de corte
fc = 1 / (2 * np.pi * R * C)
print(f"Frecuencia de corte: {fc:.2f} Hz")

# Crear array de frecuencias
frequencies = np.logspace(0, 6, 1000)  # 1 Hz to 1 MHz
omega = 2 * np.pi * frequencies

# Función de transferencia H(jω) = 1 / (jωRC + 1)
H_jw = 1 / (1j * omega * R * C + 1)

# Magnitud y fase
magnitude = 20 * np.log10(np.abs(H_jw))  # en dB
phase = np.angle(H_jw, deg=True)  # en grados

# Crear la figura con subplots
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(12, 10))

# Gráfico de magnitud (Bode)
ax1.semilogx(frequencies, magnitude, 'b-', linewidth=2, label='Magnitud')
ax1.axvline(fc, color='r', linestyle='--', alpha=0.7, label=f'fc = {fc:.1f} Hz')
ax1.set_title('Diagrama de Bode - Filtro Pasa-Bajos RC', fontsize=14)
ax1.set_ylabel('Magnitud (dB)', fontsize=12)
ax1.set_xlabel('Frecuencia (Hz)', fontsize=12)
ax1.grid(True, which='both', alpha=0.3)
ax1.legend()
ax1.set_ylim([-50, 5])

# Gráfico de fase
ax2.semilogx(frequencies, phase, 'g-', linewidth=2, label='Fase')
ax2.axvline(fc, color='r', linestyle='--', alpha=0.7, label=f'fc = {fc:.1f} Hz')
ax2.set_ylabel('Fase (grados)', fontsize=12)
ax2.set_xlabel('Frecuencia (Hz)', fontsize=12)
ax2.grid(True, which='both', alpha=0.3)
ax2.legend()
ax2.set_ylim([-90, 10])

plt.tight_layout()
plt.show()

# Gráfico adicional: Respuesta en frecuencia en coordenadas polares
fig2, ax3 = plt.subplots(1, 1, figsize=(8, 8))

# Diagrama de Nyquist
real_part = np.real(H_jw)
imag_part = np.imag(H_jw)

ax3.plot(real_part, imag_part, 'purple', linewidth=2)
ax3.plot(real_part[::50], imag_part[::50], 'o', markersize=4, color='purple', alpha=0.6)
ax3.set_xlabel('Parte Real', fontsize=12)
ax3.set_ylabel('Parte Imaginaria', fontsize=12)
ax3.set_title('Diagrama de Nyquist', fontsize=14)
ax3.grid(True, alpha=0.3)
ax3.axis('equal')

# Añadir algunos puntos de frecuencia específicos
freq_points = [10, fc, 1000, 10000]
colors = ['green', 'red', 'orange', 'blue']
for freq, color in zip(freq_points, colors):
    idx = np.argmin(np.abs(frequencies - freq))
    ax3.plot(real_part[idx], imag_part[idx], 'o', markersize=8, 
             color=color, label=f'{freq} Hz')

ax3.legend()

plt.tight_layout()
plt.show()

# Mostrar valores en la frecuencia de corte
idx_fc = np.argmin(np.abs(frequencies - fc))
print(f"\nEn la frecuencia de corte ({fc:.1f} Hz):")
print(f"Magnitud: {np.abs(H_jw[idx_fc]):.3f} ({magnitude[idx_fc]:.1f} dB)")
print(f"Fase: {phase[idx_fc]:.1f}°")
print(f"Ganancia: -3 dB (esperado: -3 dB)")