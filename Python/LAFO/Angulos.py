import customtkinter as ctk
import math
import tkinter.messagebox as messagebox

# Configurar apariencia
ctk.set_appearance_mode("Dark")
ctk.set_default_color_theme("blue")

class CalculadoraTrigonometrica(ctk.CTk):
    def __init__(self):
        super().__init__()
        
        self.title("Calculadora - Ley de Senos y Cosenos")
        self.geometry("800x600")
        self.resizable(True, True)
        
        # Variables para almacenar los valores del triángulo
        self.a = ctk.StringVar(value="")
        self.b = ctk.StringVar(value="")
        self.c = ctk.StringVar(value="")
        self.A = ctk.StringVar(value="")
        self.B = ctk.StringVar(value="")
        self.C = ctk.StringVar(value="")
        
        self.crear_interfaz()
    
    def crear_interfaz(self):
        # Frame principal
        main_frame = ctk.CTkFrame(self)
        main_frame.pack(padx=20, pady=20, fill="both", expand=True)
        
        # Título
        titulo = ctk.CTkLabel(main_frame, text="Calculadora de Triángulos", 
                             font=ctk.CTkFont(size=20, weight="bold"))
        titulo.pack(pady=10)
        
        # Frame para entrada de datos
        input_frame = ctk.CTkFrame(main_frame)
        input_frame.pack(pady=10, fill="x", padx=10)
        
        # Subtítulo
        subtitulo = ctk.CTkLabel(input_frame, text="Ingrese los valores conocidos (deje vacíos los desconocidos):",
                               font=ctk.CTkFont(size=14))
        subtitulo.grid(row=0, column=0, columnspan=6, pady=10)
        
        # Etiquetas
        ctk.CTkLabel(input_frame, text="Lado a:").grid(row=1, column=0, padx=5, pady=5)
        ctk.CTkLabel(input_frame, text="Lado b:").grid(row=1, column=2, padx=5, pady=5)
        ctk.CTkLabel(input_frame, text="Lado c:").grid(row=1, column=4, padx=5, pady=5)
        ctk.CTkLabel(input_frame, text="Ángulo A:").grid(row=3, column=0, padx=5, pady=5)
        ctk.CTkLabel(input_frame, text="Ángulo B:").grid(row=3, column=2, padx=5, pady=5)
        ctk.CTkLabel(input_frame, text="Ángulo C:").grid(row=3, column=4, padx=5, pady=5)
        
        # Campos de entrada para lados
        entry_a = ctk.CTkEntry(input_frame, textvariable=self.a, width=80)
        entry_a.grid(row=2, column=0, padx=5, pady=5)
        
        entry_b = ctk.CTkEntry(input_frame, textvariable=self.b, width=80)
        entry_b.grid(row=2, column=2, padx=5, pady=5)
        
        entry_c = ctk.CTkEntry(input_frame, textvariable=self.c, width=80)
        entry_c.grid(row=2, column=4, padx=5, pady=5)
        
        # Campos de entrada para ángulos
        entry_A = ctk.CTkEntry(input_frame, textvariable=self.A, width=80)
        entry_A.grid(row=4, column=0, padx=5, pady=5)
        
        entry_B = ctk.CTkEntry(input_frame, textvariable=self.B, width=80)
        entry_B.grid(row=4, column=2, padx=5, pady=5)
        
        entry_C = ctk.CTkEntry(input_frame, textvariable=self.C, width=80)
        entry_C.grid(row=4, column=4, padx=5, pady=5)
        
        # Unidades
        ctk.CTkLabel(input_frame, text="(unidades)").grid(row=2, column=1, padx=5)
        ctk.CTkLabel(input_frame, text="(unidades)").grid(row=2, column=3, padx=5)
        ctk.CTkLabel(input_frame, text="(unidades)").grid(row=2, column=5, padx=5)
        ctk.CTkLabel(input_frame, text="(grados)").grid(row=4, column=1, padx=5)
        ctk.CTkLabel(input_frame, text="(grados)").grid(row=4, column=3, padx=5)
        ctk.CTkLabel(input_frame, text="(grados)").grid(row=4, column=5, padx=5)
        
        # Botones
        button_frame = ctk.CTkFrame(main_frame)
        button_frame.pack(pady=10)
        
        ctk.CTkButton(button_frame, text="Calcular", command=self.calcular).pack(side="left", padx=5)
        ctk.CTkButton(button_frame, text="Limpiar", command=self.limpiar).pack(side="left", padx=5)
        ctk.CTkButton(button_frame, text="Instrucciones", command=self.mostrar_instrucciones).pack(side="left", padx=5)
        
        # Frame para resultados
        self.result_frame = ctk.CTkFrame(main_frame)
        self.result_frame.pack(pady=10, fill="x", padx=10)
        
        self.result_label = ctk.CTkLabel(self.result_frame, text="Resultados aparecerán aquí", 
                                       font=ctk.CTkFont(size=12))
        self.result_label.pack(pady=10)
    
    def grados_a_radianes(self, grados):
        return grados * math.pi / 180
    
    def radianes_a_grados(self, radianes):
        return radianes * 180 / math.pi
    
    def es_numero(self, valor):
        try:
            float(valor)
            return True
        except ValueError:
            return False
    
    def calcular(self):
        try:
            # Obtener valores y convertir a float si no están vacíos
            a = float(self.a.get()) if self.a.get() else None
            b = float(self.b.get()) if self.b.get() else None
            c = float(self.c.get()) if self.c.get() else None
            A = float(self.A.get()) if self.A.get() else None
            B = float(self.B.get()) if self.B.get() else None
            C = float(self.C.get()) if self.C.get() else None
            
            # Contar valores conocidos
            valores_conocidos = sum(1 for x in [a, b, c, A, B, C] if x is not None)
            
            if valores_conocidos < 3:
                messagebox.showerror("Error", "Se necesitan al menos 3 valores conocidos")
                return
            
            # Resolver el triángulo
            self.resolver_triangulo(a, b, c, A, B, C)
            
        except ValueError:
            messagebox.showerror("Error", "Por favor ingrese valores numéricos válidos")
    
    def resolver_triangulo(self, a, b, c, A, B, C):
        # Esta función implementa la lógica para resolver el triángulo
        # usando ley de senos y cosenos
        
        max_iteraciones = 10
        for _ in range(max_iteraciones):
            # Ley de senos: a/sen(A) = b/sen(B) = c/sen(C)
            
            # Si tenemos dos lados y un ángulo opuesto, o dos ángulos y un lado
            if a and b and A and not B:
                B = self.radianes_a_grados(math.asin(b * math.sin(self.grados_a_radianes(A)) / a))
            if a and b and B and not A:
                A = self.radianes_a_grados(math.asin(a * math.sin(self.grados_a_radianes(B)) / b))
            if a and c and A and not C:
                C = self.radianes_a_grados(math.asin(c * math.sin(self.grados_a_radianes(A)) / a))
            if a and c and C and not A:
                A = self.radianes_a_grados(math.asin(a * math.sin(self.grados_a_radianes(C)) / c))
            if b and c and B and not C:
                C = self.radianes_a_grados(math.asin(c * math.sin(self.grados_a_radianes(B)) / b))
            if b and c and C and not B:
                B = self.radianes_a_grados(math.asin(b * math.sin(self.grados_a_radianes(C)) / c))
            
            # Si tenemos dos ángulos, encontrar el tercero
            if A and B and not C:
                C = 180 - A - B
            if A and C and not B:
                B = 180 - A - C
            if B and C and not A:
                A = 180 - B - C
            
            # Ley de cosenos para lados
            if a and b and C and not c:
                c = math.sqrt(a**2 + b**2 - 2*a*b*math.cos(self.grados_a_radianes(C)))
            if a and c and B and not b:
                b = math.sqrt(a**2 + c**2 - 2*a*c*math.cos(self.grados_a_radianes(B)))
            if b and c and A and not a:
                a = math.sqrt(b**2 + c**2 - 2*b*c*math.cos(self.grados_a_radianes(A)))
            
            # Ley de cosenos para ángulos
            if a and b and c and not A:
                A = self.radianes_a_grados(math.acos((b**2 + c**2 - a**2) / (2*b*c)))
            if a and b and c and not B:
                B = self.radianes_a_grados(math.acos((a**2 + c**2 - b**2) / (2*a*c)))
            if a and b and c and not C:
                C = self.radianes_a_grados(math.acos((a**2 + b**2 - c**2) / (2*a*b)))
            
            # Verificar si ya tenemos todos los valores
            if all(x is not None for x in [a, b, c, A, B, C]):
                break
        
        # Actualizar la interfaz con los resultados
        self.actualizar_resultados(a, b, c, A, B, C)
    
    def actualizar_resultados(self, a, b, c, A, B, C):
        resultado = f"""
        RESULTADOS DEL TRIÁNGULO:
        
        Lados:
        • a = {a:.4f} unidades
        • b = {b:.4f} unidades  
        • c = {c:.4f} unidades
        
        Ángulos:
        • A = {A:.4f}°
        • B = {B:.4f}°
        • C = {C:.4f}°
        
        Verificación: A + B + C = {A + B + C:.4f}° (debe ser 180°)
        """
        
        self.result_label.configure(text=resultado)
        
        # Actualizar también los campos de entrada
        self.a.set(f"{a:.4f}")
        self.b.set(f"{b:.4f}")
        self.c.set(f"{c:.4f}")
        self.A.set(f"{A:.4f}")
        self.B.set(f"{B:.4f}")
        self.C.set(f"{C:.4f}")
    
    def limpiar(self):
        self.a.set("")
        self.b.set("")
        self.c.set("")
        self.A.set("")
        self.B.set("")
        self.C.set("")
        self.result_label.configure(text="Resultados aparecerán aquí")
    
    def mostrar_instrucciones(self):
        instrucciones = """
        INSTRUCCIONES DE USO:
        
        1. Ingrese al menos 3 valores conocidos del triángulo
        2. Deje vacíos los valores que desea calcular
        3. Haga clic en 'Calcular'
        
        COMBINACIONES VÁLIDAS:
        • LLL (3 lados) - Usa ley de cosenos
        • LAL (2 lados y ángulo incluido) - Usa ley de cosenos
        • AAL (2 ángulos y 1 lado) - Usa ley de senos
        • LLA (2 lados y ángulo no incluido) - Usa ley de senos
        
        NOTA: La suma de los ángulos siempre debe ser 180°
        """
        messagebox.showinfo("Instrucciones", instrucciones)

if __name__ == "__main__":
    app = CalculadoraTrigonometrica()
    app.mainloop()