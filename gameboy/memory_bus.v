module memory_bus (
    input wire clk,              // Main clock input (4.194304 MHz)
    input wire rst,              // System reset signal

    input wire cpu_enable,       // High for 1 cycle every 4 (1.05 MHz)
    input wire write_enable,     // Enable for the write operation
    input wire read_enable,      // Enable for the read operation    

    input wire [15:0] address,   // Address bus for memory access
    input wire [7:0] data_to_write, // Data bus for writing to memory

    output reg [7:0] data_from_memory // Data bus for reading from memory
);
    // Boot ROM of 256 bytes
    reg [7:0] boot_rom [0:255];

    // Cartridge ROM of 32KB (32768 bytes)
    reg [7:0] cartridge_rom [0:32767];

    // Video RAM of 8KB (8192 bytes)
    reg [7:0] vram [0:8191];

    // Work ram of 8KB (8192 bytes)
    reg [7:0] wram [0:8191];

    // Flag/register to indicate if the boot ROM is active (initially true)
    reg boot_rom_active;

    // Interrupt enable register (8 bits)
    reg [7:0] interrupt_enable;

    always @(posedge clk or posedge rst) begin
        if (rst) begin
            // Reset logic for memory bus signals
            boot_rom_active <= 1; // Activate boot ROM on reset
            interrupt_enable <= 8'b00000000; // Clear interrupt enable register
            data_from_memory <= 8'b00000000; // Clear data output bus

        end else begin
            if (cpu_enable) begin
                if (write_enable) begin
                    // Perform write operation to memory at the specified address with data_to_write
                    if (address == 16'hFF50) begin
                        // Boot ROM disable register: la CPU escribe 0x01 aqui al final del boot
                        if (data_to_write == 8'h01) begin
                            boot_rom_active <= 0; // Se apaga para siempre
                        end

                    end else if (boot_rom_active && address >= 16'h0000 && address <= 16'h7FFF) begin
                        // Boot ROM activo: 0x0000-0x00FF es boot_rom, 0x0100-0x7FFF es cartridge.
                        // Ninguno es escribible, se ignora la escritura.

                    end else if (address >= 16'h0000 && address <= 16'h7FFF) begin
                        // Cartridge ROM (boot ya inactivo): tampoco escribible, se ignora igual

                    end else if (address >= 16'h8000 && address <= 16'h9FFF) begin
                        // Write to Video RAM (VRAM), addressing with 13 bits
                        vram[address[12:0]] <= data_to_write;

                    end else if (address >= 16'hC000 && address <= 16'hDFFF) begin
                        // Write to Work RAM (WRAM), addressing with 13 bits
                        wram[address[12:0]] <= data_to_write;

                    end else if (address == 16'hFFFF) begin
                        // Write to Interrupt Enable Register
                        interrupt_enable <= data_to_write;
                    end

                end else if (read_enable) begin
                    // Perform read operation from memory at the specified address
                    if (boot_rom_active && address <= 16'h00FF) begin
                        // Addressing Boot ROM with 8 bits
                        data_from_memory <= boot_rom[address[7:0]];

                    end else if (address >= 16'h0000 && address <= 16'h7FFF) begin
                        // Read from Cartridge ROM, addressing with 15 bits
                        data_from_memory <= cartridge_rom[address[14:0]];

                    end else if (address >= 16'h8000 && address <= 16'h9FFF) begin
                        // Read from Video RAM (VRAM), addressing with 13 bits
                        data_from_memory <= vram[address[12:0]];

                    end else if (address >= 16'hC000 && address <= 16'hDFFF) begin
                        // Read from Work RAM (WRAM), addressing with 13 bits
                        data_from_memory <= wram[address[12:0]];

                    end else if (address == 16'hFFFF) begin
                        // Read from Interrupt Enable Register
                        data_from_memory <= interrupt_enable;

                    end else begin
                        // For addresses not mapped to any memory, return 0
                        data_from_memory <= 8'b00000000;
                    end
                end
            end
        end
    end
endmodule