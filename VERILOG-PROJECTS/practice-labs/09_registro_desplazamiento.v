// Práctica 9: Registro de desplazamiento

module registro_desplazamiento (
    input wire clk,          // Reloj
    input wire rst,          // Reset asíncrono
    input wire enable,       // Habilitación del registro
    input wire dir,          // Dirección: 1 para desplazamiento a la derecha, 0 para desplazamiento a la izquierda
    input wire [3:0] data_in, // Entrada de datos para cargar en el registro
    output reg [3:0] data_out // Salida del registro de desplazamiento
);

always @(posedge clk or posedge rst) begin
    if (rst) begin
        data_out <= 4'b0000; // Reiniciar el registro a 0
    end else if (enable) begin
        if (dir) begin
            // Desplazamiento a la derecha: el bit más significativo se llena con 0
            data_out <= {1'b0, data_out[3:1]};
        end else begin
            // Desplazamiento a la izquierda: el bit menos significativo se llena con 0
            data_out <= {data_out[2:0], 1'b0};
        end        
    end
end

endmodule