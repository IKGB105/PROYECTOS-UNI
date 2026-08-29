----- IKGB ---- 
library IEEE;
use IEEE.STD_LOGIC_1164.all;
--------- Pin/out ---------
entity FULLADDER is
	port
		(
		X,Y, P0: in std_logic; -- Se declaran las entradas X, Y, P0 o carry
		P,R	: out std_logic -- Se declaran las salidad P,R
		);
end FULLADDER;

architecture bobo of FULLADDER is

begin
    P <= (not(X) and Y) or (not(X) and P0) or (Y AND P0); -- Se hace (X' AND Y) + (X' and P0) + (Y AND p0)
    R <= (X xor Y) xor P0; -- Se hace la ecuacion de Xor entre X Y y P0 (X xor Y) xor P0
end bobo;
