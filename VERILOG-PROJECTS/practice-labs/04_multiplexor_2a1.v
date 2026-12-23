// Práctica 4: Multiplexor 2:1


module Multiplexor_2a1(
    input wire [1:0] A, 
    input wire [1:0] B, 
    input wire sel,
    output wire [1:0] Y
);

    assign Y = sel ? B : A;

endmodule