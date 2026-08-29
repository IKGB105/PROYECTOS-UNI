library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;
use IEEE.NUMERIC_STD.ALL;

entity MATRIX is
      Port (CLK : in STD_LOGIC; CS: out  std_logic; CLOCK: out std_logic; DIN:out std_logic);
end MATRIX;

architecture Behavioral of MATRIX is
      signal Qsig:std_logic_vector(15 downto 0);
      signal Qs:std_logic_vector(15 downto 0);
      signal D:std_logic_vector(15 downto 0);

      signal Relog : std_logic_vector (7 downto 0);
      signal ES : std_logic_vector(7 downto 0);
      signal W : std_logic_vector(7 downto 0);
      signal Pulso : std_logic_vector(7 downto 0);
      
      signal contador: std_logic_vector(3 downto 0);
      signal Z: std_logic_vector(3 downto 0);
      signal Burrito:std_logic;

      signal LDSH: std_logic;
      signal EN: std_logic;

begin 
      Burrito<='1' when Relog = x"41" else '0';
      Z<=contador when CLK' event and CLK='1' and Burrito='1';
      contador<=Z + 1 when Z < x"A" else x"0";

      EN<='1' when Relog(1 downto 0)= "01" else '0';

      ES <= Relog + '1' when Relog < x"FF" and W > x"00" else x"00";
      Relog<= ES when CLK'event and CLK='1';
      
      Pulso<= W + '1' when W < x"42" else x"00";
      W <= Pulso when CLK' event and CLK='1';

      CS<='1' when W >= x"00" and W <= x"01" else '0' ;
      
      --Shift Register
      LDSH <='0' when Relog= x"01" else '1';
      Qsig <= D when LDSH = '0' else '0' & Qs(15 downto 1);
      Qs <= Qsig when CLK' event and CLK='1' and EN= '1'; 
      
      DIN <= Qs(0);
      CLOCK<= Relog(1);

D<= 
      x"8030" when contador= x"0" else -- SHUTDOWN    
      x"2050" when contador= x"1" else -- INTENSITY
      x"E0D0" when contador= x"2" else -- SCAN LIMIT    
      x"5580" when contador= x"3" else -- D0
      x"AA40" when contador= x"4" else -- D1  
      x"55C0" when contador= x"5" else -- D2  
      x"AA20" when contador= x"6" else -- D3  
      x"55A0" when contador= x"7" else -- D4  
      x"AA60" when contador= x"8" else -- D5  
      x"55E0" when contador= x"9" else -- D6  
      x"AA10" when contador= x"A" else -- D7
      x"0000";

end Behavioral;
















