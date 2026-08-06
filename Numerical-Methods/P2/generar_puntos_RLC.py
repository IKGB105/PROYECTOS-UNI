#!/usr/bin/env python3
"""
Generador de puntos para ecuación RLC subamortiguada
Genera 100 puntos y los exporta para usar en STM32F411 Blackpill
"""

import numpy as np
import json
import matplotlib.pyplot as plt

def ecuacion_rlc_subamortiguada(t, zeta, L, R, C, V0=5.0):
    """
    Respuesta a escalón de un circuito RLC subamortiguado
    La respuesta es V0 * (1 - e^(-ζω_n*t) * [cos(ω_d*t) + (ζω_n/ω_d)*sin(ω_d*t)])
    """
    if t == 0:
        return 0.0
    
    # Frecuencia natural
    omega_n = 1.0 / np.sqrt(L * C)
    
    # Frecuencia amortiguada
    omega_d = omega_n * np.sqrt(1 - zeta**2)
    
    # Amortiguamiento exponencial
    exp_factor = np.exp(-zeta * omega_n * t)
    
    # Respuesta oscilatoria (V0 - respuesta transitoria)
    cos_term = np.cos(omega_d * t)
    sin_term = (zeta * omega_n / omega_d) * np.sin(omega_d * t)
    
    return V0 * (1 - exp_factor * (cos_term + sin_term))

def generar_puntos_rlc(num_puntos=100):
    """
    Genera puntos realistas de una ecuación RLC subamortiguada
    Valores típicos de un circuito RLC real:
    - L = 0.1 H (100 mH)
    - R = 50 Ω
    - C = 10 µF = 10e-6 F
    - V0 = 5V (voltaje típico en electrónica)
    """
    
    # Parámetros realistas del circuito RLC
    L = 0.1          # Inductancia: 100 mH
    R = 50           # Resistencia: 50 Ω
    C = 10e-6        # Capacitancia: 10 µF
    V0 = 5.0         # Voltaje inicial: 5V
    
    # Zeta aleatorio entre 0.4 y 0.8 (subamortiguado)
    zeta = np.random.uniform(0.4, 0.8)
    print(f"\n🎯 Coeficiente de amortiguamiento (ζ): {zeta:.6f}")
    print(f"📊 Parámetros del circuito RLC:")
    print(f"   L (inductancia): {L*1000:.1f} mH")
    print(f"   R (resistencia): {R} Ω")
    print(f"   C (capacitancia): {C*1e6:.1f} µF")
    print(f"   V0 (voltaje inicial): {V0} V")
    
    # Usar 0.05 segundos - todo el transitorio interesante
    t_final = 0.05
    
    print(f"\n⏱️  Rango de tiempo: 0 a {t_final} segundos (TRANSITORIO)")
    
    # Generar 100 puntos con mayor densidad en el transitorio (distribución logarítmica)
    # Más puntos al inicio, menos al final
    t_puntos = np.concatenate([
        np.logspace(np.log10(t_final/1000), np.log10(t_final), num_puntos)
    ])
    
    # Calcular valores V(t)
    v_puntos = [ecuacion_rlc_subamortiguada(t, zeta, L, R, C, V0) for t in t_puntos]
    
    # Preparar datos para exportar
    datos = {
        'parametros': {
            'zeta': float(zeta),
            'L': float(L),
            'R': float(R),
            'C': float(C),
            'V0': float(V0),
            'num_puntos': num_puntos,
            't_inicial': float(0),
            't_final': float(t_final)
        },
        'puntos': [
            {
                'indice': i,
                't': float(t),
                'V': float(v)
            }
            for i, (t, v) in enumerate(zip(t_puntos, v_puntos))
        ]
    }
    
    return datos, t_puntos, v_puntos, zeta, L, R, C, V0

def exportar_para_stm32(datos, archivo_c='puntos_rlc.h'):
    """
    Exporta los datos en formato C para incluir en el STM32
    """
    puntos = datos['puntos']
    
    codigo_c = f"""
#ifndef PUNTOS_RLC_H
#define PUNTOS_RLC_H

#define NUM_PUNTOS {len(puntos)}

// Parámetros del circuito RLC subamortiguado
#define ZETA {datos['parametros']['zeta']:.6f}f
#define L {datos['parametros']['L']:.6f}f
#define R {datos['parametros']['R']:.1f}f
#define C {datos['parametros']['C']:.9f}f
#define V0 {datos['parametros']['V0']:.1f}f

// Arreglos de puntos interpolación Newton
float t_puntos[NUM_PUNTOS] = {{
"""
    
    # Agregar tiempos
    for i, punto in enumerate(puntos):
        if i % 5 == 0:
            codigo_c += "\n    "
        codigo_c += f"{punto['t']:.9f}f, "
    
    codigo_c = codigo_c.rstrip(", ") + "\n};\n\n"
    
    # Agregar voltajes
    codigo_c += "float v_puntos[NUM_PUNTOS] = {\n"
    for i, punto in enumerate(puntos):
        if i % 5 == 0:
            codigo_c += "\n    "
        codigo_c += f"{punto['V']:.9f}f, "
    
    codigo_c = codigo_c.rstrip(", ") + "\n};\n\n#endif\n"
    
    with open(archivo_c, 'w') as f:
        f.write(codigo_c)
    
    print(f"\n✅ Archivo C exportado: {archivo_c}")

def exportar_json(datos, archivo_json='puntos_rlc.json'):
    """
    Exporta datos en JSON para visualización posterior
    """
    with open(archivo_json, 'w') as f:
        json.dump(datos, f, indent=2)
    
    print(f"✅ Archivo JSON exportado: {archivo_json}")

def graficar_puntos(t_puntos, v_puntos, zeta, L, R, C, V0):
    """
    Grafica los puntos generados
    """
    plt.figure(figsize=(12, 6))
    plt.plot(t_puntos, v_puntos, 'bo-', linewidth=2, markersize=4, label='Puntos RLC')
    plt.xlabel('Tiempo (s)', fontsize=12)
    plt.ylabel('Voltaje (V)', fontsize=12)
    plt.title(f'Respuesta RLC Subamortiguada (ζ={zeta:.4f})', fontsize=14)
    plt.grid(True, alpha=0.3)
    plt.legend(fontsize=10)
    plt.tight_layout()
    plt.savefig('puntos_rlc.png', dpi=150)
    print(f"✅ Gráfica guardada: puntos_rlc.png")
    plt.show()

if __name__ == "__main__":
    print("=" * 60)
    print("GENERADOR DE PUNTOS - ECUACIÓN RLC SUBAMORTIGUADA")
    print("=" * 60)
    
    # Generar 100 puntos
    datos, t_puntos, v_puntos, zeta, L, R, C, V0 = generar_puntos_rlc(100)
    
    # Exportar datos
    exportar_para_stm32(datos, 'puntos_rlc.h')
    exportar_json(datos, 'puntos_rlc.json')
    
    # Graficar
    graficar_puntos(t_puntos, v_puntos, zeta, L, R, C, V0)
    
    print("\n" + "=" * 60)
    print(f"📈 Generados {len(datos['puntos'])} puntos correctamente")
    print("=" * 60)
