LIBRARY ieee;
USE ieee.std_logic_1164.ALL;
 
-- Uncomment the following library declaration if using
-- arithmetic functions with Signed or Unsigned values
--USE ieee.numeric_std.ALL;
 
ENTITY claa_tb IS
END claa_tb;
 
ARCHITECTURE behavior OF claa_tb IS 
 
    -- Component Declaration for the Unit Under Test (UUT)
 
    COMPONENT claa
    PORT(
         A : IN  std_logic_vector(3 downto 0);
         B : IN  std_logic_vector(3 downto 0);
         cin : IN  std_logic;
         cout : OUT  std_logic;
         S : OUT  std_logic_vector(3 downto 0)
        );
    END COMPONENT;
    

   --Inputs
   signal A : std_logic_vector(3 downto 0) := (others => '0');
   signal B : std_logic_vector(3 downto 0) := (others => '0');
   signal cin : std_logic := '0';

 	--Outputs
   signal cout : std_logic;
   signal S : std_logic_vector(3 downto 0);
   -- No clocks detected in port list. Replace <clock> below with 
   -- appropriate port name 
 
   --constant <clock>_period : time := 10 ns;
 
BEGIN
 
	-- Instantiate the Unit Under Test (UUT)
   uut: claa PORT MAP (
          A => A,
          B => B,
          cin => cin,
          cout => cout,
          S => S
        );
   -- Stimulus process
   stim_proc: process
   begin		
      -- hold reset state for 100 ns.
      cin <= '0';
		wait for 1 us;	
		A <= "0001";
		B <= "0001";
		
		wait for 1 us;	
		A <= "1010";
		B <= "1100";
		
		wait for 1 us;	
		A <= "0101";
		B <= "1010"; -- QUEDA 1111 smn 12 + 3 = 15 
		
		wait for 1 us;	
		A <= "1111";
		B <= "1111";
		
		wait for 1 us;	
		A <= "1000"; --8
		B <= "0011"; --3

      -- insert stimulus here 

      wait;
   end process;

END;
