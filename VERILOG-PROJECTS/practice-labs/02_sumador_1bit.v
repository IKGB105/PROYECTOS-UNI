// Práctica 2: Sumador de 1 bit usando puertas lógicas

module Sumador_1bit(
    input wire A, 
    input wire B, 
    output wire sum
    output wire carry
);

    // Suma de 1 bit (XOR)
    assign sum = A ^ B;
    assign carry = A & B; // Carry de la suma (AND)

endmodule