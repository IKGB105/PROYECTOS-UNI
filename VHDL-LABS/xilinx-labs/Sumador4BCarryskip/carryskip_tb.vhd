LIBRARY ieee;
USE ieee.std_logic_1164.ALL;
 
-- Uncomment the following library declaration if using
-- arithmetic functions with Signed or Unsigned values
--USE ieee.numeric_std.ALL;
 
ENTITY carryskip_tb IS
END carryskip_tb;
 
ARCHITECTURE behavior OF carryskip_tb IS 
 
    -- Component Declaration for the Unit Under Test (UUT)
 
    COMPONENT carryskip4b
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
  
BEGIN
    uut: carryskip4b PORT MAP (
          A => A,
          B => B,
          S => S,
          cin => cin,
          cout => cout
        );

   stim_proc: process
   begin		
    cin <= '0'; 
    wait for 1 us;	
    A <= "0101"; B<= "1010";

    wait for 1 us;	
    A <= "1101"; B<= "1010";
    
    wait for 1 us;	
    A <= "0000"; B<= "0000";

    wait for 1 us;	
    A <= "1111"; B<= "1111";

    wait for 1 us;	
    A <= "1011"; B<= "0010";


      wait;
   end process;

END;