library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;

entity MATRIX is
	Port ( clk: in STD_LOGIC; BOTON: in std_logic; CS: out std_logic; DIN: out std_logic; CLOCK: out std_logic);
end MATRIX;

architecture Behavioral of MATRIX is
	signal Q: std_logic_vector(7 downto 0) := "00000000";
	signal Sig: std_logic_vector(7 downto 0) := "00000000";
	signal EN: std_logic;
	signal CSV: std_logic;
	
	signal Z: std_logic_vector(3 downto 0) := "0000";
	signal Pulso: std_logic_vector(3 downto 0) := "0000";

begin
	Sig <= Q + '1' when Q < 67 else "00000000";
	Q <= Sig when clk'event and clk='1' and EN= '1';
	
	EN <= '1' when CSV = '0' or Q > "00000000" else '0';
	
	Pulso <= Z + '1' when Z < 4 and Q > 1 else "0000";
	Z <= Pulso when clk'event and clk='1' and EN= '1';
        
	CLOCK<= '1' when (Q > 1 and Z < 2 and EN = '1') else '0';

	CS <= '0' when (BOTON = '1' or Q > "00000000") and  Q < 64 else '1';
	CSV <= '0' when (BOTON = '1' or Q > "00000000") and  Q < 64 else '1';

	DIN <= '1';

end Behavioral;