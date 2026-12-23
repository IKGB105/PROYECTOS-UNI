---- IKGB -----
library IEEE;
use IEEE.STD_LOGIC_1164.all;
entity RESTADOR is
	port
		(
		X,Y: in std_logic_vector(3 downto 0);
		P: out std_logic;
          R : out std_logic_vector(3 downto 0)
        );
end RESTADOR;

architecture bobo of RESTADOR is

component FULLADDER
	port
		(
		X,Y, P0: in std_logic;
		P,R	: out std_logic
		);
end component;


signal SdS: std_logic_vector(3 downto 0);

begin

     U0:  FULLADDER port map(X => X(00), Y => Y(00), P0 => '0', P => SdS(00),  R => R(00));
     U1:  FULLADDER port map(X => X(01), Y => Y(01), P0 => SdS(00), P => SdS(01),  R => R(01));
     U2:  FULLADDER port map(X => X(02), Y => Y(02), P0 => SdS(01), P => SdS(02),  R => R(02));
     U3:  FULLADDER port map(X => X(03), Y => Y(03), P0 => SdS(02), P => P,  R => R(03));
		
end bobo;
