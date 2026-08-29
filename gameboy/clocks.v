module clocks (
    input wire clk,              // Main clock input (4.194304 MHz)
    input wire rst,              // System reset signal

    output reg cpu_enable,       // High for 1 cycle every 4 (1.05 MHz)
    output reg div_enable,       // High for 1 cycle every 256 (16.384 kHz)
    output reg ppu_hblank,       // End of horizontal line scan (456 cycles)
    output reg ppu_vblank,       // Vertical blanking period active
    output reg frame_done        // Full frame completed (at cycle 70,224)
    output reg [15:0] system_counter   // Free counter of 16 bits, unique source for DIV y TIMA
);

    // Hardware-friendly counters (No division operations needed)
    reg [1:0]  cpu_divider;       // Counts 0 to 3
    reg [7:0]  div_divider;       // Counts 0 to 255
    reg [8:0]  t_cycles_counter;  // Counts 0 to 455 (Cycles per line)
    reg [7:0]  line_counter;      // Counts 0 to 153 (Lines per frame)

    always @(posedge clk or posedge rst) begin
        if (rst) begin
            cpu_enable       <= 0;
            div_enable       <= 0;
            ppu_hblank       <= 0;
            ppu_vblank       <= 0;
            frame_done       <= 0;
            cpu_divider      <= 0;
            div_divider      <= 0;
            t_cycles_counter <= 0;
            line_counter     <= 0;
        end else begin
            
            // 1. CPU Enable (Every 4 cycles)
            cpu_divider <= cpu_divider + 1;
            if (cpu_divider == 3) begin
                cpu_enable <= 1;
            end else begin
                cpu_enable <= 0;
            end

            // 2. DIV Enable (Every 256 cycles)
            div_divider <= div_divider + 1;
            if (div_divider == 255) begin
                div_enable <= 1;
            end else begin
                div_enable <= 0;
            end

            // Default pulse resets
            ppu_hblank <= 0;
            frame_done <= 0;

            // 3. PPU Timing (Lines and Frames)
            if (t_cycles_counter == 455) begin
                t_cycles_counter <= 0;
                ppu_hblank       <= 1; // Signal that a line finished

                // Move to the next line
                if (line_counter == 153) begin
                    line_counter <= 0;
                    frame_done   <= 1; // Signal that the full frame finished!
                end else begin
                    line_counter <= line_counter + 1;
                end
            end else begin
                t_cycles_counter <= t_cycles_counter + 1;
            end

            // 4. V-Blank Logic (Lines 144 to 153)
            if (line_counter >= 144) begin
                ppu_vblank <= 1;
            end else begin
                ppu_vblank <= 0;
            end

        end
    end
endmodule