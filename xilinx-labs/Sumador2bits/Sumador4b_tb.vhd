LIBRARY ieee;
USE ieee.std_logic_1164.ALL;
  
ENTITY Sumador4b_tb IS
END Sumador4b_tb;
 
ARCHITECTURE behavior OF Sumador4b_tb IS 
 
    -- Component Declaration for the Unit Under Test (UUT)
 
    COMPONENT Sumador2b
    PORT(
         A : IN  std_logic_vector(3 downto 0);
         B : IN  std_logic_vector(3 downto 0);
         Cout : OUT  std_logic;
         S : OUT  std_logic_vector(3 downto 0)
        );
    END COMPONENT;
    

   --Inputs
   signal A : std_logic_vector(3 downto 0) := (others => '0');
   signal B : std_logic_vector(3 downto 0) := (others => '0');

 	--Outputs
   signal Cout : std_logic;
   signal S : std_logic_vector(3 downto 0);
   -- No clocks detected in port list. Replace <clock> below with 
   -- appropriate port name 
 
   -- constant <clock>_period : time := 10 ns;
 
BEGIN
 
	-- Instantiate the Unit Under Test (UUT)
   uut: Sumador2b PORT MAP (
          A => A,
          B => B,
          Cout => Cout,
          S => S
        );

--   -- Clock process definitions
--   <clock>_process :process
--   begin
--		<clock> <= '0';
--		wait for <clock>_period/2;
--		<clock> <= '1';
--		wait for <clock>_period/2;
--   end process;
 
	
   -- Stimulus process
   stim_proc: process
   begin		
      -- hold reset state for 100 ns.
      wait for 1 us;	
		
		A <= "0011";
		B <= "0011";
		
		wait for 1 us;	
		
		A <= "1111";
		B <= "1111";
		
		wait for 1 us;	
		
		A <= "0010";
		B <= "0010";
		
		wait for 1 us;	
		
		A <= "1001";
		B <= "0001";
		
		wait for 1 us;	
		
		A <= "0010";
		B <= "0111";
		
      wait;
   end process;

END;
