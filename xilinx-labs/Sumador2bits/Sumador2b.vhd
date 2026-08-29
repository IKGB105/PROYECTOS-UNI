---- IKGB 2-04-25 ------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity Sumador2b is
    Port ( A : in  STD_LOGIC_VECTOR (3 downto 0);
           B : in  STD_LOGIC_VECTOR (3 downto 0);
           Cout : out  STD_LOGIC;
           S : out  STD_LOGIC_VECTOR (3 downto 0));
end Sumador2b;

architecture Behavioral of Sumador2b is

component Semisumador
	port(  A : in  STD_LOGIC;
           B : in  STD_LOGIC;
           Cout : out  STD_LOGIC;
           S : out  STD_LOGIC);

end component;

component SumadorCompleto
	port(  A : in  STD_LOGIC;
           B : in  STD_LOGIC;
           Cin : in  STD_LOGIC;
           Cout : out  STD_LOGIC;
           S : out  STD_LOGIC);

end component;	

signal carry: std_logic_vector(2 downto 0);

begin

	-- Instancias
	U1: Semisumador port map(A => A(0), B => B(0), Cout => carry(0), S => S(0));
	U2: SumadorCompleto port map(A => A(1), B => B(1), Cin => carry(0), Cout => carry(1), S => S(1));
   U3: SumadorCompleto port map(A => A(2), B => B(2), Cin => carry(1), Cout => carry(2), S => S(2));
	U4: SumadorCompleto port map(A => A(3), B => B(3), Cin => carry(2), Cout => Cout, S => S(3) );


end Behavioral;

