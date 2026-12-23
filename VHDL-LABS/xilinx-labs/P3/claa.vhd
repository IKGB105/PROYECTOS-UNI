---- IKGB 2-17-25 ------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity claa is
    Port (  A : in  STD_LOGIC_VECTOR (3 downto 0);
            B : in  STD_LOGIC_VECTOR (3 downto 0);
            cin : in  STD_LOGIC;
            cout : out  STD_LOGIC;
            S : out  STD_LOGIC_VECTOR (3 downto 0));
end claa;

architecture Behavioral of claa is

--Generamos las señales de G(Generate), P(Propagate) y el carry
signal P : STD_LOGIC_VECTOR (3 downto 0);
signal G : STD_LOGIC_VECTOR (3 downto 0);
signal carry : STD_LOGIC_VECTOR (4 downto 0);

begin

    carry(0) <= cin;

--Describiendo el comportamiento de los bloques J1 (Juan1)

	--LSB
	G(0) <= A(0) AND B(0);
	P(0) <= A(0) XOR B(0);

    --Bit 1
	G(1) <= A(1) AND B(1);
	P(1) <= A(1) XOR B(1);

    --Bit 2
	G(2) <= A(2) AND B(2);
	P(2) <= A(2) XOR B(2);

    --MSB
	G(3) <= A(3) AND B(3);
	P(3) <= A(3) XOR B(3);

--Describiendo el comportamiento de los bloques J2 (Juan2)

    --LSB
    carry(1) <= G(0) OR 
                (P(0) AND carry(0));  

    --Bit 1
    carry(2) <= G(1) OR 
                (P(1) AND G(0)) OR 
                (P(1) AND P(0) AND carry(0));  

    --Bit 2
    carry(3) <= G(2) OR 
                (P(2) AND G(1)) OR 
                (P(2) AND P(1) AND G(0)) OR 
                (P(2) AND P(1) AND P(0) AND carry(0)); 
    
    --MSG
    carry(4) <= G(3) OR 
                (P(3) AND G(2)) OR 
                (P(3) AND P(2) AND G(1)) OR 
                (P(3) AND P(2) AND P(1) AND G(0)) OR 
                (P(3) AND P(2) AND P(1) AND P(0) AND carry(0));  
    
--Describiendo el comportamiento de los bloques J3 (Juan3)
    --LSB
    S(0) <= P(0) XOR carry(0);
    
    --Bit 1
    S(1) <= P(1) XOR carry(1);

    --Bit 2
    S(2) <= P(2) XOR carry(2);

    --MSB
    S(3) <= P(3) XOR carry(3);

    --Carry out
    cout <= carry(4);

end Behavioral;

