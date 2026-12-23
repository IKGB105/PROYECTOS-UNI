----------------------------------------------------------------------------------
-- Create Date:    18:36:38 08/20/2024
-- Design Name:
-- Module Name:    RASTI - Behavioral
----------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;

entity RASTI is
 Port ( CLK : in STD_LOGIC; boton : in STD_LOGIC
 buzzer : out STD_LOGIC;

end RASTI;

architecture Behavioral of RASTI is

signal CONT : STD_LOGIC_VECTOR (1 downto 0):= "00";
signal EN : std_LOGIC;

begin 

EN <= '0' when boton = "1" else '0';
CONT <= CONT + '1' when CLK'event and CLK='1' and EN ='1';

with CONT select
	columnas <= "1ZZZ" when "00",
					"Z1ZZ" When "01",
					"ZZ1Z" When "10",
					"ZZZ1" When "11",
					"ZZZZ" When others;

	LEDS <=  "1ZZZZ" when resultados = "1000" and CONT = "00" else
			   "ZZZZ1" When resultados = "1000" and CONT = "01" else
			   "ZZZ1Z" When resultados = "1000" and CONT = "10" else
			   "ZZZ11" When resultados = "1000" and CONT = "11" else
				"ZZ1ZZ" When resultados = "0100" and CONT = "00" else 
				"ZZ1Z1" When resultados = "0100" and CONT = "01" else
				"ZZ11Z" When resultados = "0100" and CONT = "10" else
				"ZZ111" When resultados = "0100" and CONT = "11" else
				"Z1ZZZ" When resultados = "0010" and CONT = "00" else
				"Z1ZZ1" When resultados = "0010" and CONT = "01" else
				"Z1Z1Z" When resultados = "0010" and CONT = "10" else
				"Z1Z11" When resultados = "0010" and CONT = "11" else
				"Z11ZZ" When resultados = "0001" and CONT = "00" else
				"Z11Z1" When resultados = "0001" and CONT = "01" else
				"Z111Z" When resultados = "0001" and CONT = "10" else
				"Z1111" When resultados = "0001" and CONT = "11" else "ZZZZZ";

end Behavioral;



