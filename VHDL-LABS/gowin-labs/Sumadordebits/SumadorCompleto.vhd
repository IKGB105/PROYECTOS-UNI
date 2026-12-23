---- IKGB 2-04-25 ------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity SumadorCompleto is
    Port ( A : in  STD_LOGIC;
           B : in  STD_LOGIC;
           Cin : in  STD_LOGIC;
           Cout : out  STD_LOGIC;
           S : out  STD_LOGIC);
end SumadorCompleto;

architecture Behavioral of SumadorCompleto is

begin
	-- Sslidas de mi sumador completos
	Cout <= (A AND B) OR (Cin AND (A XOR B));
	S    <= (A XOR B) XOR Cin;

end Behavioral;

