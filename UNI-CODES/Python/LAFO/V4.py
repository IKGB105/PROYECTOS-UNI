import customtkinter as ctk
from tkinter import messagebox, simpledialog
import numpy as np
import math

ctk.set_appearance_mode("dark")
ctk.set_default_color_theme("green")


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
        # MAIN FRAME
        # ============================
        main_frame = ctk.CTkFrame(root)
        main_frame.pack(fill="both", expand=True, padx=10, pady=10)

        # LEFT COLUMN
        left = ctk.CTkFrame(main_frame)
        left.pack(side="left", padx=10, pady=10)

        instrucciones_texto = (
            "📌 Cómo ingresar valores:\n"
            "Puedes escribir valores como complejos o fasores.\n"
            "✅ Complejos: 3+4j, -2j, 5, 1.2-3j\n"
            "✅ Fasores: 10∠30°, 5∠-90, 3∠0°, 2.5∠45\n"
            "Ángulo siempre en grados. Máximo tamaño: 10x10."
        )

        ctk.CTkLabel(left, text=instrucciones_texto, justify="left", anchor="w").pack(pady=5)

        ctk.CTkButton(left, text="Cambiar tamaño", command=self.change_size).pack(pady=5)

        self.frame_matrix = ctk.CTkFrame(left)
        self.frame_matrix.pack(pady=10)

        self.build_matrix()

        ctk.CTkButton(left, text="Resolver", command=self.solve).pack(pady=10)

        # RIGHT COLUMN
        right = ctk.CTkFrame(main_frame)
        right.pack(side="right", padx=10, pady=10)

        ctk.CTkLabel(right, text="Historial de soluciones:").pack()
        self.history_box = ctk.CTkTextbox(right, width=400, height=350)
        self.history_box.pack(pady=10)

        ctk.CTkLabel(right, text="Sistemas guardados:").pack()
        self.listbox = ctk.CTkOptionMenu(
            right,
            values=["(vacío)"],
            command=self.load_history_option
        )
        self.listbox.pack(pady=5)

    # ============================
    # MATRIX BUILDER
    # ============================
    def build_matrix(self):
        for w in self.frame_matrix.winfo_children():
            w.destroy()

        self.entries_A = []
        for i in range(self.size):
            row = []
            for j in range(self.size):
                e = ctk.CTkEntry(self.frame_matrix, width=90)
                e.grid(row=i, column=j, padx=3, pady=3)
                e.insert(0, "1∠0")
                row.append(e)
            self.entries_A.append(row)

        ctk.CTkLabel(self.frame_matrix, text="|").grid(row=0, column=self.size, rowspan=self.size)

        self.entries_b = []
        for i in range(self.size):
            e = ctk.CTkEntry(self.frame_matrix, width=90)
            e.grid(row=i, column=self.size + 1, padx=3, pady=3)
            e.insert(0, "0")
            self.entries_b.append(e)

    # ============================
    # PARSER
    # ============================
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

            self.history.append((A.copy(), b.copy(), x.copy()))
            self.update_history_menu()

            result_str = "\n".join([f"x{i+1} = {val:.4f}" for i, val in enumerate(x)])
            messagebox.showinfo("Solución", result_str)

            A_f = [[complejo_a_fasor(A[i, j]) for j in range(self.size)] for i in range(self.size)]
            b_f = [complejo_a_fasor(b[i]) for i in range(self.size)]
            x_f = [complejo_a_fasor(x[i]) for i in range(self.size)]

            self.add_to_history_view(A_f, b_f, x_f)

        except Exception as e:
            messagebox.showerror("Error", f"Entrada inválida o matriz singular.\n\n{e}")

    def update_history_menu(self):
        items = [f"Sistema #{i+1} ({len(h[1])}x{len(h[1])})" for i, h in enumerate(self.history)]
        self.listbox.configure(values=items)

    def add_to_history_view(self, A_f, b_f, x_f):
        self.history_box.insert("end", "\n=== SOLUCIÓN ===\n\n")
        self.history_box.insert("end", "A (fasores):\n")
        for row in A_f:
            self.history_box.insert("end", "  " + "  ".join(row) + "\n")

        self.history_box.insert("end", "b:\n")
        for v in b_f:
            self.history_box.insert("end", f"  {v}\n")

        self.history_box.insert("end", "Solución:\n")
        for i, v in enumerate(x_f):
            self.history_box.insert("end", f"  x{i+1} = {v}\n")

        self.history_box.insert("end", "\n----------------------------\n")

    def load_history_option(self, option_text):
        idx = int(option_text.split("#")[1].split(" ")[0]) - 1
        A, b, _ = self.history[idx]

        self.size = len(b)
        self.build_matrix()

        for i in range(self.size):
            for j in range(self.size):
                self.entries_A[i][j].delete(0, "end")
                self.entries_A[i][j].insert(0, complejo_a_fasor(A[i, j]))

            self.entries_b[i].delete(0, "end")
            self.entries_b[i].insert(0, complejo_a_fasor(b[i]))

    def change_size(self):
        new_size = simpledialog.askinteger("Nuevo tamaño", "Ingresa el tamaño (máx 10):", minvalue=1, maxvalue=10)
        if new_size:
            self.size = new_size
            self.build_matrix()


root = ctk.CTk()
FasorCalculator(root)
root.mainloop()
