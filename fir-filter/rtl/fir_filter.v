// Filtro FIR (Finite Impulse Response) en Verilog

module fir_filter (
    input clk, // Señal de reloj
    input enable, // Señal de habilitación del filtro
    input rst, // Señal de reinicio del filtro
    input signed [DATA_WIDTH:0] signal_ADC, // Señal de entrada del ADC (16 bits)
    
    output reg [DATA_WIDTH:0] signal_FIR
);
    parameter NUM_COEF = 31; // Número de taps (coeficientes) del filtro FIR -1
    parameter DATA_WIDTH = 15; // Ancho de datos de la señal de entrada y salida -1
    localparam RESULT_WIDTH = 2*DATA_WIDTH + $clog2(NUM_COEF); // Ancho de datos del resultado de la convolución (suma ponderada)

    reg signed [DATA_WIDTH:0] signal [NUM_COEF:0]; // Buffer para almacenar las últimas 17 muestras de la señal de entrada
    reg signed [DATA_WIDTH:0] filter_coefficients [0:NUM_COEF]; // Coeficientes del filtro FIR (17 coeficientes)
    reg signed [RESULT_WIDTH:0] result; // Resultado de la convolución (suma ponderada de las muestras y los coeficientes)
    wire signed [RESULT_WIDTH:0] result_save; // Resultado de la convolución (suma ponderada de las muestras y los coeficientes)

    assign result_save = result >>> DATA_WIDTH;

    integer i;

    always @(posedge clk) begin
        if (rst) begin
            for (i = 0; i < NUM_COEF +1; i = i + 1) begin
                signal[i] <= 0;
            end
        end else if (enable) begin
            for (i = NUM_COEF; i > 0; i = i - 1) begin
                signal[i] <= signal[i-1];
            end
            signal[0] <= signal_ADC;
            signal_FIR <= result_save[DATA_WIDTH:0]; // Ajuste de escala para mantener la salida en 16 bits (desplazamiento a la derecha de 15 bits)
        end
    end

    initial begin
        $readmemh("../../coefficients/coefficients.hex", filter_coefficients);
    end

    always @(*) begin
        result = 0;
        for (i = 0; i < NUM_COEF +1; i = i + 1) begin
            result = result + ($signed(signal[i]) * $signed(filter_coefficients[i]));
        end
    end

endmodule
