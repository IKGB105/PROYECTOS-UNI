// Práctica 1: Puertas lógicas básicas (AND, OR, NOT, XOR)

module Compuertas_Logicas(
    input wire A, 
    input wire B, 
    output wire AND_out,
    output wire OR_out,
    output wire NOT_A_out,
    output wire XOR_out

);

    // Puerta AND
    assign AND_out = A & B;

    // Puerta OR
    assign OR_out = A | B;

    // Puerta NOT (inversión de A)
    assign NOT_A_out = ~A;

    // Puerta XOR
    assign XOR_out = A ^ B;
endmodule