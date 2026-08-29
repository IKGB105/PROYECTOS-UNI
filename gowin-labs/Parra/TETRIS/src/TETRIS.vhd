--IKER GARCÍA BARRERA
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;
entity NOTAS is
Port ( CLK : in STD_LOGIC; BOTON: in std_logic; 
buzzer : out STD_LOGIC);
end NOTAS;
architecture Behavioral of NOTAS is
	signal contador : STD_LOGIC_VECTOR(6 downto 0) := "0000000";
	signal silencio : STD_LOGIC;
	signal burrito: STD_LOGIC;
	signal EN : STD_LOGIC;
	signal tono : STD_LOGIC_VECTOR(15 downto 0) := "0000000000000000"; --0000000000000000
	signal Q : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal estadoSiguiente : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal octava : STD_LOGIC_VECTOR(27 downto 0) :="0000000000000000000000000000";
	signal octavaSiguiente : STD_LOGIC_VECTOR(27 downto 0) :="0000000000000000000000000000";

    signal C4  : STD_LOGIC_VECTOR(15 downto 0) := "1100100101101000"; -- C4
    signal CM4: STD_LOGIC_VECTOR(15 downto 0) := "1011110111000111"; -- C#4
    signal D4   : STD_LOGIC_VECTOR(15 downto 0) := "1011001111000000"; -- D4
    signal DM4 : STD_LOGIC_VECTOR(15 downto 0) := "1010100100100000"; -- D#4
    signal E4   : STD_LOGIC_VECTOR(15 downto 0) := "1010000000000000"; -- E4
    signal F4   : STD_LOGIC_VECTOR(15 downto 0) := "1001011011011111"; -- F4
    signal FM4  : STD_LOGIC_VECTOR(15 downto 0) := "1000110111110110"; -- F#4
    signal G4  : STD_LOGIC_VECTOR(15 downto 0) := "1000011001100001"; -- G4
    signal GM4 : STD_LOGIC_VECTOR(15 downto 0) := "0111111100000000"; -- G#4
    signal A4   : STD_LOGIC_VECTOR(15 downto 0) := "0111100000100000"; -- A4
    signal Am4  : STD_LOGIC_VECTOR(15 downto 0) := "0111000100000000"; -- A#4
    signal B4   : STD_LOGIC_VECTOR(15 downto 0) := "0110101001111111"; -- B4

    signal C5   : STD_LOGIC_VECTOR(15 downto 0) := "0110010010110100"; -- C5
    signal CM5  : STD_LOGIC_VECTOR(15 downto 0) := "0101111011100011"; -- C#5
    signal D5   : STD_LOGIC_VECTOR(15 downto 0) := "0101100111100000"; -- D5
    signal DM5 : STD_LOGIC_VECTOR(15 downto 0) := "0101010010010000"; -- D#5
    signal E5   : STD_LOGIC_VECTOR(15 downto 0) := "0101000000000000"; -- E5
    signal F5   : STD_LOGIC_VECTOR(15 downto 0) := "0100101101101111"; -- F5
    signal FM5  : STD_LOGIC_VECTOR(15 downto 0) := "0100011011111011"; -- F#5
    signal G5  : STD_LOGIC_VECTOR(15 downto 0) := "0100001100110000"; -- G5
    signal GM5 : STD_LOGIC_VECTOR(15 downto 0) := "0011111110000000"; -- G#5
    signal A5   : STD_LOGIC_VECTOR(15 downto 0) := "0011110000010000"; -- A5
    signal AM5  : STD_LOGIC_VECTOR(15 downto 0) := "0011100010000000"; -- A#5
    signal B5   : STD_LOGIC_VECTOR(15 downto 0) := "0011010100111111"; -- B5

    signal C6   : STD_LOGIC_VECTOR(15 downto 0) := "0011001001011010"; -- C5

