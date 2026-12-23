library IEEE;
use IEEE.STD_LOGIC_1164.all;
use IEEE.NUMERIC_STD.all;
--------- Pin/out ---------

entity ALU is
	port
		(
		--	Val,fracBin: in std_logic_vector(31 downto 0);
            Val1,Val2: in std_logic_vector(31 downto 0);
			R7 : out  std_logic_vector(31 downto 0)
		);
end ;

architecture bobostudio of ALU is

component Markiplier
    port (
        Val1, Val2 : in  std_logic_vector(31 downto 0);
        Selector : in  std_logic;
        R7Mult     : out std_logic_vector(31 downto 0)
    );
end component;

signal R7Mult, R7Sum : unsigned(31 downto 0);

begin

Multiplicacion: Markiplier port map ( Val1 => Val1, Val2 => Val2 , R7 => R7Mult);
Suma: Sumador port map ( Val1 => Val1, Val2 => Val2 , R7 => R7Sum);

with Selector select
    R7 <= R7Sum when '1',  -- hubo carry, se recorta a la izquierda
        R7Mult when others; -- no hubo carry

end bobostudio;
