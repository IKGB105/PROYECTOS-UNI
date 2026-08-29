// Práctica 6: Comparador de magnitud de 2 bits

module comparador_2bit (
    input [1:0] A, // Primer número de 2 bits
    input [1:0] B, // Segundo número de 2 bits
    output reg A_mayor_B, // Salida alta si A > B
    output reg A_menor_B, // Salida alta si A < B
    output reg A_igual_B   // Salida alta si A == B
);

    always @(*) begin
        if (A > B) begin
            A_mayor_B = 1;
            A_menor_B = 0;
            A_igual_B = 0;
        end else if (A < B) begin
            A_mayor_B = 0;
            A_menor_B = 1;
            A_igual_B = 0;
        end else begin
            A_mayor_B = 0;
            A_menor_B = 0;
            A_igual_B = 1;
        end
    end

endmodule