begin
Q <= estadoSiguiente when clk'event and clk = '1' and EN = '1';
estadoSiguiente <= Q + '1' when Q < (tono*"10") else "0000000000000000000";
buzzer <= '1' when (Q < tono) and EN = '1' and burrito = '1' else '0' ;
burrito <= '0' when octavaSiguiente > "1110100101010000100011" and silencio = '1' else '1'; --1001101110001011000010000  10193672

octavaSiguiente <= octava + "1" when octava <= "1110100101010000110011" else "0000000000000000000000000000"; --100110111000100011000011000 --40772364
octava <= octavaSiguiente when clk'event and clk = '1';

contador <= contador + '1' when clk'event and clk = '1' and octavaSiguiente = "00000000000000000000000000";
EN <= '0' when octava <= "0" else '1';

with contador select
tono <=     
            E5 when "0000001", 
            E5 when "0000010", 
            B4 when "0000011", 
            C5 when "0000100", 
            D5 when "0000101", 
            D5 when "0000110", 
            C5 when "0000111", 
            B4 when "0001000", 
            A4 when "0001001", 
            A4 when "0001010", 
            A4 when "0001011", 
            C5 when "0001100", 
            E5 when "0001101", 
            E5 when "0001110", 
            D5 when "0001111", 
            C5 when "0010000", 
            B4 when "0010001", 
            B4 when "0010010", 
            C5 when "0010011", 
            D5 when "0010100", 
            D5 when "0010101", 
            E5 when "0010110", 
            E5 when "0010111", 
            C5 when "0011000", 
            C5 when "0011001", 
            A4 when "0011010", 
            A4 when "0011011", 
            A4 when "0011100", 
            A4 when "0011101", 
            B4 when "0011110", 
            C5 when "0011111", 

            D5 when "0100000", 
            D5 when "0100001", 
            F5 when "0100010", 
            A5 when "0100011", 
            A5 when "0100100", 
            G5 when "0100101", 
            F5 when "0100110", 
            E5 when "0100111", 
            E5 when "0101000", 
            C5 when "0101001", 
            E5 when "0101010", 
            E5 when "0101011", 
            D5 when "0101100", 
            C5 when "0101101", 
            B4 when "0101110", 
            B4 when "0101111", 
            B4 when "0110000", 
            C5 when "0110001", 
            D5 when "0110010", 
            D5 when "0110011", 
            E5 when "0110100", 
            E5 when "0110101", 
            C5 when "0110110", 
            C5 when "0110111", 
            A4 when "0111000", 
            A4 when "0111001", 
            A4 when "0111010", 
            A4 when "0111011", 
            -- when "111100", 
            -- when "111101", 
            -- when "111110", 
            -- when "111111", 
            
            E5 when "1000000", 
            E5 when "1000001", 
            E5 when "1000010", 
            E5 when "1000011", 
            C5 when "1000100", 
            C5 when "1000101", 
            C5 when "1000110", 
            C5 when "1000111", 
            D5 when "1001000", 
            D5 when "1001001", 
            D5 when "1001010", 
            D5 when "1001011", 
            B4 when "1001100", 
            B4 when "1001101", 
            B4 when "1001110", 
            B4 when "1001111", 
            C5 when "1010000", 
            C5 when "1010001", 
            C5 when "1010010", 
            C5 when "1010011", 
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
            E5 when "1100001", 
            E5 when "1100010", 
            E5 when "1100011", 
            E5 when "1100100", 
            C5 when "1100101", 
            C5 when "1100110", 
            C5 when "1100111", 
            C5 when "1101000", 
            D5 when "1101001", 
            D5 when "1101010", 
            D5 when "1101011", 
            D5 when "1101100", 
            B4 when "1101101", 
            B4 when "1101110", 
            B4 when "1101111",
            B4 when "1110000", 
            
            C5 when "1110001", 
            C5 when "1110010", 
            E5 when "1110011", 
            E5 when "1110100", 
            A5 when "1110101", 
            A5 when "1110110", 
            Gm5 when "1110111", 
            Gm5 when "1111000", 
            "0000000000000000" when others;  -- Default case (silence)



with contador select
silencio <= '0' when "0000000", -- G4
			'0' When others;
			
end Behavioral;