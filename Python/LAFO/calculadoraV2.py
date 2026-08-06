#!/usr/bin/env python3
import tkinter as tk
from tkinter import messagebox, scrolledtext
import numpy as np
import math
import re

# ======================
#  CONVERSIONES
# ======================

def fasor_a_complejo(texto):
    texto = texto.replace(" ", "").lower()

    match = re.match(r"([+-]?\d+(\.\d+)?)(∠)([+-]?\d+(\.\d+)?)(°|deg)?", texto)
    
    if match:
        r = float(match.group(1))
        ang = float(match.group(4))
        rad = math.radians(ang)
        return complex(r * math.cos(rad), r * math.sin(rad))

    return complex(texto)


def complejo_a_fasor(z):
    r = abs(z)
    ang = math.degrees(math.atan2(z.imag, z.real))
    return f"{r:.4g}∠{ang:.4g}°"


# ======================
#  APLICACIÓN TKINTER
# ======================

class MatrixApp:
    def __init__(self, root, n):
        self.root = root
        self.n = n
        self.root.title("Sistema complejo/fasores con historial recargable")

        # HISTORIAL INTERNO
        self.historial = []  # ← lista de diccionarios

        # -------------------------------------------
        # INSTRUCCIONES ARRIBA DE LA MATRIZ
        # -------------------------------------------
        instrucciones_frame = tk.LabelFrame(root, text="Instrucciones", padx=10, pady=10)
        instrucciones_frame.pack(pady=10, fill="x")

        instrucciones_texto = (
            "📌 Cómo ingresar valores:\n"
            "Puedes escribir valores como **complejos** o **fasores**.\n\n"
            "✅ Complejos (rectangular):\n"
            "   3+4j     -2j     5     1.2-3j\n\n"
            "✅ Fasores (polar):\n"
            "   10∠30°    5∠-90    3∠0°    2.5∠45deg\n\n"
            "✅ Notas importantes:\n"
            "• Ángulo siempre en grados\n"
            "• Se acepta °, deg o nada (10∠30 / 10∠30° / 10∠30deg)\n\n"
            "📌 Tamaño máximo recomendado:\n"
            "   Hasta 10×10 para rendimiento fluido."
        )

        label_instrucciones = tk.Label(
            instrucciones_frame,
            text=instrucciones_texto,
            justify="left",
            anchor="w",
            font=("Arial", 10),
        )
        label_instrucciones.pack(fill="x")

        # -------------------------------------------
        # FRAME IZQUIERDO (matrices)
        # -------------------------------------------
        main_frame = tk.Frame(root)
        main_frame.pack(side=tk.LEFT, padx=10, pady=10)

        tk.Label(main_frame, text="Matriz A (complejos o fasores)").grid(row=0, column=0, columnspan=n)
        tk.Label(main_frame, text="Vector b").grid(row=0, column=n, columnspan=1)

        self.entries_A = [[None]*n for _ in range(n)]
        self.entries_b = [None]*n

        for i in range(n):
            for j in range(n):
                e = tk.Entry(main_frame, width=12)
                e.grid(row=i+1, column=j, padx=2, pady=2)
                e.insert(0, "1∠0")
                self.entries_A[i][j] = e

        for i in range(n):
            e = tk.Entry(main_frame, width=12)
            e.grid(row=i+1, column=n, padx=4)
            e.insert(0, "0")
            self.entries_b[i] = e

        tk.Button(main_frame, text="Resolver", command=self.solve).grid(
            row=n+2, column=0, columnspan=n+1, pady=10
        )

        # -------------------------------------------
        # FRAME DERECHO (historial)
        # -------------------------------------------
        self.history_frame = tk.Frame(root)
        self.history_frame.pack(side=tk.RIGHT, padx=10, pady=10)

        tk.Label(self.history_frame, text="Historial de soluciones").pack()

        self.history_box = scrolledtext.ScrolledText(
            self.history_frame, width=55, height=25, state="disabled"
        )
        self.history_box.pack()

        # -------------------------------------------
        # LISTBOX PARA CARGAR SISTEMAS PASADOS
        # -------------------------------------------
        tk.Label(self.history_frame, text="Sistemas guardados:").pack(pady=5)

        self.listbox = tk.Listbox(self.history_frame, width=40, height=6)
        self.listbox.pack()

        tk.Button(self.history_frame, text="Cargar sistema", command=self.cargar_sistema).pack(pady=5)

        self.solution_count = 0


    # -------------------------------------------
    # GUARDAR EN HISTORIAL REAL
    # -------------------------------------------
    def add_to_real_history(self, A, b):
        self.historial.append({
            "A": A.copy(),
            "b": b.copy(),
        })
        self.listbox.insert(tk.END, f"Sistema #{len(self.historial)} ({self.n}x{self.n})")

    # -------------------------------------------
    # RELLENAR INTERFAZ
    # -------------------------------------------
    def llenar_interfaz(self, A, b):
        for i in range(self.n):
            for j in range(self.n):
                self.entries_A[i][j].delete(0, tk.END)
                self.entries_A[i][j].insert(0, complejo_a_fasor(A[i, j]))

            self.entries_b[i].delete(0, tk.END)
            self.entries_b[i].insert(0, complejo_a_fasor(b[i, 0]))

    # -------------------------------------------
    # CARGAR SISTEMA ELEGIDO
    # -------------------------------------------
    def cargar_sistema(self):
        idx = self.listbox.curselection()
        if not idx:
            messagebox.showerror("Error", "Selecciona un sistema del historial.")
            return

        sistema = self.historial[idx[0]]
        self.llenar_interfaz(sistema["A"], sistema["b"])


    # -------------------------------------------
    # AGREGAR TEXTO AL HISTORIAL VISUAL
    # -------------------------------------------
    def add_to_history(self, A, A_fasor, b, b_fasor, x, x_fasor):
        self.solution_count += 1
        self.history_box.configure(state="normal")

        self.history_box.insert(tk.END, f"\n=== SOLUCIÓN #{self.solution_count} ===\n\n")

        self.history_box.insert(tk.END, "A (complejos):\n")
        for row in A:
            self.history_box.insert(tk.END, "  " + "  ".join(str(v) for v in row) + "\n")

        self.history_box.insert(tk.END, "\nA (fasores):\n")
        for row in A_fasor:
            self.history_box.insert(tk.END, "  " + "  ".join(row) + "\n")

        self.history_box.insert(tk.END, "\nb (complejos):\n")
        for val in b:
            self.history_box.insert(tk.END, f"  {val[0]}\n")

        self.history_box.insert(tk.END, "\nb (fasores):\n")
        for val in b_fasor:
            self.history_box.insert(tk.END, f"  {val}\n")

        self.history_box.insert(tk.END, "\nSolución (complejos):\n")
        for i in range(self.n):
            self.history_box.insert(tk.END, f"  x{i+1} = {x[i,0]}\n")

        self.history_box.insert(tk.END, "\nSolución (fasores):\n")
        for i in range(self.n):
            self.history_box.insert(tk.END, f"  x{i+1} = {x_fasor[i]}\n")

        self.history_box.insert(tk.END, "\n---------------------------------\n")

        self.history_box.configure(state="disabled")
        self.history_box.yview(tk.END)


    # -------------------------------------------
    # RESOLVER
    # -------------------------------------------
    def solve(self):
        try:
            A = np.zeros((self.n, self.n), dtype=complex)
            b = np.zeros((self.n, 1), dtype=complex)

            # Leer A
            for i in range(self.n):
                for j in range(self.n):
                    texto = self.entries_A[i][j].get()
                    A[i, j] = fasor_a_complejo(texto)

            # Leer b
            for i in range(self.n):
                b[i, 0] = fasor_a_complejo(self.entries_b[i].get())

            # Resolver
            x = np.linalg.solve(A, b)

            # Convertir a fasores
            A_fasor = [[complejo_a_fasor(A[i,j]) for j in range(self.n)] for i in range(self.n)]
            b_fasor = [complejo_a_fasor(b[i,0]) for i in range(self.n)]
            x_fasor = [complejo_a_fasor(x[i,0]) for i in range(self.n)]

            sol = "\n".join([
                f"x{i+1} = {x[i,0]}   →   {x_fasor[i]}"
                for i in range(self.n)
            ])
            messagebox.showinfo("Solución", sol)

            # GUARDAR HISTORIAL REAL
            self.add_to_real_history(A, b)

            # HISTORIAL VISUAL
            self.add_to_history(A, A_fasor, b, b_fasor, x, x_fasor)

        except Exception as e:
            messagebox.showerror("Error", f"Entrada inválida o matriz singular.\n\n{e}")


# -------------------------------------------
# VENTANA PARA PEDIR TAMAÑO
# -------------------------------------------
def ask_size():
    sel = tk.Toplevel()
    sel.title("Tamaño del sistema")

    tk.Label(sel, text="Tamaño n de la matriz (n x n):").pack(pady=5)
    entry = tk.Entry(sel)
    entry.pack(pady=5)
    entry.insert(0, "3")

    def confirm():
        try:
            n = int(entry.get())
            if n < 1:
                raise ValueError
            sel.destroy()
            root = tk.Tk()
            MatrixApp(root, n)
            root.mainloop()
        except:
            messagebox.showerror("Error", "Introduce un entero válido (n ≥ 1).")

    tk.Button(sel, text="Aceptar", command=confirm).pack(pady=10)


if __name__ == "__main__":
    root = tk.Tk()
    root.withdraw()
    ask_size()
    root.mainloop()
