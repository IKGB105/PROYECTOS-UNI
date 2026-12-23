#!/usr/bin/env python3
"""
Validador de Red Neuronal XOR
==============================
Replica exactamente la arquitectura del STM32F411 para validar resultados.

Red Neuronal XOR (2-layer perceptron):
  - Entrada: 2 neuronas (x1, x2)
  - Capa oculta: 2 neuronas con activación sigmoid
  - Salida: 1 neurona con activación sigmoid
  - Función de pérdida: MSE (Mean Squared Error)
  - Algoritmo: Backpropagation

Parámetros de entrenamiento:
  - Learning rate: 2.0
  - Max iteraciones: 20000
  - Early stop loss: 0.05
  - Report cada 200 iteraciones
"""

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.lines import Line2D
from typing import Tuple, List

class XORNetwork:
    """Red neuronal XOR con arquitectura idéntica a STM32"""
    
    def __init__(self, lr: float = 2.0):
        self.lr = lr
        self.w1 = np.random.randn(2, 2) * 0.5
        self.b1 = np.zeros(2)
        self.w2 = np.random.randn(2) * 0.5
        self.b2 = 0.0
        self.loss_history = []
        self.iteration_count = 0
    
    @staticmethod
    def sigmoid(x):
        return 1.0 / (1.0 + np.exp(-np.clip(x, -500, 500)))
    
    @staticmethod
    def sigmoid_derivative(y):
        return y * (1.0 - y)
    
    def forward(self, X):
        z_h = np.dot(X, self.w1) + self.b1
        h = self.sigmoid(z_h)
        z_o = np.dot(h, self.w2) + self.b2
        y_pred = self.sigmoid(z_o)
        return y_pred, h, z_h
    
    def backward(self, X, y_true, y_pred, h, z_h):
        N = X.shape[0]
        error_output = y_pred - y_true
        delta_output = error_output * self.sigmoid_derivative(y_pred)
        dw2 = np.dot(h.T, delta_output) / N
        db2 = np.mean(delta_output)
        delta_hidden = np.outer(delta_output, self.w2) * self.sigmoid_derivative(h)
        dw1 = np.dot(X.T, delta_hidden) / N
        db1 = np.mean(delta_hidden, axis=0)
        self.w2 -= self.lr * dw2
        self.b2 -= self.lr * db2
        self.w1 -= self.lr * dw1
        self.b1 -= self.lr * db1
    
    def train(self, X, y, max_iterations=20000, early_stop_loss=0.05, report_every=200, verbose=True):
        best_loss = float('inf')
        for epoch in range(max_iterations):
            y_pred, h, z_h = self.forward(X)
            loss = np.mean((y_pred - y) ** 2)
            self.loss_history.append(loss)
            best_loss = min(best_loss, loss)
            self.backward(X, y, y_pred, h, z_h)
            if (epoch + 1) % report_every == 0 and verbose:
                print(f"Iteración {epoch + 1:5d} | Loss: {loss:.8f}")
            if loss <= early_stop_loss:
                if verbose:
                    print(f"\n✅ Convergencia alcanzada en iteración {epoch + 1}")
                    print(f"   Pérdida final: {loss:.8f}")
                self.iteration_count = epoch + 1
                break
            self.iteration_count = epoch + 1
        return {
            'final_loss': best_loss,
            'iterations': self.iteration_count,
            'converged': best_loss <= early_stop_loss
        }
    
    def predict(self, X):
        y_pred, _, _ = self.forward(X)
        return y_pred
    
    def predict_xor_points(self):
        points = np.array([[0.0,0.0],[0.0,1.0],[1.0,0.0],[1.0,1.0]])
        predictions = self.predict(points)
        return {'00': predictions[0], '01': predictions[1], '10': predictions[2], '11': predictions[3]}


