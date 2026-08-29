----------- Code -----------
--------- Iker | Das ---------
------ TOP twenty one  ------
---- I date 18/06/2025 ----
---- C date 18/06/2025 ----
------- Main Library -------

library IEEE;
use IEEE.STD_LOGIC_1164.all;
use IEEE.NUMERIC_STD.all;
entity tb_Calc is
end tb_Calc;

architecture Direct of tb_Calc is
    component Calc is
	port
		(
			Intg1,Intg2: in std_logic_vector(31 downto 0);
			Fract1,Fract2 : in std_logic_vector (13 downto 0);
			Sign1,Sign2,clk,reset, selector: in std_logic;
			IntgOut : out  std_logic_vector(31 downto 0);
			FractOut : out std_logic_vector(15 downto 0);
			SignOut : out std_logic
		);
    end component;

    -- Clock signal
    signal clk,reset : std_logic := '0';
    constant clk_period : time := 10 ns;
    
    -- Test case outputs
    signal SignO1, SignO2, SignO3, SignO4, SignO5, SignO6, SignO7 : std_logic;
    signal Fract1, Fract2, Fract3, Fract4, Fract5, Fract6, Fract7 : std_logic_vector(15 downto 0);
    signal Intg1, Intg2, Intg3, Intg4, Intg5, Intg6, Intg7 : std_logic_vector(31 downto 0);
    
begin
    -- Clock generation
    clk <= not clk after clk_period/2;
    -- Test Case 1: Integer 10 (0xA)
    dut1: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(0,32)),
        Intg2 => std_logic_vector(to_unsigned(0,32)),
        Fract1 => std_logic_vector(to_unsigned(0,14)),
        Fract2 => std_logic_vector(to_unsigned(0,14)),
        Sign1 => '0',
        Sign2 => '0',
        clk   => clk,
        reset => '0',
        selector => '1', -- 1 Sum 0 Prod
        IntgOut => Intg1,
        FractOut => Fract1,
        SignOut => SignO1
    );

    dut2: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(0,32)),
        Intg2 => std_logic_vector(to_unsigned(0,32)),
        Fract1 => std_logic_vector(to_unsigned(0,14)),
        Fract2 => std_logic_vector(to_unsigned(0,14)),
        Sign1 => '0',
        Sign2 => '1',
        clk   => clk,
        reset => '0',
        selector => '1', -- 1 Sum 0 Prod
        IntgOut => Intg2,
        FractOut => Fract2,
        SignOut => SignO2
    );

    dut3: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(0,32)),
        Intg2 => std_logic_vector(to_unsigned(5,32)),
        Fract1 => std_logic_vector(to_unsigned(0,14)),
        Fract2 => std_logic_vector(to_unsigned(5000,14)),
        Sign1 => '1',
        Sign2 => '0',
        clk   => clk,
        reset => '0',
        selector => '0', -- 1 Sum 0 Prod
        IntgOut => Intg3,
        FractOut => Fract3,
        SignOut => SignO3
    );

    dut4: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(2147483648, 32)), --4294967296 
        Intg2 => std_logic_vector(to_unsigned(2147483648, 32)),
        Fract1 => std_logic_vector(to_unsigned(0,14)),
        Fract2 => std_logic_vector(to_unsigned(0,14)),   
        Sign1 => '0',
        Sign2 => '0',
        clk   => clk,
        reset => '0',
        selector => '1', -- 1 Sum 0 Prod
        IntgOut => Intg4,
        FractOut => Fract4,
        SignOut => SignO4
    );

    dut5: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(123, 32)),
        Intg2 => std_logic_vector(to_unsigned(123, 32)),
        Fract1 => std_logic_vector(to_unsigned(4560,14)),
        Fract2 => std_logic_vector(to_unsigned(4560,14)),
        Sign1 => '0',
        Sign2 => '1',
        clk   => clk,
        reset => '0',
        selector => '1', -- 1 Sum 0 Prod
        IntgOut => Intg5,
        FractOut => Fract5,
        SignOut => SignO5
    );
    
    dut6: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(1, 32)),
        Intg2 => std_logic_vector(to_unsigned(2, 32)),
        Fract1 => std_logic_vector(to_unsigned(5000,14)),
        Fract2 => std_logic_vector(to_unsigned(2500,14)),
        Sign1 => '1',
        Sign2 => '0',
        clk   => clk,
        reset => '0',
        selector => '0', -- 1 Sum 0 Prod
        IntgOut => Intg6,
        FractOut => Fract6,
        SignOut => SignO6
    );

    dut7: Calc port map (
        Intg1 => std_logic_vector(to_unsigned(65536, 32)),
        Intg2 => std_logic_vector(to_unsigned(65536, 32)),
        Fract1 => std_logic_vector(to_unsigned(0,14)),
        Fract2 => std_logic_vector(to_unsigned(0,14)),
        Sign1 => '0',
        Sign2 => '0',
        clk   => clk,
        reset => '0',
        selector => '0', -- 1 Sum 0 Prod
        IntgOut => Intg7,
        FractOut => Fract7,
        SignOut => SignO7
    );

end Direct;
/*
1. Cero y Negativos
o +0.0 + +0.0 → +0.0
o +0.0 + –0.0 → +0.0
o –0.0 × +5.5 → –0.0


2. Overflow → ∞
o Máximo entero 32 bits ≈ 2 147 483 647 + 2 147 483 647 → +∞
o (En binario) 0x7F7FFFFF + 0x7F7FFFFF → 0x7F800000

3. Underflow → 0 o Número muy pequeño: 1 × 10⁻⁴ + 1 × 10⁻⁴ ≪ 1.0 → normal result, pero 1 × 10⁻³² + 1 × 10⁻³² → 0.0

4. Resta que cancela
o 123.456 – 123.456 → +0.0

5. Multiplicación variada
o –1.5 × +2.25 → –3.375

o 65536 × 65536 → overflow → +∞

*/