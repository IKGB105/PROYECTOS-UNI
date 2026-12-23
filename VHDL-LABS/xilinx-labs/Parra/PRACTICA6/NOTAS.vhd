--IKER GARCÃ•A BARRERA
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;
entity NOTAS is
Port ( CLK : in STD_LOGIC;
buzzer : out STD_LOGIC);
end NOTAS;
architecture Behavioral of NOTAS is
	signal contador : STD_LOGIC_VECTOR(4 downto 0) := "00000";
	signal silencio : STD_LOGIC;
	signal burrito: STD_LOGIC;
	signal EN : STD_LOGIC;
	signal tono : STD_LOGIC_VECTOR(16 downto 0) := "00000000000000000";
	signal Q : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal estadoSiguiente : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal octava : STD_LOGIC_VECTOR(27 downto 0) :="0000000000000000000000000000";
	signal octavaSiguiente : STD_LOGIC_VECTOR(27 downto 0) :="0000000000000000000000000000";
	
begin
Q <= estadoSiguiente when clk'event and clk = '1' and EN = '1';
estadoSiguiente <= Q + '1' when Q < (tono*"10") else "0000000000000000000";
buzzer <= '1' when (Q < tono) and EN = '1' and burrito = '1' else '0' ;
burrito <= '0' when octavaSiguiente > "10001111000011010001011111" and silencio = '1' else '1';

octavaSiguiente <= octava + "1010" when octava <= "100011110000110100011000000" else "0000000000000000000000000000"; --10001111000011010001100000
octava <= octavaSiguiente when clk'event and clk = '1';

contador <= contador + '1' when clk'event and clk = '1' and octavaSiguiente = "00000000000000000000000000";
EN <= '0' when octava <= "0" else '1';

with contador select
	tono <=  "10010100001000011" when "00000", -- Mi2
			"10010100001000011" when "00001", -- Mi2
			"01100010110111100" when "00010", -- Si2
			"10100110010001100" when "00011", -- Re2
			"00111001111000001" when "00100", -- ReSos2
			"00111001111000001" when "00101", -- ReSos2
			"10100110010001100" when "00110", -- Re2
			"01100010110111100" when "00111", -- Si2
			"10001011110100010" when "01000", -- Fa2
			"10001011110100010" when "01001", -- Fa2
			"10001011110100010" when "01010", -- Fa2
			"10100110010001100" when "01011", -- Re2
			"10010100001000011" when "01100", -- Mi2
			"10010100001000011" when "01101", -- Mi2
			"10100110010001100" when "01110", -- Re2
			"01100010110111100" when "01111", -- Si2
			"01100010110111100" when "10000", -- Si2
			"10100110010001100" when "10001", -- Re2
			"10100110010001100" when "10010", -- Re2
			"10001011110100010" when "10011", -- Fa2
			"10001011110100010" when "10100", -- Fa2
			"10000011111110001" when "10101", -- FaSos2
			"10000011111110001" when "10110", -- FaSos2
			"01111100100100000" when "10111", -- Sol2
			"11111001001000000" when "11000", -- SolSos2
			"11111001001000000" when "11001", -- SolSos2
			"11011101111100101" when "11010", -- La2
			"11010001011111100" when "11011", -- LaSos2
			"00000000000000000" when others;

with contador select
silencio <= '0' when "00000", -- Mi2
			'1' when "00001", -- Mi2
			'1' when "00010", -- Si2
			'1' when "00011", -- Re2
			'0' when "00100", -- ReSos2
			'1' when "00101", -- ReSos2
			'1' when "00110", -- Re2
			'1' when "00111", -- Si2
			'0' when "01000", -- Fa2
			'1' when "01001", -- Fa2
			'1' when "01010", -- Fa2
			'1' when "01011", -- Re2
			'0' when "01100", -- Mi2
			'1' when "01101", -- Mi2
			'1' when "01110", -- Re2
			'0' when "01111", -- Si2
			'1' when "10000", -- Si2
			'0' when "10001", -- Re2
			'1' when "10010", -- Re2
			'0' when "10011", -- Fa2
			'1' when "10100", -- Fa2
			'0' when "10101", -- FaSos2
			'1' when "10110", -- FaSos2
			'1' when "10111", -- Sol2
			'0' when "11000", -- SolSos2
			'1' when "11001", -- SolSos2
			'1' when "11010", -- La2
			'1' when "11011", -- LaSos2
			'0' When others;
			
end Behavioral;

