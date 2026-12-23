import numpy as np 
import matplotlib.pyplot as plt

#Parameters
sample_rate = 48000
cutofffrecuency = 5000
num_of_coeficients = 32
window_type = "hamming"
#Ancho_de_transición (Hz) ≈ 3.3 × fs / N

# Diseñar el filtro
n = np.arange(num_of_coeficients) - (num_of_coeficients - 1) / 2
fc = cutofffrecuency / sample_rate  # Frecuencia de corte normalizada
h_ideal = 2 * fc * np.sinc(2 * fc * n)

# Calcular la ventana
window = np.hamming(num_of_coeficients)

#Multiplicacion de h_ideal y la ventana
h_real = h_ideal * window

# Convertir a Q1.15 
h_q1_15 = np.round(h_real * 32768)
h_q1_15 = np.int16(h_q1_15)

# Generar coefficientes .hex 
h_comp2 = h_q1_15.view(np.uint16)

with open("coefficients/coefficients.hex", "w") as f:
    for coef in h_comp2:
        f.write(f"{coef:04X}\n")

# Graficar
frec_array = np.linspace(0, sample_rate/2, 1000)
H_f = np.zeros(np.size(frec_array), dtype=complex)

for k in range(frec_array.size):
   H_f[k] = np.sum(h_real * np.exp(-1j * 2 * np.pi * frec_array[k] * np.arange(num_of_coeficients) / sample_rate))

magnitud_dB = 20 * np.log10(np.abs(H_f))
plt.plot(frec_array, magnitud_dB)
plt.title("Respuesta en frecuencia del filtro FIR")
plt.xlabel("Frecuencia (Hz)")
plt.ylabel("Magnitud (dB)")
plt.grid()
plt.xlim(0, sample_rate/2)  
plt.savefig("docs/frequency_response.png")
plt.show() 