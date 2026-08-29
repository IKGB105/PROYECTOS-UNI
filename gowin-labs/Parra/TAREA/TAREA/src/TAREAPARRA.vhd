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


