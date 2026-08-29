LIBRARY ieee;
USE ieee.std_logic_1164.ALL;

ENTITY Restador_Tb IS
END Restador_Tb;
 
ARCHITECTURE behavior OF Restador_Tb IS 
 
 
    COMPONENT RESTADOR
    PORT(
         X : IN  std_logic_vector(3 downto 0);
         Y : IN  std_logic_vector(3 downto 0);
         P : OUT  std_logic;
         R : OUT  std_logic_vector(3 downto 0)
        );
    END COMPONENT;
    

   --Inputs
   signal X : std_logic_vector(3 downto 0) := (others => '0');
   signal Y : std_logic_vector(3 downto 0) := (others => '0');

 	--Outputs
   signal P : std_logic;
   signal R : std_logic_vector(3 downto 0);

 
BEGIN
 
   uut: RESTADOR PORT MAP (
          X => X,
          Y => Y,
          P => P,
          R => R
        );

   stim_proc: process
   begin		
      X <= "0001";
      Y <= "0001";
      wait for 10 ns;	

      X <= "0010";
      Y <= "0001";
      wait for 10 ns;

      X <= "1111";
      Y <= "1111";
      wait for 10 ns;	

      X <= "0111";
      Y <= "1100";
      wait for 10 ns;	

      X <= "0010";
      Y <= "0100";
      wait for 10 ns;	


      wait;
   end process;

END;