def main():
    print("=" * 70)
    print("VALIDADOR DE RED NEURONAL XOR - STM32F411")
    print("=" * 70)
    
    X_train = np.array([[0.0,0.0],[0.0,1.0],[1.0,0.0],[1.0,1.0]])
    y_train = np.array([0.0, 1.0, 1.0, 0.0])
    
    print("\n📊 DATOS DE ENTRENAMIENTO:")
    print("-" * 70)
    print("Entrada (X1, X2) | Salida Esperada (XOR)")
    print("-" * 70)
    for i in range(len(X_train)):
        print(f"({X_train[i][0]:.1f}, {X_train[i][1]:.1f})       |        {y_train[i]:.1f}")
    
    print("\n🔧 PARÁMETROS DE ENTRENAMIENTO:")
    print("-" * 70)
    print(f"Learning Rate:          2.0")
    print(f"Max Iteraciones:        20000")
    print(f"Early Stop Loss:        0.05")
    print(f"Report Every:           200 iteraciones")
    print(f"Función de Pérdida:     MSE (Mean Squared Error)")
    print(f"Activación:             Sigmoid")
    
    print("\n🚀 ENTRENANDO RED NEURONAL...")
    print("-" * 70)
    
    net = XORNetwork(lr=2.0)
    training_info = net.train(X_train, y_train, max_iterations=20000, early_stop_loss=0.05, report_every=200, verbose=True)
    
    print("\n" + "=" * 70)
    print("📈 RESULTADOS FINALES")
    print("=" * 70)
    print(f"\n✓ Iteraciones:          {training_info['iterations']}")
    print(f"✓ Pérdida Final:        {training_info['final_loss']:.8f}")
    print(f"✓ Convergencia:         {'✅ SÍ' if training_info['converged'] else '⚠️  NO (parcial)'}")
    
    print("\n🎯 PREDICCIONES FINALES:")
    print("-" * 70)
    print("Entrada (X1, X2) | Salida Esperada | Salida Predicha | Error")
    print("-" * 70)
    
    predictions = net.predict_xor_points()
    expected = {'00': 0.0, '01': 1.0, '10': 1.0, '11': 0.0}
    
    for key in ['00', '01', '10', '11']:
        x1 = float(key[0])
        x2 = float(key[1])
        pred = predictions[key]
        exp = expected[key]
        error = abs(pred - exp)
        print(f"({x1:.1f}, {x2:.1f})       |       {exp:.1f}        |     {pred:.6f}    | {error:.6f}")
    
    print("\n" + "=" * 70)
    print("🏗️  ARQUITECTURA DE RED")
    print("=" * 70)
    print(f"\n  Capa Oculta (w1):")
    print(f"    w1[0] = [{net.w1[0][0]:+.6f}, {net.w1[1][0]:+.6f}]")
    print(f"    w1[1] = [{net.w1[0][1]:+.6f}, {net.w1[1][1]:+.6f}]")
    print(f"    b1    = [{net.b1[0]:+.6f}, {net.b1[1]:+.6f}]")
    print(f"\n  Capa Salida (w2):")
    print(f"    w2    = [{net.w2[0]:+.6f}, {net.w2[1]:+.6f}]")
    print(f"    b2    = {net.b2:+.6f}")
    
    # ── GRÁFICOS ──────────────────────────────────────────────────────────────
    fig, axes = plt.subplots(1, 3, figsize=(18, 5))
    fig.suptitle('Red Neuronal XOR - STM32F411', fontsize=14, fontweight='bold')
    
    # --- Subplot 1: Convergencia ---
    ax1 = axes[0]
    ax1.plot(net.loss_history, 'b-', linewidth=1.5, label='Pérdida (MSE)')
    ax1.axhline(y=0.05, color='r', linestyle='--', label='Early Stop (0.05)')
    ax1.set_xlabel('Iteración', fontsize=11)
    ax1.set_ylabel('Pérdida (MSE)', fontsize=11)
    ax1.set_title('Convergencia', fontsize=12, fontweight='bold')
    ax1.set_yscale('log')
    ax1.grid(True, alpha=0.3)
    ax1.legend()
    
    # --- Subplot 2: Predicciones vs Esperado ---
    ax2 = axes[1]
    keys = ['00', '01', '10', '11']
    expected_vals  = [expected[k]    for k in keys]
    predicted_vals = [predictions[k] for k in keys]
    x_pos = np.arange(len(keys))
    width = 0.35
    ax2.bar(x_pos - width/2, expected_vals,  width, label='Esperado', color='green', alpha=0.7)
    ax2.bar(x_pos + width/2, predicted_vals, width, label='Predicho', color='blue',  alpha=0.7)
    ax2.set_xlabel('Entrada XOR', fontsize=11)
    ax2.set_ylabel('Valor de Salida', fontsize=11)
    ax2.set_title('Predicciones XOR', fontsize=12, fontweight='bold')
    ax2.set_xticks(x_pos)
    ax2.set_xticklabels([f'({k[0]},{k[1]})' for k in keys])
    ax2.set_ylim([0, 1.1])
    ax2.legend()
    ax2.grid(True, alpha=0.3, axis='y')
    
    # --- Subplot 3: Rectas de decisión de los 2 perceptrones ocultos ---
    ax3 = axes[2]
    
    # Puntos XOR
    xor_points = np.array([[0,0],[0,1],[1,0],[1,1]])
    xor_labels  = np.array([0, 1, 1, 0])
    pt_colors = ['red' if l == 0 else 'blue' for l in xor_labels]
    ax3.scatter(xor_points[:,0], xor_points[:,1], c=pt_colors, s=180, zorder=5,
                edgecolors='black', linewidths=1.5)
    for pt, lbl in zip(xor_points, xor_labels):
        ax3.annotate(f'({pt[0]},{pt[1]})={lbl}',
                     xy=pt, xytext=(pt[0]+0.06, pt[1]+0.06), fontsize=9)
    
    # Recta de cada neurona oculta: w0*x1 + w1*x2 + b = 0  =>  x2 = -(w0*x1 + b)/w1
    x1_range = np.linspace(-0.5, 1.5, 300)
    line_colors = ['orange', 'purple']
    
    for i in range(2):
        w0 = net.w1[0][i]   # peso desde x1 hacia neurona oculta i
        w1 = net.w1[1][i]   # peso desde x2 hacia neurona oculta i
        b  = net.b1[i]
        label = f'Perceptrón {i+1}:  {w0:+.3f}·x1 {w1:+.3f}·x2 {b:+.3f} = 0'
        if abs(w1) > 1e-6:
            x2_line = -(w0 * x1_range + b) / w1
            ax3.plot(x1_range, x2_line, color=line_colors[i], linewidth=2.5,
                     linestyle='--', label=label)
        else:
            xv = -b / w0 if abs(w0) > 1e-6 else 0
            ax3.axvline(x=xv, color=line_colors[i], linewidth=2.5,
                        linestyle='--', label=label)
    
    ax3.set_xlim(-0.5, 1.5)
    ax3.set_ylim(-0.5, 1.5)
    ax3.set_xlabel('x1', fontsize=11)
    ax3.set_ylabel('x2', fontsize=11)
    ax3.set_title('Rectas de Decisión\n(Neuronas Ocultas)', fontsize=12, fontweight='bold')
    ax3.axhline(0, color='black', linewidth=0.5)
    ax3.axvline(0, color='black', linewidth=0.5)
    ax3.grid(True, alpha=0.3)
    
    # Leyenda combinada: clases + rectas
    legend_classes = [
        Line2D([0],[0], marker='o', color='w', markerfacecolor='red',  markersize=10, label='Clase 0 (XOR=0)'),
        Line2D([0],[0], marker='o', color='w', markerfacecolor='blue', markersize=10, label='Clase 1 (XOR=1)'),
    ]
    ax3.legend(handles=legend_classes + ax3.get_lines(), fontsize=8, loc='upper right')
    
    plt.tight_layout()
    
    output_path = '/home/tostada105/Proyects/Escuela/Metodos Numericos/Tareas/XOR/P3Metodos/xor_validation_plot.png'
    plt.savefig(output_path, dpi=150, bbox_inches='tight')
    print(f"\n✅ Gráfico guardado en: {output_path}")
    plt.show()
    
    print("\n" + "=" * 70)
    print("✅ VALIDACIÓN COMPLETADA")
    print("=" * 70)
    for key in ['00', '01', '10', '11']:
        exp  = expected[key]
        pred = predictions[key]
        status = "✅" if abs(pred - exp) < 0.2 else "⚠️"
        print(f"  {status} XOR({key[0]},{key[1]}) = {pred:.6f}")


if __name__ == "__main__":
    main()