// Práctica 3: Sumador de 4 bits (combinacional)

module Sumador_4bit(
    input wire [3:0] A, 
    input wire [3:0] B, 
    output wire [3:0] sum,
    output wire carry
);

    wire c1, c2, c3; // acarreos intermedios

    // Bit 0
    assign sum[0] = A[0] ^ B[0];
    assign c1 = A[0] & B[0];

    // Bit 1
    assign sum[1] = A[1] ^ B[1] ^ c1;
    assign c2 = (A[1] & B[1]) | (A[1] & c1) | (B[1] & c1);

    // Bit 2
    assign sum[2] = A[2] ^ B[2] ^ c2;
    assign c3 = (A[2] & B[2]) | (A[2] & c2) | (B[2] & c2);

    // Bit 3
    assign sum[3] = A[3] ^ B[3] ^ c3;
    assign carry = (A[3] & B[3]) | (A[3] & c3) | (B[3] & c3);

endmodule