#!/usr/bin/env python3
"""
🔌 Calculadora Completa de Amplificadores con Transistores
=============================================================
Combina diseño y análisis de amplificadores con BJT, MOSFET y JFET

DISEÑADOR: Calcula resistencias desde especificaciones deseadas
ANALIZADOR: Calcula rendimiento desde resistencias existentes

Autor: Sistema de diseño automático
Fecha: Febrero 2026
"""

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
from typing import Dict, Optional, Tuple


# =============================================================================
# DISEÑADOR DE CIRCUITOS (calcula resistencias desde specs)
# =============================================================================

class CalculadoraBJT:
    """Diseñador de amplificadores con transistores BJT"""
    
    def __init__(self, IC_max: float = 0.8, VCE_max: float = 30, P_max: float = 0.5):
        self.VT = 0.026  # Voltaje térmico a 25°C
        self.VBE = 0.7   # Caída VBE típica
        # Parámetros SOA (valores típicos para 2N2222)
        self.IC_max = IC_max    # Corriente de colector máxima (A)
        self.VCE_max = VCE_max  # Voltaje colector-emisor máximo (V)
        self.P_max = P_max      # Potencia máxima (W)
        
    def calcular(self, 
                 ganancia: Optional[float] = None,
                 VCC: Optional[float] = None,
                 excursion_max: Optional[float] = None,
                 beta: float = 100,
                 ICQ_objetivo: float = 0.002,
                 RL: Optional[float] = None,
                 RE: float = 0,
                 mostrar: bool = False) -> Dict:
        """
        Calcula el diseño completo del amplificador BJT.
        
        Parámetros:
        -----------
        ganancia : float, opcional
            Ganancia de voltaje deseada |Av| (si se da, VCC se calcula)
        VCC : float, opcional
            Voltaje de alimentación (V). Si se da, ganancia se calcula
            NOTA: ganancia y VCC son mutuamente exclusivos
        excursion_max : float, opcional
            Excursión máxima ±V. Si se omite, se calcula desde VCC
        beta : float
            Ganancia de corriente del transistor (hFE)
        ICQ_objetivo : float
            Corriente de colector objetivo en A (default: 2mA)
        RL : float, opcional
            Resistencia de carga. Si se omite con ganancia, se calcula
        RE : float
            Resistencia de emisor (Ω). Si es 0, se calcula (10% de RCD)
        mostrar : bool
            Si True, muestra detalles del cálculo
        
        Retorna:
        --------
        Dict con todas las resistencias y parámetros del diseño
        """
        # Validar que ganancia y VCC no se den simultáneamente
        if ganancia is not None and VCC is not None:
            raise ValueError("No se pueden especificar ganancia y VCC simultáneamente. Elija uno u otro.")
        
        # Validar entrada
        if VCC is None and excursion_max is None and ganancia is None:
            raise ValueError("Se necesita VCC, excursion_max o ganancia")
        
        # Calcular VCC desde excursión si es necesario
        if VCC is None:
            VCC = 2 * excursion_max  # VCC mínimo
            if mostrar:
                print(f"📊 VCC calculado desde excursión: {VCC:.2f} V")
        
        # Calcular excursión desde VCC si es necesario
        if excursion_max is None:
            excursion_max = VCC / 2
            if mostrar:
                print(f"📊 Excursión máxima teórica: ±{excursion_max:.2f} V")
        
        # Validar relación VCC y excursión
        if excursion_max > VCC / 2:
            print(f"⚠️  ADVERTENCIA: Excursión deseada (±{excursion_max}V) > VCC/2 (±{VCC/2}V)")
            print(f"   Se ajustará automáticamente al máximo posible")
        
        # Calcular re (resistencia intrínseca del emisor)
        re = self.VT / ICQ_objetivo
        
        if ganancia is not None:
            # CASO 1: Ganancia especificada
            if RL is not None:
                # RL especificado: Calcular RC
                RCA = ganancia * (re + RE)  # RCA = RC || RL
                RC = (RCA * RL) / (RL - RCA) if RL > RCA else float('inf')
                
                if RC < 0:
                    raise ValueError(
                        f"No es posible lograr |Av|={ganancia} con RL={RL/1000:.1f}kΩ\n"
                        f"RCA necesario ({RCA/1000:.2f}kΩ) > RL\n"
                        f"Soluciones: aumentar RL o reducir ganancia"
                    )
            else:
                # RL no especificado: Elegir RCA = 2×ganancia×re
                RCA = 2 * ganancia * (re + RE)
                RL = 2 * RCA  # RL = 2×RCA para tener RC = 2×RCA
                RC = 2 * RCA
                
            if mostrar:
                print(f"🎯 Diseñando para ganancia |Av| = {ganancia}")
                print(f"   RCA = {RCA/1000:.2f} kΩ")
                if RL:
                    print(f"   RL = {RL/1000:.2f} kΩ")
                print(f"   RC = {RC/1000:.2f} kΩ")
        else:
            # CASO 2: Sin ganancia especificada
            if RL is not None:
                # Elegir RC según RL
                RC = 2 * RL  # RC = 2×RL
                RCA = (RC * RL) / (RC + RL)
                ganancia = RCA / (re + RE)
            else:
                raise ValueError("Se necesita ganancia o RL")
            
            if mostrar:
                print(f"📐 Sin ganancia especificada, usando RC = 2×RL")
                print(f"   Ganancia resultante: |Av| ≈ {ganancia:.1f}")
        
        # Calcular RCD (DC: sin RL)
        RCD = RC + RE if RE > 0 else RC
        
        # Calcular ICQ y VCEQ desde excursión
        ICQ = excursion_max / RCA  # Método conservador
        VCEQ = VCC - ICQ * RCD
        
        if mostrar:
            print(f"\n⚡ Punto Q:")
            print(f"   ICQ = {ICQ*1000:.2f} mA")
            print(f"   VCEQ = {VCEQ:.2f} V")
        
        # Si RE no está especificado, calcularlo como 10% de RCD
        if RE == 0:
            RE = 0.1 * RCD
            RCD = RC + RE
            if mostrar:
                print(f"   RE = {RE/1000:.2f} kΩ (10% de RCD para estabilidad)")
        
        # Diseñar divisor de base para VB = VBE + IE×RE
        VB = self.VBE + (ICQ / (beta + 1)) * (beta + 1) * RE
        IB = ICQ / beta
        I_divisor = 10 * IB  # Corriente del divisor = 10×IB
        
        R2 = VB / I_divisor
        R1 = (VCC - VB) / I_divisor
        
        # Guardar resultados
        resultados = {
            'RC': RC,
            'RE': RE,
            'R1': R1,
            'R2': R2,
            'RL': RL,
            'RCA': RCA,
            'RCD': RCD,
            'ICQ': ICQ,
            'VCEQ': VCEQ,
            'IB': IB,
            'VB': VB,
            'ganancia': ganancia,
            'excursion_max': excursion_max,
            'VCC': VCC,
            're': re,
            'beta': beta
        }
        
        if mostrar:
            print(f"\n📋 Resistencias calculadas:")
            print(f"   RC = {RC/1000:.2f} kΩ")
            print(f"   RE = {RE/1000:.2f} kΩ")
            print(f"   R1 = {R1/1000:.2f} kΩ")
            print(f"   R2 = {R2/1000:.2f} kΩ")
            if RL:
                print(f"   RL = {RL/1000:.2f} kΩ")
        
        return resultados
    
    def _dibujar_soa(self, ax, VCE_max_plot=None):
        """Dibuja la región SOA (Safe Operating Area) en los ejes"""
        if VCE_max_plot is None:
            VCE_max_plot = self.VCE_max
        
        # Crear puntos de la región SOA
        VCE_sat = 0.2
        
        # Límite de potencia: IC = P_max / VCE (hipérbola)
        VCE_pot = np.linspace(VCE_sat, self.VCE_max, 100)
        IC_pot = self.P_max / VCE_pot * 1000  # Convertir a mA
        
        # Llenar región segura con verde claro
        vce_fill = [0, self.VCE_max, self.VCE_max, VCE_sat, 0]
        ic_fill = [0, 0, self.IC_max * 1000, self.IC_max * 1000, 0]
        ax.fill(vce_fill, ic_fill, color='lightgreen', alpha=0.3, label='SOA (Región Segura)')
        
        # Dibujar límites de SOA
        ax.axhline(y=self.IC_max * 1000, color='red', linestyle='--', linewidth=2, alpha=0.7, 
                  label=f'IC_max = {self.IC_max*1000:.0f}mA')
        ax.axvline(x=self.VCE_max, color='red', linestyle='--', linewidth=2, alpha=0.7, 
                  label=f'VCE_max = {self.VCE_max}V')
        
        # Dibujar límite de potencia (hipérbola)
        ax.plot(VCE_pot, IC_pot, 'r--', linewidth=2, alpha=0.7, label=f'P_max = {self.P_max*1000:.0f}mW')
        ax.axvline(x=VCE_sat, color='gray', linestyle=':', linewidth=1.5, alpha=0.5, label=f'VCE_sat = {VCE_sat}V')
    
    def graficar(self, resultado: Dict, archivo: Optional[str] = None):
        """Genera gráfica de excursión para el diseño con SOA"""
        VCC = resultado['VCC']
        ICQ = resultado['ICQ']
        VCEQ = resultado['VCEQ']
        RCA = resultado['RCA']
        RCD = resultado['RCD']
        excursion = resultado['excursion_max']
        
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6.5))
        
        # Gráfica 1: Recta de carga DC con SOA
        VCE_range = np.linspace(0, max(VCC, self.VCE_max) * 1.1, 100)
        IC_dc = (VCC - VCE_range) / RCD
        IC_dc = np.maximum(IC_dc, 0)  # No permitir IC negativo
        
        # Dibujar SOA primero (background)
        self._dibujar_soa(ax1, VCE_max_plot=max(VCC, self.VCE_max) * 1.1)
        
        ax1.plot(VCE_range, IC_dc * 1000, 'b-', linewidth=2.5, label='Recta DC', zorder=5)
        ax1.plot(VCEQ, ICQ * 1000, 'ro', markersize=12, label=f'Punto Q ({VCEQ:.2f}V, {ICQ*1000:.2f}mA)', zorder=6)
        
        # Verificar si punto Q está dentro de SOA
        Q_en_SOA = (ICQ * 1000 <= self.IC_max * 1000 and 
                   VCEQ <= self.VCE_max and 
                   VCEQ >= 0.2 and 
                   ICQ * VCEQ <= self.P_max)
        
        if not Q_en_SOA:
            ax1.plot(VCEQ, ICQ * 1000, 'x', markersize=15, markeredgewidth=3, color='red', zorder=7)
            ax1.text(VCEQ, ICQ * 1000 + (self.IC_max * 1000 * 0.05), '⚠️ FUERA SOA', 
                    fontsize=10, color='red', fontweight='bold', ha='center', zorder=8)
        
        ax1.axhline(y=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax1.axvline(x=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax1.set_xlabel('VCE (V)', fontsize=12, fontweight='bold')
        ax1.set_ylabel('IC (mA)', fontsize=12, fontweight='bold')
        ax1.set_title('Recta de Carga DC con SOA', fontsize=14, fontweight='bold')
        ax1.grid(True, alpha=0.3)
        ax1.legend(loc='upper right', fontsize=9)
        ax1.set_xlim(0, max(VCC, self.VCE_max) * 1.15)
        ax1.set_ylim(0, max(self.IC_max * 1000 * 1.2, max(IC_dc) * 1000 * 1.1))
        
        # Gráfica 2: Recta de carga AC con excursión y SOA
        VCE_ac_min = max(0.2, VCEQ - excursion * 1.5)
        VCE_ac_max = min(self.VCE_max * 1.2, VCEQ + excursion * 1.5)
        VCE_ac_range = np.linspace(VCE_ac_min, VCE_ac_max, 100)
        IC_ac = ICQ - (VCE_ac_range - VCEQ) / RCA
        
        # Dibujar SOA primero
        self._dibujar_soa(ax2, VCE_max_plot=VCE_ac_max)
        
        ax2.plot(VCE_ac_range, IC_ac * 1000, 'g-', linewidth=2.5, label='Recta AC', zorder=5)
        ax2.plot(VCEQ, ICQ * 1000, 'ro', markersize=12, label='Punto Q', zorder=6)
        
        # Región de excursión diseñada
        excursion_VCE = [VCEQ - excursion, VCEQ + excursion]
        excursion_IC = [ICQ + excursion/RCA, ICQ - excursion/RCA]
        ax2.plot(excursion_VCE, [e*1000 for e in excursion_IC], 'r-', linewidth=4, alpha=0.6, 
                label=f'Excursión ±{excursion:.2f}V', zorder=4)
        
        # Marcar límites de excursión
        ax2.plot([VCEQ - excursion, VCEQ - excursion], [0, (ICQ + excursion/RCA)*1000], 
                'orange', linestyle=':', linewidth=2, alpha=0.6, zorder=3)
        ax2.plot([VCEQ + excursion, VCEQ + excursion], [0, (ICQ - excursion/RCA)*1000], 
                'orange', linestyle=':', linewidth=2, alpha=0.6, zorder=3)
        
        ax2.axhline(y=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax2.axvline(x=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax2.set_xlabel('VCE (V)', fontsize=12, fontweight='bold')
        ax2.set_ylabel('IC (mA)', fontsize=12, fontweight='bold')
        ax2.set_title(f'Excursión AC con SOA (Av={resultado["ganancia"]:.1f})', fontsize=14, fontweight='bold')
        ax2.grid(True, alpha=0.3)
        ax2.legend(loc='upper right', fontsize=9)
        
        plt.tight_layout()
        
        if archivo:
            plt.savefig(archivo, dpi=150, bbox_inches='tight')
            print(f"📊 Gráfica guardada: {archivo}")
        else:
            plt.show()
        
        plt.close()


class CalculadoraMOSFET:
    """Diseñador de amplificadores con transistores MOSFET"""
    
    def __init__(self):
        pass
        
    def calcular(self,
                 ganancia: Optional[float] = None,
                 VDD: Optional[float] = None,
                 excursion_max: Optional[float] = None,
                 K: float = 0.001,  # Factor de transconductancia (A/V²)
                 IDQ_objetivo: float = 0.002,
                 RL: Optional[float] = None,
                 RS: float = 0,
                 mostrar: bool = False) -> Dict:
        """
        Calcula el diseño completo del amplificador MOSFET.
        
        Similar a BJT pero usando parámetros MOSFET (K, VGS, etc.)
        """
        # Validar que ganancia y VDD no se den simultáneamente
        if ganancia is not None and VDD is not None:
            raise ValueError("No se pueden especificar ganancia y VDD simultáneamente. Elija uno u otro.")
        
        if VDD is None and excursion_max is None and ganancia is None:
            raise ValueError("Se necesita VDD, excursion_max o ganancia")
        
        if VDD is None:
            VDD = 2 * excursion_max
            if mostrar:
                print(f"📊 VDD calculado desde excursión: {VDD:.2f} V")
        
        if excursion_max is None:
            excursion_max = VDD / 2
            if mostrar:
                print(f"📊 Excursión máxima teórica: ±{excursion_max:.2f} V")
        
        if excursion_max > VDD / 2:
            print(f"⚠️  ADVERTENCIA: Excursión deseada (±{excursion_max}V) > VDD/2 (±{VDD/2}V)")
        
        # Calcular VGS desde IDQ y K
        VGS = np.sqrt(IDQ_objetivo / K)
        gm = 2 * K * VGS  # Transconductancia
        
        if ganancia is not None:
            if RL is not None:
                RCA = ganancia / gm
                RD = (RCA * RL) / (RL - RCA) if RL > RCA else float('inf')
                
                if RD < 0:
                    raise ValueError(
                        f"No es posible lograr |Av|={ganancia} con RL={RL/1000:.1f}kΩ\n"
                        f"RCA necesario ({RCA/1000:.2f}kΩ) > RL"
                    )
            else:
                RCA = 2 * ganancia / gm
                RL = 2 * RCA
                RD = 2 * RCA
                
            if mostrar:
                print(f"🎯 Diseñando para ganancia |Av| = {ganancia}")
                print(f"   RCA = {RCA/1000:.2f} kΩ")
        else:
            if RL is not None:
                RD = 2 * RL
                RCA = (RD * RL) / (RD + RL)
                ganancia = gm * RCA
            else:
                raise ValueError("Se necesita ganancia o RL")
        
        RCD = RD + RS if RS > 0 else RD
        
        IDQ = excursion_max / RCA
        VDSQ = VDD - IDQ * RCD
        
        if RS == 0:
            RS = 0.1 * RCD
            RCD = RD + RS
            if mostrar:
                print(f"   RS = {RS/1000:.2f} kΩ (10% de RCD para estabilidad)")
        
        # Para autopolarización: VG = 0, entonces VGS = -ID×RS
        # Resolver: VGS = -ID×RS y ID = K×VGS²
        VG = 0
        VS = IDQ * RS
        
        # Divisor de gate (alta impedancia)
        R1_gate = 1e6  # 1MΩ
        R2_gate = 1e6  # 1MΩ
        
        resultados = {
            'RD': RD,
            'RS': RS,
            'R1': R1_gate,
            'R2': R2_gate,
            'RL': RL,
            'RCA': RCA,
            'RCD': RCD,
            'IDQ': IDQ,
            'VDSQ': VDSQ,
            'VGS': VGS,
            'VG': VG,
            'ganancia': ganancia,
            'excursion_max': excursion_max,
            'VDD': VDD,
            'gm': gm,
            'K': K
        }
        
        if mostrar:
            print(f"\n⚡ Punto Q:")
            print(f"   IDQ = {IDQ*1000:.2f} mA")
            print(f"   VDSQ = {VDSQ:.2f} V")
            print(f"   VGS = {VGS:.2f} V")
            print(f"\n📋 Resistencias calculadas:")
            print(f"   RD = {RD/1000:.2f} kΩ")
            print(f"   RS = {RS/1000:.2f} kΩ")
            print(f"   R1 (gate) = {R1_gate/1e6:.1f} MΩ")
            print(f"   R2 (gate) = {R2_gate/1e6:.1f} MΩ")
            if RL:
                print(f"   RL = {RL/1000:.2f} kΩ")
        
        return resultados


class CalculadoraJFET:
    """Diseñador de amplificadores con transistores JFET"""
    
    def __init__(self):
        pass
        
    def calcular(self,
                 ganancia: Optional[float] = None,
                 VDD: Optional[float] = None,
                 excursion_max: Optional[float] = None,
                 IDSS: float = 0.010,  # Corriente de saturación (A)
                 VP: float = -4.0,     # Voltaje de pinch-off (V)
                 IDQ_objetivo: float = 0.005,
                 RL: Optional[float] = None,
                 RS: float = 0,
                 mostrar: bool = False) -> Dict:
        """
        Calcula el diseño completo del amplificador JFET.
        
        Similar a MOSFET pero usando parámetros JFET (IDSS, VP, etc.)
        """
        # Validar que ganancia y VDD no se den simultáneamente
        if ganancia is not None and VDD is not None:
            raise ValueError("No se pueden especificar ganancia y VDD simultáneamente. Elija uno u otro.")
        
        if VDD is None and excursion_max is None and ganancia is None:
            raise ValueError("Se necesita VDD, excursion_max o ganancia")
        
        if VDD is None:
            VDD = 2 * excursion_max
            if mostrar:
                print(f"📊 VDD calculado desde excursión: {VDD:.2f} V")
        
        if excursion_max is None:
            excursion_max = VDD / 2
            if mostrar:
                print(f"📊 Excursión máxima teórica: ±{excursion_max:.2f} V")
        
        if excursion_max > VDD / 2:
            print(f"⚠️  ADVERTENCIA: Excursión deseada (±{excursion_max}V) > VDD/2 (±{VDD/2}V)")
        
        # Calcular VGS desde IDQ usando la ecuación de Shockley
        VGS = VP * (1 - np.sqrt(IDQ_objetivo / IDSS))
        gm = (2 * IDSS / abs(VP)) * (1 - VGS / VP)  # Transconductancia
        
        if ganancia is not None:
            if RL is not None:
                RCA = ganancia / gm
                RD = (RCA * RL) / (RL - RCA) if RL > RCA else float('inf')
                
                if RD < 0:
                    raise ValueError(
                        f"No es posible lograr |Av|={ganancia} con RL={RL/1000:.1f}kΩ\n"
                        f"RCA necesario ({RCA/1000:.2f}kΩ) > RL"
                    )
            else:
                RCA = 2 * ganancia / gm
                RL = 2 * RCA
                RD = 2 * RCA
                
            if mostrar:
                print(f"🎯 Diseñando para ganancia |Av| = {ganancia}")
                print(f"   RCA = {RCA/1000:.2f} kΩ")
        else:
            if RL is not None:
                RD = 2 * RL
                RCA = (RD * RL) / (RD + RL)
                ganancia = gm * RCA
            else:
                raise ValueError("Se necesita ganancia o RL")
        
        RCD = RD + RS if RS > 0 else RD
        
        IDQ = excursion_max / RCA
        VDSQ = VDD - IDQ * RCD
        
        if RS == 0:
            RS = 0.1 * RCD
            RCD = RD + RS
            if mostrar:
                print(f"   RS = {RS/1000:.2f} kΩ (10% de RCD para estabilidad)")
        
        # Para autopolarización: VG = 0
        VG = 0
        VS = IDQ * RS
        
        # Divisor de gate (alta impedancia)
        R1_gate = 1e6  # 1MΩ
        R2_gate = 1e6  # 1MΩ
        
        resultados = {
            'RD': RD,
            'RS': RS,
            'R1': R1_gate,
            'R2': R2_gate,
            'RL': RL,
            'RCA': RCA,
            'RCD': RCD,
            'IDQ': IDQ,
            'VDSQ': VDSQ,
            'VGS': VGS,
            'VG': VG,
            'ganancia': ganancia,
            'excursion_max': excursion_max,
            'VDD': VDD,
            'gm': gm,
            'IDSS': IDSS,
            'VP': VP
        }
        
        if mostrar:
            print(f"\n⚡ Punto Q:")
            print(f"   IDQ = {IDQ*1000:.2f} mA")
            print(f"   VDSQ = {VDSQ:.2f} V")
            print(f"   VGS = {VGS:.2f} V")
            print(f"\n📋 Resistencias calculadas:")
            print(f"   RD = {RD/1000:.2f} kΩ")
            print(f"   RS = {RS/1000:.2f} kΩ")
            print(f"   R1 (gate) = {R1_gate/1e6:.1f} MΩ")
            print(f"   R2 (gate) = {R2_gate/1e6:.1f} MΩ")
            if RL:
                print(f"   RL = {RL/1000:.2f} kΩ")
        
        return resultados


# =============================================================================
# ANALIZADOR DE CIRCUITOS (calcula rendimiento desde resistencias)
# =============================================================================

class AnalizadorBJT:
    """Analiza circuitos amplificadores con BJT"""
    
    def __init__(self, VCC, RC, RE, R1, R2, RL, beta, VBE=0.7, VCE_sat=0.7, CE_bypass=False,
                 IC_max: float = 0.8, VCE_max: float = 30, P_max: float = 0.5):
        """
        Parámetros:
        - VCC: Voltaje de alimentación (V)
        - RC: Resistencia de colector (Ω)
        - RE: Resistencia de emisor (Ω)
        - R1: Resistencia superior del divisor de base (Ω)
        - R2: Resistencia inferior del divisor de base (Ω)
        - RL: Resistencia de carga (Ω)
        - beta: Ganancia de corriente del transistor
        - VBE: Voltaje base-emisor (típicamente 0.7V)
        - VCE_sat: Voltaje de saturación colector-emisor
        - CE_bypass: Si tiene capacitor de bypass en RE (mayor ganancia)
        """
        self.VCC = VCC
        self.RC = RC
        self.RE = RE
        self.R1 = R1
        self.R2 = R2
        self.RL = RL
        self.beta = beta
        self.VBE = VBE
        self.VCE_sat = VCE_sat
        self.CE_bypass = CE_bypass
        # Parámetros SOA
        self.IC_max = IC_max
        self.VCE_max = VCE_max
        self.P_max = P_max
        
        # Calcular todo
        self.calcular_punto_q()
        self.calcular_parametros_ac()
        self.calcular_excursion()
        
    def calcular_punto_q(self):
        """Calcula el punto de operación (Q-point) usando método exacto de Thevenin"""
        # Thevenin del divisor de base
        self.VTH = self.VCC * self.R2 / (self.R1 + self.R2)
        self.RTH = (self.R1 * self.R2) / (self.R1 + self.R2)
        
        # Método exacto: IB = (VTH - VBE) / (RTH + (β+1)×RE)
        self.IB = (self.VTH - self.VBE) / (self.RTH + (self.beta + 1) * self.RE)
        self.IC = self.beta * self.IB
        self.IE = self.IC + self.IB
        
        # Voltajes
        self.VE = self.IE * self.RE
        self.VB = self.VBE + self.VE
        self.VC = self.VCC - self.IC * self.RC
        self.VCE = self.VC - self.VE
        
    def calcular_parametros_ac(self):
        """Calcula parámetros AC (ganancia, impedancias)"""
        VT = 0.026  # Voltaje térmico a 25°C
        self.re = VT / self.IC  # Resistencia intrínseca del emisor
        
        # RCD: Resistencia vista desde colector en DC (sin RL, RC + RE)
        self.RCD = self.RC + self.RE
        
        # RCA: Resistencia vista desde colector en AC (con RL, sin RE si hay bypass)
        if self.RL is not None:
            self.RCA = (self.RC * self.RL) / (self.RC + self.RL)
        else:
            self.RCA = self.RC
        
        # Ganancia de voltaje
        if self.CE_bypass:
            # Con bypass: RE no afecta en AC
            self.Av = -self.RCA / self.re
        else:
            # Sin bypass: RE afecta en AC
            self.Av = -self.RCA / (self.re + self.RE)
        
        # Impedancia de entrada
        self.Zin_base = self.beta * (self.re + self.RE if not self.CE_bypass else self.re)
        self.Zin = (self.R1 * self.R2 * self.Zin_base) / (self.R1 * self.R2 + self.R1 * self.Zin_base + self.R2 * self.Zin_base)
        
    def calcular_excursion(self):
        """Calcula la excursión simétrica máxima (método conservador)"""
        # Método conservador: excursion = ICQ × RCA
        self.excursion_max = self.IC * self.RCA
    
    def _dibujar_soa(self, ax, VCE_max_plot=None):
        """Dibuja la región SOA (Safe Operating Area)"""
        if VCE_max_plot is None:
            VCE_max_plot = self.VCE_max
        
        VCE_sat = 0.2
        VCE_pot = np.linspace(VCE_sat, self.VCE_max, 100)
        IC_pot = self.P_max / VCE_pot * 1000
        
        # Llenar región segura
        vce_fill = [0, self.VCE_max, self.VCE_max, VCE_sat, 0]
        ic_fill = [0, 0, self.IC_max * 1000, self.IC_max * 1000, 0]
        ax.fill(vce_fill, ic_fill, color='lightgreen', alpha=0.3, label='SOA (Región Segura)')
        
        # Límites SOA
        ax.axhline(y=self.IC_max * 1000, color='red', linestyle='--', linewidth=2, alpha=0.7, 
                  label=f'IC_max = {self.IC_max*1000:.0f}mA')
        ax.axvline(x=self.VCE_max, color='red', linestyle='--', linewidth=2, alpha=0.7, 
                  label=f'VCE_max = {self.VCE_max}V')
        ax.plot(VCE_pot, IC_pot, 'r--', linewidth=2, alpha=0.7, label=f'P_max = {self.P_max*1000:.0f}mW')
        ax.axvline(x=VCE_sat, color='gray', linestyle=':', linewidth=1.5, alpha=0.5, label=f'VCE_sat = {VCE_sat}V')
    
    def graficar(self, archivo=None):
        """Genera gráfica con rectas de carga DC y AC con SOA"""
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6.5))
        
        # Gráfica 1: Recta de carga DC con SOA
        VCE_range = np.linspace(0, max(self.VCC, self.VCE_max) * 1.1, 100)
        IC_dc = (self.VCC - VCE_range) / self.RCD
        IC_dc = np.maximum(IC_dc, 0)
        
        # Dibujar SOA primero (background)
        self._dibujar_soa(ax1, VCE_max_plot=max(self.VCC, self.VCE_max) * 1.1)
        
        ax1.plot(VCE_range, IC_dc * 1000, 'b-', linewidth=2.5, label='Recta DC', zorder=5)
        ax1.plot(self.VCE, self.IC * 1000, 'ro', markersize=12, label=f'Punto Q ({self.VCE:.2f}V, {self.IC*1000:.2f}mA)', zorder=6)
        
        # Verificar si punto Q está dentro de SOA
        Q_en_SOA = (self.IC * 1000 <= self.IC_max * 1000 and 
                   self.VCE <= self.VCE_max and 
                   self.VCE >= 0.2 and 
                   self.IC * self.VCE <= self.P_max)
        
        if not Q_en_SOA:
            ax1.plot(self.VCE, self.IC * 1000, 'x', markersize=15, markeredgewidth=3, color='red', zorder=7)
            ax1.text(self.VCE, self.IC * 1000 + (self.IC_max * 1000 * 0.05), '⚠️ FUERA SOA', 
                    fontsize=10, color='red', fontweight='bold', ha='center', zorder=8)
        
        ax1.axhline(y=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax1.axvline(x=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax1.set_xlabel('VCE (V)', fontsize=12, fontweight='bold')
        ax1.set_ylabel('IC (mA)', fontsize=12, fontweight='bold')
        ax1.set_title('Recta de Carga DC con SOA', fontsize=14, fontweight='bold')
        ax1.grid(True, alpha=0.3)
        ax1.legend(loc='upper right', fontsize=9)
        ax1.set_xlim(0, max(self.VCC, self.VCE_max) * 1.15)
        ax1.set_ylim(0, max(self.IC_max * 1000 * 1.2, max(IC_dc) * 1000 * 1.1))
        
        # Gráfica 2: Recta de carga AC con excursión y SOA
        VCE_ac_min = max(0.2, self.VCE - self.excursion_max * 1.5)
        VCE_ac_max = min(self.VCE_max * 1.2, self.VCE + self.excursion_max * 1.5)
        VCE_ac_range = np.linspace(VCE_ac_min, VCE_ac_max, 100)
        IC_ac = self.IC - (VCE_ac_range - self.VCE) / self.RCA
        
        # Dibujar SOA primero
        self._dibujar_soa(ax2, VCE_max_plot=VCE_ac_max)
        
        ax2.plot(VCE_ac_range, IC_ac * 1000, 'g-', linewidth=2.5, label='Recta AC', zorder=5)
        ax2.plot(self.VCE, self.IC * 1000, 'ro', markersize=12, label=f'Punto Q', zorder=6)
        
        # Región de excursión
        excursion_VCE = [self.VCE - self.excursion_max, self.VCE + self.excursion_max]
        excursion_IC = [self.IC + self.excursion_max/self.RCA, self.IC - self.excursion_max/self.RCA]
        ax2.plot(excursion_VCE, [e*1000 for e in excursion_IC], 'r-', linewidth=4, alpha=0.6, 
                label=f'Excursión ±{self.excursion_max:.2f}V', zorder=4)
        
        # Marcar límites de excursión
        ax2.plot([self.VCE - self.excursion_max, self.VCE - self.excursion_max], [0, (self.IC + self.excursion_max/self.RCA)*1000], 
                'orange', linestyle=':', linewidth=2, alpha=0.6, zorder=3)
        ax2.plot([self.VCE + self.excursion_max, self.VCE + self.excursion_max], [0, (self.IC - self.excursion_max/self.RCA)*1000], 
                'orange', linestyle=':', linewidth=2, alpha=0.6, zorder=3)
        
        ax2.axhline(y=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax2.axvline(x=0, color='k', linestyle='-', alpha=0.2, linewidth=0.5)
        ax2.set_xlabel('VCE (V)', fontsize=12, fontweight='bold')
        ax2.set_ylabel('IC (mA)', fontsize=12, fontweight='bold')
        ax2.set_title('Recta de Carga AC con SOA', fontsize=14, fontweight='bold')
        ax2.grid(True, alpha=0.3)
        ax2.legend(loc='upper right', fontsize=9)
        
        plt.tight_layout()
        
        if archivo:
            plt.savefig(archivo, dpi=150, bbox_inches='tight')
            print(f"📊 Gráfica guardada: {archivo}")
        else:
            plt.show()
        
        plt.close()
    
    def imprimir_resultados(self):
        """Imprime todos los resultados del análisis"""
        print("\n" + "="*60)
        print("📊 ANÁLISIS DE CIRCUITO AMPLIFICADOR BJT")
        print("="*60)
        
        print("\n🔧 PARÁMETROS DEL CIRCUITO:")
        print(f"   VCC = {self.VCC} V")
        print(f"   RC = {self.RC/1000:.2f} kΩ")
        print(f"   RE = {self.RE/1000:.2f} kΩ")
        print(f"   R1 = {self.R1/1000:.2f} kΩ")
        print(f"   R2 = {self.R2/1000:.2f} kΩ")
        if self.RL:
            print(f"   RL = {self.RL/1000:.2f} kΩ")
        print(f"   β = {self.beta}")
        if self.CE_bypass:
            print(f"   ✓ Capacitor bypass en RE")
        
        print("\n⚡ PUNTO DE OPERACIÓN (Q):")
        print(f"   IB = {self.IB*1e6:.2f} µA")
        print(f"   IC = {self.IC*1000:.2f} mA")
        print(f"   IE = {self.IE*1000:.2f} mA")
        print(f"   VCE = {self.VCE:.2f} V")
        print(f"   VB = {self.VB:.2f} V")
        print(f"   VE = {self.VE:.2f} V")
        print(f"   VC = {self.VC:.2f} V")
        
        print("\n🎚️  PARÁMETROS AC:")
        print(f"   re = {self.re:.2f} Ω")
        print(f"   RCD = {self.RCD/1000:.2f} kΩ")
        print(f"   RCA = {self.RCA/1000:.2f} kΩ")
        print(f"   Av = {self.Av:.2f}")
        print(f"   |Av| = {abs(self.Av):.2f}")
        print(f"   Zin = {self.Zin/1000:.2f} kΩ")
        
        print("\n📈 EXCURSIÓN:")
        print(f"   Excursión máxima simétrica: ±{self.excursion_max:.2f} V")
        
        print("\n" + "="*60 + "\n")


class AnalizadorMOSFET:
    """Analiza circuitos amplificadores con MOSFET"""
    
    def __init__(self, VDD, RD, RS, R1, R2, RL, K, VT=1.0, CS_bypass=False):
        """
        Parámetros:
        - VDD: Voltaje de alimentación (V)
        - RD: Resistencia de drain (Ω)
        - RS: Resistencia de source (Ω)
        - R1: Resistencia superior del divisor de gate (Ω)
        - R2: Resistencia inferior del divisor de gate (Ω)
        - RL: Resistencia de carga (Ω)
        - K: Factor de transconductancia K = (μn × Cox × W)/(2L) en A/V²
        - VT: Voltaje umbral (threshold voltage) (V)
        - CS_bypass: Si tiene capacitor de bypass en RS
        """
        self.VDD = VDD
        self.RD = RD
        self.RS = RS
        self.R1 = R1
        self.R2 = R2
        self.RL = RL
        self.K = K
        self.VT = VT
        self.CS_bypass = CS_bypass
        
        self.calcular_punto_q()
        self.calcular_parametros_ac()
        self.calcular_excursion()
        
    def calcular_punto_q(self):
        """Calcula el punto de operación usando método iterativo"""
        # Voltaje de gate (divisor de voltaje)
        self.VG = self.VDD * self.R2 / (self.R1 + self.R2)
        
        # Resolver iterativamente: VGS = VG - ID×RS y ID = K(VGS - VT)²
        VGS = max(self.VT + 0.5, self.VG - 0.5)  # Estimación inicial más segura
        
        for iteracion in range(100):
            # Asegurar que VGS > VT para MOSFET de incremento
            if VGS <= self.VT:
                VGS = self.VT + 0.1
            
            try:
                ID = self.K * (VGS - self.VT)**2
            except (OverflowError, ValueError):
                # Si hay overflow, reducir VGS
                VGS = self.VT + 1.0
                ID = self.K * (VGS - self.VT)**2
            
            VS = ID * self.RS
            VGS_nuevo = self.VG - VS
            
            # Verificar convergencia
            if abs(VGS_nuevo - VGS) < 1e-6:
                break
            
            # Usar promedio ponderado para mejor convergencia
            VGS = 0.5 * VGS + 0.5 * VGS_nuevo
        
        self.ID = ID
        self.VGS = VGS
        self.VS = self.ID * self.RS
        self.VD = self.VDD - self.ID * self.RD
        self.VDS = self.VD - self.VS
        
    def calcular_parametros_ac(self):
        """Calcula parámetros AC"""
        self.gm = 2 * self.K * (self.VGS - self.VT)
        
        # RCD: Resistencia en DC
        self.RCD = self.RD + self.RS
        
        # RCA: Resistencia en AC
        if self.RL is not None:
            self.RCA = (self.RD * self.RL) / (self.RD + self.RL)
        else:
            self.RCA = self.RD
        
        # Ganancia
        if self.CS_bypass:
            self.Av = -self.gm * self.RCA
        else:
            self.Av = -self.gm * self.RCA / (1 + self.gm * self.RS)
        
        self.Zin = float('inf')  # Alta impedancia de entrada
        
    def calcular_excursion(self):
        """Calcula excursión simétrica máxima"""
        self.excursion_max = self.ID * self.RCA
        
    def imprimir_resultados(self):
        """Imprime resultados del análisis"""
        print("\n" + "="*60)
        print("📊 ANÁLISIS DE CIRCUITO AMPLIFICADOR MOSFET")
        print("="*60)
        
        print("\n🔧 PARÁMETROS DEL CIRCUITO:")
        print(f"   VDD = {self.VDD} V")
        print(f"   RD = {self.RD/1000:.2f} kΩ")
        print(f"   RS = {self.RS/1000:.2f} kΩ")
        print(f"   R1 = {self.R1/1000:.2f} kΩ")
        print(f"   R2 = {self.R2/1000:.2f} kΩ")
        if self.RL:
            print(f"   RL = {self.RL/1000:.2f} kΩ")
        print(f"   K = {self.K*1000:.2f} mA/V²")
        print(f"   VT = {self.VT:.2f} V")
        if self.CS_bypass:
            print(f"   ✓ Capacitor bypass en RS")
        
        print("\n⚡ PUNTO DE OPERACIÓN (Q):")
        print(f"   ID = {self.ID*1000:.2f} mA")
        print(f"   VDS = {self.VDS:.2f} V")
        print(f"   VGS = {self.VGS:.2f} V")
        print(f"   VG = {self.VG:.2f} V")
        print(f"   VS = {self.VS:.2f} V")
        print(f"   VD = {self.VD:.2f} V")
        
        print("\n🎚️  PARÁMETROS AC:")
        print(f"   gm = {self.gm*1000:.2f} mS")
        print(f"   RCD = {self.RCD/1000:.2f} kΩ")
        print(f"   RCA = {self.RCA/1000:.2f} kΩ")
        print(f"   Av = {self.Av:.2f}")
        print(f"   |Av| = {abs(self.Av):.2f}")
        print(f"   Zin ≈ ∞")
        
        print("\n📈 EXCURSIÓN:")
        print(f"   Excursión máxima simétrica: ±{self.excursion_max:.2f} V")
        
        print("\n" + "="*60 + "\n")


class AnalizadorJFET:
    """Analiza circuitos amplificadores con JFET"""
    
    def __init__(self, VDD, RD, RS, R1, R2, RL, IDSS, VP, CS_bypass=False):
        """
        Parámetros:
        - VDD: Voltaje de alimentación (V)
        - RD: Resistencia de drain (Ω)
        - RS: Resistencia de source (Ω)
        - R1: Resistencia superior del divisor de gate (Ω)
        - R2: Resistencia inferior del divisor de gate (Ω)
        - RL: Resistencia de carga (Ω)
        - IDSS: Corriente de saturación drain-source (A)
        - VP: Voltaje de pinch-off (V, negativo para JFET canal N)
        - CS_bypass: Si tiene capacitor de bypass en RS
        """
        self.VDD = VDD
        self.RD = RD
        self.RS = RS
        self.R1 = R1
        self.R2 = R2
        self.RL = RL
        self.IDSS = IDSS
        self.VP = VP
        self.CS_bypass = CS_bypass
        
        # Determinar si tiene divisor de voltaje
        self.tiene_divisor = (R1 is not None and R2 is not None and R1 < 1e9)
        
        self.calcular_punto_q()
        self.calcular_parametros_ac()
        self.calcular_excursion()
        
    def calcular_punto_q(self):
        """Calcula el punto de operación"""
        if self.tiene_divisor:
            # Con divisor de voltaje
            self.VG = self.VDD * self.R2 / (self.R1 + self.R2)
        else:
            # Autopolarización (gate a tierra)
            self.VG = 0
        
        # Resolver iterativamente: VGS = VG - ID×RS y ID = IDSS(1 - VGS/VP)²
        VGS = self.VP / 2  # Estimación inicial
        
        for iteracion in range(100):
            try:
                # Calcular ID con límites de seguridad
                ratio = 1 - VGS / self.VP
                
                # Limitar el ratio para evitar overflow
                if abs(ratio) > 10:
                    ratio = 10 if ratio > 0 else -10
                
                ID = self.IDSS * ratio**2
                
                # Limitar ID a valores razonables
                if ID < 0:
                    ID = 0
                elif ID > self.IDSS * 1.5:
                    ID = self.IDSS * 1.5
                    
            except (OverflowError, ValueError):
                # Si hay overflow, usar valor conservador
                VGS = self.VP / 2
                ID = self.IDSS * 0.25
            
            VS = ID * self.RS
            VGS_nuevo = self.VG - VS
            
            # Verificar convergencia
            if abs(VGS_nuevo - VGS) < 1e-6:
                break
            
            # Usar promedio ponderado para mejor convergencia
            VGS = 0.5 * VGS + 0.5 * VGS_nuevo
        
        self.ID = ID
        self.VGS = VGS
        self.VS = self.ID * self.RS
        self.VD = self.VDD - self.ID * self.RD
        self.VDS = self.VD - self.VS
        
    def calcular_parametros_ac(self):
        """Calcula parámetros AC"""
        self.gm = (2 * self.IDSS / abs(self.VP)) * (1 - self.VGS / self.VP)
        
        # RCD: Resistencia en DC
        self.RCD = self.RD + self.RS
        
        # RCA: Resistencia en AC
        if self.RL is not None:
            self.RCA = (self.RD * self.RL) / (self.RD + self.RL)
        else:
            self.RCA = self.RD
        
        # Ganancia
        if self.CS_bypass:
            self.Av = -self.gm * self.RCA
        else:
            self.Av = -self.gm * self.RCA / (1 + self.gm * self.RS)
        
        self.Zin = float('inf')  # Alta impedancia de entrada
        
    def calcular_excursion(self):
        """Calcula excursión simétrica máxima"""
        self.excursion_max = self.ID * self.RCA
        
    def imprimir_resultados(self):
        """Imprime resultados del análisis"""
        print("\n" + "="*60)
        print("📊 ANÁLISIS DE CIRCUITO AMPLIFICADOR JFET")
        print("="*60)
        
        print("\n🔧 PARÁMETROS DEL CIRCUITO:")
        print(f"   VDD = {self.VDD} V")
        print(f"   RD = {self.RD/1000:.2f} kΩ")
        print(f"   RS = {self.RS/1000:.2f} kΩ")
        if self.tiene_divisor:
            print(f"   R1 = {self.R1/1e6:.1f} MΩ")
            print(f"   R2 = {self.R2/1e6:.1f} MΩ")
        else:
            print(f"   (Autopolarización: VG = 0)")
        if self.RL:
            print(f"   RL = {self.RL/1000:.2f} kΩ")
        print(f"   IDSS = {self.IDSS*1000:.2f} mA")
        print(f"   VP = {self.VP:.2f} V")
        if self.CS_bypass:
            print(f"   ✓ Capacitor bypass en RS")
        
        print("\n⚡ PUNTO DE OPERACIÓN (Q):")
        print(f"   ID = {self.ID*1000:.2f} mA")
        print(f"   VDS = {self.VDS:.2f} V")
        print(f"   VGS = {self.VGS:.2f} V")
        print(f"   VG = {self.VG:.2f} V")
        print(f"   VS = {self.VS:.2f} V")
        print(f"   VD = {self.VD:.2f} V")
        
        print("\n🎚️  PARÁMETROS AC:")
        print(f"   gm = {self.gm*1000:.2f} mS")
        print(f"   RCD = {self.RCD/1000:.2f} kΩ")
        print(f"   RCA = {self.RCA/1000:.2f} kΩ")
        print(f"   Av = {self.Av:.2f}")
        print(f"   |Av| = {abs(self.Av):.2f}")
        print(f"   Zin ≈ ∞")
        
        print("\n📈 EXCURSIÓN:")
        print(f"   Excursión máxima simétrica: ±{self.excursion_max:.2f} V")
        
        print("\n" + "="*60 + "\n")


# =============================================================================
# MENÚ INTERACTIVO
# =============================================================================

def menu_diseñador_bjt():
    """Menú interactivo para diseñar amplificador BJT"""
    print("\n" + "="*70)
    print("DISEÑADOR DE AMPLIFICADOR BJT")
    print("="*70)
    
    try:
        print("\n¿Qué parámetro desea especificar?")
        print("  1. Ganancia (VCC se calcula)")
        print("  2. VCC (Ganancia se calcula)")
        opcion = input("Seleccione (1/2): ").strip()
        
        ganancia = None
        VCC = None
        
        if opcion == '1':
            ganancia = float(input("\n  Ganancia deseada |Av|: "))
            excursion_input = input("  Excursión deseada (V) [Enter para máxima]: ")
            excursion_max = float(excursion_input) if excursion_input.strip() else None
        elif opcion == '2':
            VCC = float(input("\n  Voltaje de alimentación VCC (V): "))
            excursion_max = None
        else:
            print("❌ Opción no válida")
            return
        
        beta = float(input("  Beta del transistor (típico 100-300): "))
        ICQ = float(input("  Corriente de colector ICQ (mA): ")) / 1000
        
        RL_input = input("  Resistencia de carga RL (kΩ) [Enter para calcular]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        RE_input = input("  Resistencia de emisor RE (kΩ) [0 para calcular]: ")
        RE = float(RE_input) * 1000 if RE_input.strip() else 0
        
        calc = CalculadoraBJT()
        resultado = calc.calcular(
            ganancia=ganancia,
            VCC=VCC,
            excursion_max=excursion_max,
            beta=beta,
            ICQ_objetivo=ICQ,
            RL=RL,
            RE=RE,
            mostrar=True
        )
        
        # Preguntar si desea ver gráficas
        graficar = input("\n¿Desea ver las gráficas? (s/n): ").lower() == 's'
        if graficar:
            calc.graficar(resultado)
            
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_analizador_bjt():
    """Menú interactivo para analizar circuito BJT"""
    print("\n" + "="*70)
    print("ANALIZADOR DE CIRCUITO BJT")
    print("="*70)
    
    try:
        print("\nIngrese los parámetros del circuito:")
        VCC = float(input("  VCC (V): "))
        RC = float(input("  RC (kΩ): ")) * 1000
        RE = float(input("  RE (kΩ): ")) * 1000
        R1 = float(input("  R1 (kΩ): ")) * 1000
        R2 = float(input("  R2 (kΩ): ")) * 1000
        
        RL_input = input("  RL (kΩ) [Enter si no hay]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        beta = float(input("  Beta del transistor: "))
        
        bypass = input("  ¿Tiene capacitor de bypass en RE? (s/n): ").lower() == 's'
        
        analizador = AnalizadorBJT(
            VCC=VCC, RC=RC, RE=RE, R1=R1, R2=R2, RL=RL,
            beta=beta, CE_bypass=bypass
        )
        
        analizador.imprimir_resultados()
        
        graficar = input("\n¿Desea ver las gráficas? (s/n): ").lower() == 's'
        if graficar:
            analizador.graficar()
            
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_analizador_mosfet():
    """Menú interactivo para analizar circuito MOSFET"""
    print("\n" + "="*70)
    print("ANALIZADOR DE CIRCUITO MOSFET")
    print("="*70)
    
    try:
        print("\nIngrese los parámetros del circuito:")
        VDD = float(input("  VDD (V): "))
        RD = float(input("  RD (kΩ): ")) * 1000
        RS = float(input("  RS (kΩ): ")) * 1000
        R1 = float(input("  R1 (MΩ): ")) * 1e6
        R2 = float(input("  R2 (MΩ): ")) * 1e6
        
        RL_input = input("  RL (kΩ) [Enter si no hay]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        K = float(input("  K (mA/V²): ")) / 1000
        VT = float(input("  Voltaje umbral VT (V): "))
        
        bypass = input("  ¿Tiene capacitor de bypass en RS? (s/n): ").lower() == 's'
        
        analizador = AnalizadorMOSFET(
            VDD=VDD, RD=RD, RS=RS, R1=R1, R2=R2, RL=RL,
            K=K, VT=VT, CS_bypass=bypass
        )
        
        analizador.imprimir_resultados()
            
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_diseñador_mosfet():
    """Menú interactivo para diseñar amplificador MOSFET"""
    print("\n" + "="*70)
    print("DISEÑADOR DE AMPLIFICADOR MOSFET")
    print("="*70)
    
    try:
        print("\nTipo de MOSFET:")
        print("  1. Incremento (Enhancement) - Normalmente OFF")
        print("  2. Decremento (Depletion) - Normalmente ON")
        tipo = input("  Seleccione (1/2): ")
        
        print("\n¿Qué parámetro desea especificar?")
        print("  1. Ganancia (VDD se calcula)")
        print("  2. VDD (Ganancia se calcula)")
        opcion = input("Seleccione (1/2): ").strip()
        
        ganancia = None
        VDD = None
        
        if opcion == '1':
            ganancia = float(input("\n  Ganancia deseada |Av|: "))
            excursion_input = input("  Excursión deseada (V) [Enter para máxima]: ")
            excursion_max = float(excursion_input) if excursion_input.strip() else None
        elif opcion == '2':
            VDD = float(input("\n  Voltaje de alimentación VDD (V): "))
            excursion_max = None
        else:
            print("❌ Opción no válida")
            return
        
        K = float(input("  K - Factor de transconductancia (mA/V²): ")) / 1000
        IDQ = float(input("  Corriente de drain IDQ (mA): ")) / 1000
        
        RL_input = input("  Resistencia de carga RL (kΩ) [Enter para calcular]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        RS_input = input("  Resistencia de source RS (kΩ) [0 para calcular]: ")
        RS = float(RS_input) * 1000 if RS_input.strip() else 0
        
        calc = CalculadoraMOSFET()
        resultado = calc.calcular(
            ganancia=ganancia,
            VDD=VDD,
            excursion_max=excursion_max,
            K=K,
            IDQ_objetivo=IDQ,
            RL=RL,
            RS=RS,
            mostrar=True
        )
        
        tipo_texto = "Incremento (Enhancement)" if tipo == '1' else "Decremento (Depletion)"
        print(f"\n💡 Tipo de MOSFET: {tipo_texto}")
        
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_diseñador_jfet():
    """Menú interactivo para diseñar amplificador JFET"""
    print("\n" + "="*70)
    print("DISEÑADOR DE AMPLIFICADOR JFET")
    print("="*70)
    
    try:
        print("\nTipo de JFET:")
        print("  1. Canal N (más común)")
        print("  2. Canal P")
        tipo = input("  Seleccione (1/2): ")
        
        print("\n¿Qué parámetro desea especificar?")
        print("  1. Ganancia (VDD se calcula)")
        print("  2. VDD (Ganancia se calcula)")
        opcion = input("Seleccione (1/2): ").strip()
        
        ganancia = None
        VDD = None
        
        if opcion == '1':
            ganancia = float(input("\n  Ganancia deseada |Av|: "))
            excursion_input = input("  Excursión deseada (V) [Enter para máxima]: ")
            excursion_max = float(excursion_input) if excursion_input.strip() else None
        elif opcion == '2':
            VDD = float(input("\n  Voltaje de alimentación VDD (V): "))
            excursion_max = None
        else:
            print("❌ Opción no válida")
            return
        
        IDSS = float(input("  IDSS - Corriente de saturación (mA): ")) / 1000
        VP = float(input("  VP - Voltaje de pinch-off (V, negativo para canal N): "))
        IDQ = float(input("  Corriente de drain IDQ (mA): ")) / 1000
        
        RL_input = input("  Resistencia de carga RL (kΩ) [Enter para calcular]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        RS_input = input("  Resistencia de source RS (kΩ) [0 para calcular]: ")
        RS = float(RS_input) * 1000 if RS_input.strip() else 0
        
        calc = CalculadoraJFET()
        resultado = calc.calcular(
            ganancia=ganancia,
            VDD=VDD,
            excursion_max=excursion_max,
            IDSS=IDSS,
            VP=VP,
            IDQ_objetivo=IDQ,
            RL=RL,
            RS=RS,
            mostrar=True
        )
        
        tipo_texto = "Canal N" if tipo == '1' else "Canal P"
        print(f"\n💡 Tipo de JFET: {tipo_texto}")
        
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_analizador_mosfet():
    """Menú interactivo para analizar circuito MOSFET"""
    print("\n" + "="*70)
    print("ANALIZADOR DE CIRCUITO MOSFET")
    print("="*70)
    
    try:
        print("\nTipo de MOSFET:")
        print("  1. Incremento (Enhancement) - Normalmente OFF")
        print("  2. Decremento (Depletion) - Normalmente ON")
        tipo = input("  Seleccione (1/2): ")
        
        print("\nIngrese los parámetros del circuito:")
        VDD = float(input("  VDD (V): "))
        RD = float(input("  RD (kΩ): ")) * 1000
        RS = float(input("  RS (kΩ): ")) * 1000
        R1 = float(input("  R1 (MΩ): ")) * 1e6
        R2 = float(input("  R2 (MΩ): ")) * 1e6
        
        RL_input = input("  RL (kΩ) [Enter si no hay]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        K = float(input("  K (mA/V²): ")) / 1000
        VT = float(input("  Voltaje umbral VT (V): "))
        
        bypass = input("  ¿Tiene capacitor de bypass en RS? (s/n): ").lower() == 's'
        
        analizador = AnalizadorMOSFET(
            VDD=VDD, RD=RD, RS=RS, R1=R1, R2=R2, RL=RL,
            K=K, VT=VT, CS_bypass=bypass
        )
        
        analizador.imprimir_resultados()
        
        tipo_texto = "Incremento (Enhancement)" if tipo == '1' else "Decremento (Depletion)"
        print(f"\n💡 Tipo de MOSFET: {tipo_texto}")
            
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_analizador_jfet():
    """Menú interactivo para analizar circuito JFET"""
    print("\n" + "="*70)
    print("ANALIZADOR DE CIRCUITO JFET")
    print("="*70)
    
    try:
        print("\nTipo de JFET:")
        print("  1. Canal N (más común) - Decremento")
        print("  2. Canal P - Decremento")
        tipo = input("  Seleccione (1/2): ")
        
        print("\nIngrese los parámetros del circuito:")
        VDD = float(input("  VDD (V): "))
        RD = float(input("  RD (kΩ): ")) * 1000
        RS = float(input("  RS (kΩ): ")) * 1000
        
        print("\n  Configuración de polarización:")
        print("    1. Autopolarización (VG = 0)")
        print("    2. Divisor de voltaje (R1, R2)")
        config = input("  Seleccione (1/2): ")
        
        if config == '2':
            R1 = float(input("  R1 (MΩ): ")) * 1e6
            R2 = float(input("  R2 (MΩ): ")) * 1e6
        else:
            R1 = R2 = None
        
        RL_input = input("  RL (kΩ) [Enter si no hay]: ")
        RL = float(RL_input) * 1000 if RL_input.strip() else None
        
        IDSS = float(input("  IDSS (mA): ")) / 1000
        VP = float(input("  VP (V, negativo para canal N): "))
        
        bypass = input("  ¿Tiene capacitor de bypass en RS? (s/n): ").lower() == 's'
        
        analizador = AnalizadorJFET(
            VDD=VDD, RD=RD, RS=RS, R1=R1, R2=R2, RL=RL,
            IDSS=IDSS, VP=VP, CS_bypass=bypass
        )
        
        analizador.imprimir_resultados()
        
        tipo_texto = "Canal N (Decremento)" if tipo == '1' else "Canal P (Decremento)"
        print(f"\n💡 Tipo de JFET: {tipo_texto}")
            
    except KeyboardInterrupt:
        print("\n\nOperación cancelada.")
    except Exception as e:
        print(f"\n❌ Error: {e}")

def menu_principal():
    """Menú principal interactivo"""
    while True:
        print("\n" + "="*70)
        print("🔌 CALCULADORA DE AMPLIFICADORES CON TRANSISTORES")
        print("="*70)
        print("\n¿Qué desea hacer?")
        print("\n  DISEÑADORES (calcular resistencias desde especificaciones):")
        print("    1. Diseñador BJT")
        print("    2. Diseñador MOSFET")
        print("    3. Diseñador JFET")
        print("\n  ANALIZADORES (analizar circuito existente):")
        print("    4. Analizador BJT")
        print("    5. Analizador MOSFET")
        print("    6. Analizador JFET")
        print("\n  0. Salir")
        
        try:
            opcion = input("\nSeleccione una opción: ").strip()
            
            if opcion == '1':
                menu_diseñador_bjt()
            elif opcion == '2':
                menu_diseñador_mosfet()
            elif opcion == '3':
                menu_diseñador_jfet()
            elif opcion == '4':
                menu_analizador_bjt()
            elif opcion == '5':
                menu_analizador_mosfet()
            elif opcion == '6':
                menu_analizador_jfet()
            elif opcion == '0':
                print("\n¡Hasta luego! 👋\n")
                break
            else:
                print("\n❌ Opción no válida")
                
            if opcion in ['1', '2', '3', '4', '5', '6']:
                continuar = input("\n¿Desea realizar otra operación? (s/n): ")
                if continuar.lower() != 's':
                    print("\n¡Hasta luego! 👋\n")
                    break
                    
        except KeyboardInterrupt:
            print("\n\n¡Hasta luego! 👋\n")
            break
        except EOFError:
            print("\n\n¡Hasta luego! 👋\n")
            break


if __name__ == "__main__":
    menu_principal()
