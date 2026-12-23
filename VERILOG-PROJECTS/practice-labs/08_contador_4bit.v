// Práctica 8: Contador ascendente y descendente de 4 bits

module contador_4bit (
    input clk,          // Reloj
    input rst,          // Reset asíncrono
    input enable,       // Habilitación del contador
    input dir,          // Dirección: 1 para ascendente, 0 para descendente
    output reg [3:0] count // Salida del contador de 4 bits
);

always @(posedge clk or posedge rst) begin
    if (rst) begin
        count <= 4'b0000; // Reiniciar el contador a 0
    end else if (enable) begin
        if (dir) begin
            count <= count + 1; // Contar hacia arriba
        end else begin
            count <= count - 1; // Contar hacia abajo
        end        
    end
end

endmodule