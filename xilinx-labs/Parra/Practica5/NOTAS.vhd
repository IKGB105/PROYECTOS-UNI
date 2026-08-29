--IKER GARCÏA BARRERA
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;
entity NOTAS is
	Port ( CLK : in STD_LOGIC;
			filas : out STD_LOGIC_VECTOR (3 downto 0);
			buzzer : out STD_LOGIC;
			columnas : in STD_LOGIC_VECTOR (3 downto 0));
end NOTAS;
	architecture Behavioral of NOTAS is
	signal contador : STD_LOGIC_VECTOR(1 downto 0) := "00";
	signal EN : STD_LOGIC;
	signal tono : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal Q : STD_LOGIC_VECTOR(19 downto 0) := "00000000000000000000";
	signal estadoSiguiente : STD_LOGIC_VECTOR(19 downto 0) := "00000000000000000000";

begin
Q <= estadoSiguiente when clk'event and clk = '1' and EN = '1';
estadoSiguiente <= Q + '1' when Q < (tono*"10") else "00000000000000000000";
buzzer <= '1' when (Q < tono and EN = '1') else '0';

contador <= contador + '1' when CLK'event and CLK='1' and EN = '0';
EN <= '0' when columnas = "0000" else '1';

with contador select
filas <= "1ZZZ" when "00",
		 "Z1ZZ" when "01",
		 "ZZ1Z" when "10",
		 "ZZZ1" when "11",
		 "ZZZZ" when others;
		 
tono  <= "0010111010101000011" when columnas = "1000" and contador = "00" else --Do
		   "0010110000001010010" when columnas = "1000" and contador = "01" else --DoSos
			"0010100110010001100" when columnas = "1000" and contador = "10" else --Re
			"0000111001111000001" when columnas = "1000" and contador = "11" else --ReSos
			"0010010100001000011" when columnas = "0100" and contador = "00" else --Mi
			"0010001011110100010" when columnas = "0100" and contador = "01" else --Fa
			"0010000011111110001" when columnas = "0100" and contador = "10" else --FaSos
			"0001111100100100000" when columnas = "0100" and contador = "11" else --Sol
			"0011111001001000000" when columnas = "0010" and contador = "00" else --SolSos
			"0011011101111100101" when columnas = "0010" and contador = "01" else --La
			"0011010001011111100" when columnas = "0010" and contador = "10" else --LaSos
			"0001100010110111100" when columnas = "0010" and contador = "11" else --Si
			"0101110101010000110" when columnas = "0001" and contador = "00" else --Do'
			"0101100000010100101" when columnas = "0001" and contador = "01" else --DoSos'
			"0101001100100011001" when columnas = "0001" and contador = "10" else --Re'
			"0100111001111000001" when columnas = "0001" and contador = "11" else --ReSos'
			"0000000000000000000";
end Behavioral;