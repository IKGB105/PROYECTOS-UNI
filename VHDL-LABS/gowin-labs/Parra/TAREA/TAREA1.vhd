library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;
use IEEE.NUMERIC_STD.ALL;

entity MATRIX is
	Port ( clk: in STD_LOGIC; Direccional : in STD_LOGIC; Freno: in STD_LOGIC; LUZ : out std_logic_vector(2 downto 0));
end MATRIX;

architecture Behavioral of MATRIX is
	signal Q: std_logic_vector(1 downto 0) := "00";
	signal Sig: std_logic_vector(1 downto 0) := "00";

begin
    Sig <= Q + '1' when Q < 4 else "00";
    Q <= Sig when clk'event and clk= '1';

    SIG <=  Q + '1' when Q < 4 and Direccional = '1' else "00";
    
    LUZ <= "000" when Sig = "00" and Direccional = '1' else
           "001" when Sig = "01" and Direccional = '1' else
           "011" when Sig = "10" and Direccional = '1' else
           "111" when Freno = '1' and Direccional = '0' else
           "111" when Sig = "11" and Direccional = '1' else "000";
	end Behavioral;


    /*
            A3 when "0001011", 
            A3 when "0001100", 
            A3 when "0001101", 
            G3 when "0001110", 
            G3 when "0001111", 
            A3 when "0010000", 
            Am3 when "0010001", 
            A3 when "0010010", 
            G3 when "0010011", 
            G3 when "0010100", 

            F3 when "0010101", 
            E3 when "0010110", 
            D3 when "0010111", 
            E3 when "0011000", 
            E3 when "0011001", 
            E3 when "0011010", 
            Am3 when "0011011", 
            Am3 when "0011100", 
            Am3 when "0011101", 
            Am3 when "0011110", 
            Am3 when "0011111", 
            E3 when "0100000", 
            G3 when "0100001", 
            G3 when "0100010", 

            A4 when "0100011", 
            A4 when "0100100", 
            G4 when "0100101", 
            F4 when "0100110", 
            E4 when "0100111", 
            E4 when "0101000", 
            C4 when "0101001", 
            E4 when "0101010", 
            E4 when "0101011", 
            D4 when "0101100", 
            C4 when "0101101", 
            B4 when "0101110", 
            B4 when "0101111", 
            B4 when "0110000", 
            C4 when "0110001", 
            D4 when "0110010", 
            D4 when "0110011", 
            E4 when "0110100", 
            E4 when "0110101", 
            C4 when "0110110", 
            C4 when "0110111", 
            A4 when "0111000", 
            A4 when "0111001", 
            A4 when "0111010", 
            A4 when "0111011", 
            -- when "111100", 
            -- when "111101", 
            -- when "111110", 
            -- when "111111", 
            
            E4 when "1000000", 
            E4 when "1000001", 
            E4 when "1000010", 
            E4 when "1000011", 
            C4 when "1000100", 
            C4 when "1000101", 
            C4 when "1000110", 
            C4 when "1000111", 
            D4 when "1001000", 
            D4 when "1001001", 
            D4 when "1001010", 
            D4 when "1001011", 
            B4 when "1001100", 
            B4 when "1001101", 
            B4 when "1001110", 
            B4 when "1001111", 
            C4 when "1010000", 
            C4 when "1010001", 
            C4 when "1010010", 
            C4 when "1010011", 
            A4 when "1010100", 
            A4 when "1010101", 
            A4 when "1010110", 
            A4 when "1010111", 
            GM4 when "1011000", 
            GM4 when "1011001", 
            GM4 when "1011010", 
            GM4 when "1011011", 
            B4 when "1011100", 
            B4 when "1011101", 
            B4 when "1011110", 
            B4 when "1011111", 

            -- when "1100000", 
            E4 when "1100001", 
            E4 when "1100010", 
            E4 when "1100011", 
            E4 when "1100100", 
            C4 when "1100101", 
            C4 when "1100110", 
            C4 when "1100111", 
            C4 when "1101000", 
            D4 when "1101001", 
            D4 when "1101010", 
            D4 when "1101011", 
            D4 when "1101100", 
            B4 when "1101101", 
            B4 when "1101110", 
            B4 when "1101111",
            B4 when "1110000", 
            
            C4 when "1110001", 
            C4 when "1110010", 
            E4 when "1110011", 
            E4 when "1110100", 
            A4 when "1110101", 
            A4 when "1110110", 
            Gm4 when "1110111", 
            Gm4 when "1111000", */