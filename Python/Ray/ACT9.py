import numpy as np
import matplotlib.pyplot as plt
from scipy import signal
import matplotlib.style as style

# Configuración para mejores gráficos
style.use('seaborn-v0_8')
plt.rcParams['figure.figsize'] = [12, 10]

# Parámetros del circuito
R = 1000  # 1kΩ 1000
C = 1e-6  # 1μF 1e-6

# Frecuencia de corte
fc = 1 / (2 * np.pi * R * C)
print(f"Frecuencia de corte del filtro: {fc:.2f} Hz")
print(f"Frecuencia de la señal cuadrada: 100 Hz")
print(f"Relación fc/fseñal: {fc/100:.2f}")

# Crear señal cuadrada
fs = 100000  # Frecuencia de muestreo (100 kHz)
T = 0.1      # Tiempo total de simulación (100 ms)
t = np.linspace(0, T, int(fs * T))

# Señal cuadrada de 100 Hz, 5V, ciclo de trabajo 50%
f_square = 100  # 100 Hz
square_wave = 2.5 + 2.5 * signal.square(2 * np.pi * f_square * t, duty=0.5)

# Función de transferencia del filtro
system = signal.TransferFunction([1], [R * C, 1])

# Simular respuesta del filtro
t_out, output, _ = signal.lsim(system, square_wave, t)

# Calcular transformada de Fourier para análisis espectral
freqs_input = np.fft.fftfreq(len(t), 1/fs)
fft_input = np.fft.fft(square_wave)
fft_output = np.fft.fft(output)

# Tomar solo la parte positiva del espectro
positive_freqs = freqs_input > 0

# Crear gráficos
fig, axes = plt.subplots(3, 1, figsize=(14, 12))

# Gráfico 1: Señales en el tiempo (primeros 3 periodos)
periods_to_show = 3
samples_per_period = int(fs / f_square)
samples_to_show = periods_to_show * samples_per_period

axes[0].plot(t[:samples_to_show] * 1000, square_wave[:samples_to_show], 
            'b-', linewidth=2, label='Entrada (Señal cuadrada)')
axes[0].plot(t_out[:samples_to_show] * 1000, output[:samples_to_show], 
            'r-', linewidth=2, label='Salida (Filtrada)')
axes[0].set_title('Respuesta Temporal - Señal Cuadrada de 100Hz a través del Filtro Pasa-Bajos', fontsize=14)
axes[0].set_ylabel('Voltaje (V)', fontsize=12)
axes[0].set_xlabel('Tiempo (ms)', fontsize=12)
axes[0].grid(True, alpha=0.3)
axes[0].legend()
axes[0].set_ylim([0, 6])

# Gráfico 2: Señales completas en el tiempo
axes[1].plot(t * 1000, square_wave, 'b-', linewidth=1, alpha=0.7, label='Entrada')
axes[1].plot(t_out * 1000, output, 'r-', linewidth=2, label='Salida')
axes[1].set_title('Respuesta Temporal Completa', fontsize=14)
axes[1].set_ylabel('Voltaje (V)', fontsize=12)
axes[1].set_xlabel('Tiempo (ms)', fontsize=12)
axes[1].grid(True, alpha=0.3)
axes[1].legend()
axes[1].set_ylim([0, 6])

# Gráfico 3: Espectro de frecuencia (primeras 10 armónicas)
harmonic_cutoff = 10 * f_square  # Mostrar hasta la 10ma armónica
mask = (freqs_input > 0) & (freqs_input < harmonic_cutoff)

axes[2].stem(freqs_input[mask], np.abs(fft_input[mask])/len(fft_input), 
             'b', markerfmt='bo', basefmt=" ", label='Entrada')
axes[2].stem(freqs_input[mask], np.abs(fft_output[mask])/len(fft_output), 
             'r', markerfmt='ro', basefmt=" ", label='Salida')
axes[2].axvline(fc, color='green', linestyle='--', alpha=0.8, label=f'Fc = {fc:.1f} Hz')
axes[2].set_title('Espectro de Frecuencia - Componentes Armónicas', fontsize=14)
axes[2].set_ylabel('Amplitud (V)', fontsize=12)
axes[2].set_xlabel('Frecuencia (Hz)', fontsize=12)
axes[2].grid(True, alpha=0.3)
axes[2].legend()

plt.tight_layout()
plt.show()

# Análisis detallado
print("\n" + "="*60)
print("ANÁLISIS DETALLADO")
print("="*60)

# Calcular valores característicos
steady_state_start = int(0.05 * len(output))  # Ignorar transitorio inicial
steady_state_output = output[steady_state_start:]

max_output = np.max(steady_state_output)
min_output = np.min(steady_state_output)
avg_output = np.mean(steady_state_output)
ripple = max_output - min_output

print(f"\nValores en estado estable:")
print(f"Voltaje máximo: {max_output:.3f} V")
print(f"Voltaje mínimo: {min_output:.3f} V")
print(f"Voltaje promedio: {avg_output:.3f} V")
print(f"Rizado (ripple): {ripple:.3f} V")

# Análisis de armónicas
fundamental_idx = np.argmin(np.abs(freqs_input - f_square))
third_harmonic_idx = np.argmin(np.abs(freqs_input - 3*f_square))
fifth_harmonic_idx = np.argmin(np.abs(freqs_input - 5*f_square))

print(f"\nAtenuación de armónicas:")
print(f"Fundamental (100 Hz): {np.abs(fft_output[fundamental_idx])/np.abs(fft_input[fundamental_idx]):.3f}")
print(f"3ra armónica (300 Hz): {np.abs(fft_output[third_harmonic_idx])/np.abs(fft_input[third_harmonic_idx]):.3f}")
print(f"5ta armónica (500 Hz): {np.abs(fft_output[fifth_harmonic_idx])/np.abs(fft_input[fifth_harmonic_idx]):.3f}")

# Gráfico adicional: Comparación de formas de onda
fig2, ax = plt.subplots(1, 1, figsize=(12, 6))

# Un período centrado
center_time = 0.05  # 50 ms
center_sample = int(center_time * fs)
one_period_samples = int(fs / f_square)
start_idx = center_sample - one_period_samples//2
end_idx = center_sample + one_period_samples//2

ax.plot(t[start_idx:end_idx] * 1000, square_wave[start_idx:end_idx], 
        'b-', linewidth=3, label='Entrada (Cuadrada)')
ax.plot(t_out[start_idx:end_idx] * 1000, output[start_idx:end_idx], 
        'r-', linewidth=3, label='Salida (Filtrada)')
ax.set_title('Comparación de un Período Completo', fontsize=14)
ax.set_ylabel('Voltaje (V)', fontsize=12)
ax.set_xlabel('Tiempo (ms)', fontsize=12)
ax.grid(True, alpha=0.3)
ax.legend()
ax.set_ylim([0, 6])

plt.tight_layout()
plt.show()