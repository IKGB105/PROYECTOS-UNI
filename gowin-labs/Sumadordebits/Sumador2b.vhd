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
	U1: Semisumador port map(A(0), B(0), carry(0), S(0));
	U2: SumadorCompleto port map(A(1), B(1), carry(0), carry(1), S(1));
    U3: SumadorCompleto port map(A(2), B(2), carry(1), carry(2), S(2));
	U4: SumadorCompleto port map(A(3), B(3), carry(2), Cout,  S(3) );


end Behavioral;

