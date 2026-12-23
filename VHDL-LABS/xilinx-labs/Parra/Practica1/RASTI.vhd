----------------------------------------------------------------------------------
-- Company: 
-- Engineer: 
-- 
-- Create Date:    18:36:38 08/20/2024 
-- Design Name: 
-- Module Name:    RASTI - Behavioral 
-- Project Name: 
-- Target Devices: 
-- Tool versions: 
-- Description: 
--
-- Dependencies: 
--
-- Revision: 
-- Revision 0.01 - File Created
-- Additional Comments: 
--
----------------------------------------------------------------------------------
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Uncomment the following library declaration if using
-- arithmetic functions with Signed or Unsigned values
--use IEEE.NUMERIC_STD.ALL;

-- Uncomment the following library declaration if instantiating
-- any Xilinx primitives in this code.
--library UNISIM;
--use UNISIM.VComponents.all;
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;


entity RASTI is
 Port ( CLK : in STD_LOGIC;
 LEDS : out STD_LOGIC_VECTOR (3 downto 0));
end RASTI;
architecture Behavioral of RASTI is
signal CONT : unsigned (1 downto 0):= "00";
begin
CONT <= CONT + '1' when CLK'event and CLK='1';
with CONT select
LEDS <= "1ZZZ" when "00",
 "Z1ZZ" When "01",
 "ZZ1Z" When "10",
 "ZZZ1" When "11",
 "ZZZZ" When others;
end Behavioral;

