import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

# Parámetros
V = 15        # Volts
R = 10000     # Ohms
C = 1e-6      # Farad (1 microfaradio)
Vc = 0
# Tiempo de 0 a 100 ms en pasos de 10 ms
t = np.arange(0, 0.101, 0.01)  # segundos

# Ecuaciones
print(-V-Vc)
Vc = V + (-V + Vc) * np.exp(-t/(R*C))   # Voltaje en capacitor
Vr = V * np.exp(-t/(R*C))       # Voltaje en resistencia
I = Vr / R                      # Corriente

# Crear tabla
df = pd.DataFrame({
    "t (ms)": t*1000,
    "Vc (V)": Vc,
    "Vr (V)": Vr,
    "I (mA)": I*1000
})

print(df.round(4))  # Mostrar tabla en consola

# Guardar en CSV
df.to_csv("tabla_RC.csv", index=False, float_format="%.4f")

# Graficar
plt.figure(figsize=(10,6))

plt.plot(t*1000, Vc, 'o-', label="Vc (V)")
plt.plot(t*1000, Vr, 's-', label="Vr (V)")
plt.plot(t*1000, I*1000, '^-', label="I (mA)")

plt.title("Respuesta de circuito RC de carga")
plt.xlabel("Tiempo (ms)")
plt.ylabel("Valores")
plt.legend()
plt.grid(True)
plt.show()
