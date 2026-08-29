 -------- Testbench --------
------ Orlando Reyes ------
--------- Auf Das ---------
------ 8Bit Multiplier  ------
-------- 05/03/2025 --------

library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity tb is
end tb;

architecture testbench of tb is

    -- Component Declaration for the Unit Under Test (UUT)
    component Multiplier
        Port (
            Q, M : in STD_LOGIC_VECTOR(7 downto 0);
            COUT : out std_logic;
            P    : out std_logic_VECTOR(14 downto 0)
        );
    end component;

    -- Signals for testing
    signal Q_tb, M_tb : STD_LOGIC_VECTOR(7 downto 0) := (others => '0');
    signal CIN_tb : std_logic := '0';
    signal COUT_tb : std_logic;
    signal P_tb : STD_LOGIC_VECTOR(14 downto 0);

begin

    -- Instantiate the Unit Under Test (UUT)
    UUT: Multiplier port map (
        Q => Q_tb,
        M => M_tb,
        COUT => COUT_tb,
        P => P_tb
    );

    -- Test process
    process
    begin
        -- Test case 1: 3 * 2
        Q_tb <= "00000011";  -- 3
        M_tb <= "00000010";  -- 2
        wait for 10 ns;
        
        -- Test case 2: 15 * 15
        Q_tb <= "00001111";  -- 15
        M_tb <= "00001111";  -- 15
        wait for 10 ns;
        
        -- Test case 3: 128 * 2
        Q_tb <= "10000000";  -- 128
        M_tb <= "00000010";  -- 2
        wait for 10 ns;
        
        -- Test case 4: 255 * 255 (Max value)
        Q_tb <= "11111111";  -- 255
        M_tb <= "11111111";  -- 255
        wait for 10 ns;
        
        -- Stop simulation
        wait;
    end process;

end testbench;
