---- IKGB 2-04-25 ------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity Semisumador is
    Port ( A : in  STD_LOGIC;
           B : in  STD_LOGIC;
           Cout : out  STD_LOGIC;
           S : out  STD_LOGIC);
end Semisumador;

architecture Behavioral of Semisumador is

begin
	Cout <= A AND B;
	S    <= A XOR B;

end Behavioral;

