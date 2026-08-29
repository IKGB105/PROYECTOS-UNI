library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;

entity Adder8Bit is
    Port (
        Q : in  STD_LOGIC_VECTOR(8 downto 0);
        M : in  STD_LOGIC_VECTOR(8 downto 0);
        P : out STD_LOGIC_VECTOR(9 downto 0)
    );
end Adder8Bit;

architecture Behavioral of Adder8Bit is
begin
--    process(Q, M)
--    begin
--        P <= ('0' & Q) + ('0' & M); -- Extend to 9 bits to handle overflow
--    end process;

     P <= x"FF";
end Behavioral;
