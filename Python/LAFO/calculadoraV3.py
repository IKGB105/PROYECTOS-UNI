import tkinter as tk
from tkinter import messagebox, scrolledtext, simpledialog
import numpy as np
import math


def complejo_a_fasor(z):
    r = abs(z)
    ang = math.degrees(math.atan2(z.imag, z.real))
    return f"{r:.4g}∠{ang:.4g}°"

class FasorCalculator:
    def __init__(self, root):
        self.root = root
        self.root.title("Calculadora de Sistemas con Fasores y Complejos")

        self.size = 3
        self.history = []

        # ============================
        # FRAME PRINCIPAL CON 2 COLUMNAS
        # ============================
        main_frame = tk.Frame(root)
        main_frame.pack(fill="both", expand=True)

        # COLUMNA IZQUIERDA (MATRIZ E INSTRUCCIONES)
        left = tk.Frame(main_frame)
        left.pack(side="left", padx=10, pady=10)

        instrucciones_texto = (
            "📌 Cómo ingresar valores:\n"
            "Puedes escribir valores como complejos o fasores.\n"
            "✅ Complejos (rectangular): 3+4j, -2j, 5, 1.2-3j\n"
            "✅ Fasores (polar): 10∠30°, 5∠-90, 3∠0°, 2.5∠45deg\n"
            "Ángulo siempre en grados. Máximo tamaño: 10x10."
        )
        tk.Label(left, text=instrucciones_texto, justify="left", anchor="w", font=("Arial", 10)).pack(pady=5)

        tk.Button(left, text="Cambiar tamaño", command=self.change_size).pack(pady=5)

        self.frame_matrix = tk.Frame(left)
        self.frame_matrix.pack(pady=10)
        self.build_matrix()

        tk.Button(left, text="Resolver", command=self.solve).pack(pady=10)

        # COLUMNA DERECHA (HISTORIAL)
        right = tk.Frame(main_frame)
        right.pack(side="right", padx=10, pady=10)

        tk.Label(right, text="Historial de soluciones:").pack()
        self.history_box = scrolledtext.ScrolledText(right, width=40, height=20, state="disabled")
        self.history_box.pack(pady=10)

        tk.Label(right, text="Sistemas guardados:").pack()
        self.listbox = tk.Listbox(right, width=40, height=6)
        self.listbox.pack()
        tk.Button(right, text="Cargar sistema", command=self.load_history).pack(pady=5)

    # ============================
    # MATRIZ
    # ============================
    def build_matrix(self):
        for w in self.frame_matrix.winfo_children():
            w.destroy()

        self.entries_A = []
        for i in range(self.size):
            row = []
            for j in range(self.size):
                e = tk.Entry(self.frame_matrix, width=12)
                e.grid(row=i, column=j, padx=3, pady=3)
                e.insert(0, "1∠0")  # por defecto fasor 1∠0
                row.append(e)
            self.entries_A.append(row)

        tk.Label(self.frame_matrix, text="|").grid(row=0, column=self.size, rowspan=self.size)

        self.entries_b = []
        for i in range(self.size):
            e = tk.Entry(self.frame_matrix, width=12)
            e.grid(row=i, column=self.size + 1, padx=3, pady=3)
            e.insert(0, "0")
            self.entries_b.append(e)

    def parse_value(self, text):
        text = text.replace(" ", "")
        if "∠" in text:
            r, ang = text.split("∠")
            r = float(r)
            ang = np.deg2rad(float(ang))
            return r * (np.cos(ang) + 1j * np.sin(ang))
        return complex(text)

    # ============================
    # SOLVER
    # ============================
    def solve(self):
        try:
            A = np.zeros((self.size, self.size), dtype=complex)
            b = np.zeros(self.size, dtype=complex)

            for i in range(self.size):
                for j in range(self.size):
                    A[i, j] = self.parse_value(self.entries_A[i][j].get())
                b[i] = self.parse_value(self.entries_b[i].get())

            x = np.linalg.solve(A, b)

            # Historial
            self.history.append((A.copy(), b.copy(), x.copy()))
            self.listbox.insert(tk.END, f"Sistema #{len(self.history)} ({self.size}x{self.size})")

            # Mostrar solución
            result_str = "\n".join([f"x{i+1} = {val:.4f}" for i, val in enumerate(x)]) # {val} 
            messagebox.showinfo("Solución", result_str)

            # Agregar al historial impreso
            A_fasor = [[complejo_a_fasor(A[i, j]) for j in range(self.size)] for i in range(self.size)]
            b_fasor = [complejo_a_fasor(b[i]) for i in range(self.size)]
            x_fasor = [complejo_a_fasor(x[i]) for i in range(self.size)]
            self.add_to_history_view(A, A_fasor, b, b_fasor, x, x_fasor)

        except Exception as e:
            messagebox.showerror("Error", f"Entrada inválida o matriz singular.\n\n{e}")

    def add_to_history_view(self, A, A_fasor, b, b_fasor, x, x_fasor):
        self.history_box.configure(state="normal")
        idx = len(self.history)
        self.history_box.insert(tk.END, f"\n=== SOLUCIÓN #{idx} ===\n\n")

        self.history_box.insert(tk.END, "A (fasores):\n")
        for row in A_fasor:
            self.history_box.insert(tk.END, "  " + "  ".join(row) + "\n")

        self.history_box.insert(tk.END, "b (fasores):\n")
        for val in b_fasor:
            self.history_box.insert(tk.END, f"  {val}\n")

        self.history_box.insert(tk.END, "Solución (fasores):\n")
        for i, val in enumerate(x_fasor):
            self.history_box.insert(tk.END, f"  x{i+1} = {val}\n")

        self.history_box.insert(tk.END, "\n---------------------------------\n")
        self.history_box.configure(state="disabled")
        self.history_box.yview(tk.END)

    def load_history(self):
        sel = self.listbox.curselection()
        if not sel:
            return
        idx = sel[0]
        A, b, _ = self.history[idx]

        self.size = len(b)
        self.build_matrix()

        for i in range(self.size):
            for j in range(self.size):
                self.entries_A[i][j].delete(0, tk.END)
                self.entries_A[i][j].insert(0, complejo_a_fasor(A[i, j]))

            self.entries_b[i].delete(0, tk.END)
            self.entries_b[i].insert(0, complejo_a_fasor(b[i]))

    def change_size(self):
        new_size = simpledialog.askinteger("Nuevo tamaño", "Ingresa el tamaño de la matriz (máx 10):", minvalue=1, maxvalue=10)
        if new_size:
            self.size = new_size
            self.build_matrix()

root = tk.Tk()
app = FasorCalculator(root)
root.mainloop()