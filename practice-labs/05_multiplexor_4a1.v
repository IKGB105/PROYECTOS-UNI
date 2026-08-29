// Práctica 5: Multiplexor 4:1

module Multiplexor_4a1(
    input wire [3:0] A, 
    input wire [3:0] B,
    input wire [3:0] C,
    input wire [3:0] D, 
    input wire [1:0] sel,
    output wire [3:0] Y
);
    // Esta línea selecciona cuál entrada (A, B, C o D) se conecta a la salida Y según el valor de sel:
    // Si sel = 00, Y = A
    // Si sel = 01, Y = B
    // Si sel = 10, Y = C
    // Si sel = 11, Y = D
    // Utiliza el operador condicional ternario anidado para lograrlo de forma compacta.
    assign Y = sel[0] ? (sel[1] ? D : C) : (sel[1] ? B : A);

    // Forma extendida usando operadores lógicos:
    // Cada término activa la entrada correspondiente según el valor de sel
    // Y = (A si sel=00) | (B si sel=01) | (C si sel=10) | (D si sel=11)
    // Descomenta la siguiente línea para usar esta opción:
    // assign Y = ({4{~sel[1] & ~sel[0]}} & A) |
    //             ({4{~sel[1] &  sel[0]}} & B) |
    //             ({4{ sel[1] & ~sel[0]}} & C) |
    //             ({4{ sel[1] &  sel[0]}} & D);
endmodule