---- IKGB ------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity carryskip4b is
	PORT (A : in STD_LOGIC_VECTOR (3 downto 0);
			B : in STD_LOGIC_VECTOR (3 downto 0);
			cin : in STD_LOGIC;
			cout : out STD_LOGIC;
			S : out STD_LOGIC_VECTOR (3 downto 0));
end carryskip4b;

architecture Behavioral of carryskip4b is

signal carry: STD_LOGIC_VECTOR (3 downto 0);
signal p: STD_LOGIC_VECTOR (3 downto 0);
signal skiper: STD_LOGIC;

begin
	
	--Sumador LSB
	S(0) <= A(0) XOR B(0) XOR cin;
	carry(0) <= (A(0) AND B(0)) OR (cin AND (A(0) XOR B(0)));
	p(0) <= A(0) XOR B(0);
	
	--Sumador INT1

	S(1) <= A(1) XOR B(1) XOR carry(0);
	carry(1) <= (A(1) AND B(1)) OR (carry(0) AND (A(1) XOR B(1)));
	p(1) <= A(1) XOR B(1);

	--Sumador INT2

	S(2) <= A(2) XOR B(2) XOR carry(1);
	carry(2) <= (A(2) AND B(2)) OR (carry(1) AND (A(2) XOR B(2)));
	p(2) <= A(2) XOR B(2);

	--Sumador INT2

	S(3) <= A(3) XOR B(3) XOR carry(2);
	carry(3) <= (A(3) AND B(3)) OR (carry(2) AND (A(3) XOR B(3)));
	p(3) <= A(3) XOR B(3);

	skiper <= P(0) AND P(1) AND P(2) AND P(3);

	with skiper select 
		cout <= cin when '1', 
		carry(3) when others;

end Behavioral;

