# Explicación de always, begin y sintaxis en Verilog

## always
El bloque `always` en Verilog se utiliza para describir lógica que debe evaluarse cada vez que cambian ciertas señales (sensibilidad). Es fundamental para describir circuitos secuenciales y combinacionales.

### Sintaxis básica
```verilog
always @(lista_de_sensibilidad) begin
    // instrucciones
end
```

- `@(lista_de_sensibilidad)`: Indica cuándo se ejecuta el bloque. Puede ser:
  - `@(*)` para lógica combinacional (se ejecuta cuando cambia cualquier señal usada dentro del bloque).
  - `@(posedge clk)` para lógica secuencial (se ejecuta en el flanco de subida de un reloj).

- `begin ... end`: Permite agrupar varias instrucciones dentro del bloque always. Si solo hay una instrucción, no es obligatorio, pero es buena práctica usarlo para claridad.

## Ejemplo combinacional
```verilog
always @(*) begin
    if (A > B)
        salida = 1;
    else
        salida = 0;
end
```

## Ejemplo secuencial
```verilog
always @(posedge clk) begin
    registro <= dato;
end
```

## Notas importantes
- Las variables asignadas dentro de un always deben ser de tipo `reg`.
- El bloque always no implica memoria a menos que se use con un reloj.
- Es útil para describir lógica compleja que no se puede expresar con una sola asignación `assign`.

## Resumen
- `always @(*)` → lógica combinacional
- `always @(posedge clk)` → lógica secuencial
- `begin ... end` agrupa varias instrucciones

Puedes consultar más ejemplos o pedir una explicación de casos específicos si lo necesitas.