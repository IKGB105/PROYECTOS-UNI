// Modulo VGA
module VGA (
    input clk,          // Reloj
    input rst,          // Reset asíncrono
    input [1:0] filter_enable,    // 00=normal, 01=invertido, 10=grayscale, 11=threshold
    output reg [9:0] x, // Contador horizontal
    output reg [9:0] y, // Contador vertical
    output reg hsync,   // Señal de sincronización horizontal
    output reg vsync,   // Señal de sincronización vertical
    output reg [7:0] r, // Salida de color RGB (8 bits)
    output reg [7:0] g, // Salida de color RGB (8 bits)
    output reg [7:0] b  // Salida de color RGB (8 bits)
);

localparam H_VISIBLE = 640;
localparam H_FRONT   = 16;
localparam H_SYNC    = 96;
localparam H_BACK    = 48;
localparam H_TOTAL   = H_VISIBLE + H_FRONT + H_SYNC + H_BACK; // 800

localparam V_VISIBLE = 480;
localparam V_FRONT   = 10;
localparam V_SYNC    = 2;
localparam V_BACK    = 33;
localparam V_TOTAL   = V_VISIBLE + V_FRONT + V_SYNC + V_BACK; // 525

localparam IMAGE_PIXELS = H_VISIBLE * V_VISIBLE;

reg [23:0] image_mem [0:IMAGE_PIXELS-1]; // Formato por pixel: RRRRRRRR_GGGGGGGG_BBBBBBBB
wire [18:0] pixel_addr;
wire [18:0] pixel_row_base;
wire [7:0] r_src;
wire [7:0] g_src;
wire [7:0] b_src;
wire [9:0] gray_sum_div3;
wire [7:0] gray;
integer i;

assign pixel_row_base = y * 19'd640;
assign pixel_addr = pixel_row_base + {9'd0, x};
assign r_src = image_mem[pixel_addr][23:16];
assign g_src = image_mem[pixel_addr][15:8];
assign b_src = image_mem[pixel_addr][7:0];
assign gray_sum_div3 = ({2'b00, r_src} + {2'b00, g_src} + {2'b00, b_src}) / 10'd3;
assign gray = gray_sum_div3[7:0];

initial begin
    for (i = 0; i < IMAGE_PIXELS; i = i + 1) begin
        image_mem[i] = 24'h000000;
    end
    $readmemh("imagen.hex", image_mem);
end

always @(posedge clk or posedge rst) begin
    if (rst) begin
        x <= 10'd0;
        y <= 10'd0;
        hsync <= 1'b1;
        vsync <= 1'b1;
        r <= 8'h00;
        g <= 8'h00;
        b <= 8'h00;
    end else begin
        // Contadores de barrido
        if (x == H_TOTAL - 1) begin
            x <= 10'd0;
            if (y == V_TOTAL - 1) begin
                y <= 10'd0;
            end else begin
                y <= y + 10'd1;
            end
        end else begin
            x <= x + 10'd1;
        end

        // Pulsos de sincronía (activos en bajo)
        hsync <= ~((x >= (H_VISIBLE + H_FRONT)) && (x < (H_VISIBLE + H_FRONT + H_SYNC)));
        vsync <= ~((y >= (V_VISIBLE + V_FRONT)) && (y < (V_VISIBLE + V_FRONT + V_SYNC)));

        // Video en área visible
        if ((x < H_VISIBLE) && (y < V_VISIBLE)) begin
            case (filter_enable)
                2'b00: begin // Sin filtro
                    r <= r_src;
                    g <= g_src;
                    b <= b_src;
                end
                2'b01: begin // Filtro de inversión de colores
                    r <= ~r_src;
                    g <= ~g_src;
                    b <= ~b_src;
                end
                2'b10: begin // Filtro de escala de grises
                    r <= gray;
                    g <= gray;
                    b <= gray;
                end
                2'b11: begin // Filtro de umbralización
                    if (gray > 8'd128) begin
                        r <= 8'hFF;
                        g <= 8'hFF;
                        b <= 8'hFF;
                    end else begin
                        r <= 8'h00;
                        g <= 8'h00;
                        b <= 8'h00;
                    end
                end
                default: begin
                    r <= r_src;
                    g <= g_src;
                    b <= b_src;
                end
            endcase
        end else begin
            r <= 8'h00;
            g <= 8'h00;
            b <= 8'h00;
        end
    end
end

endmodule
