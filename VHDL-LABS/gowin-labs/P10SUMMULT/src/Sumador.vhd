library IEEE;
use IEEE.STD_LOGIC_1164.all;
use IEEE.NUMERIC_STD.all;

entity Sumador is
    port (
        Val1, Val2 : in  std_logic_vector(31 downto 0);
        R7         : out std_logic_vector(31 downto 0)
    );
end Sumador;

architecture bobostudio of Sumador is

    signal sign1, sign2     : std_logic;
    signal signR            : std_logic;
    signal exp1, exp2       : unsigned(7 downto 0);
    signal mant1, mant2     : unsigned(24 downto 0);
    signal mant1_shifted    : unsigned(24 downto 0);
    signal mant2_shifted    : unsigned(24 downto 0);
    signal exp_diff         : integer;
    signal expR             : unsigned(7 downto 0);
    signal mant_sum_signed  : signed(25 downto 0);
    signal mant_sum_abs     : unsigned(25 downto 0);

    -- Señales para normalización
    signal shift_count : integer range 0 to 25;
    signal mant_norm   : unsigned(24 downto 0);
    signal exp_norm    : unsigned(7 downto 0);

begin

    -- Extraemos signo y exponente
    sign1 <= Val1(31);
    sign2 <= Val2(31);

    exp1 <= unsigned(Val1(30 downto 23));
    exp2 <= unsigned(Val2(30 downto 23));

    -- Construimos mantisas con bit implícito y bit extra para overflow
    mant1 <= "1" & Val1(22 downto 0);
    mant1 <= mant1 & '0'; 

    mant2 <= "1" & Val2(22 downto 0);
    mant2 <= mant2 & '0';

    -- Diferencia de exponentes
    exp_diff <= to_integer(exp1) - to_integer(exp2);

    -- Alineación de mantisas según exponente mayor
    mant1_shifted <= (exp_diff >= 0) ? mant1 : shift_right(mant1, -exp_diff);
    mant2_shifted <= (exp_diff <= 0) ? mant2 : shift_right(mant2, exp_diff);

    -- Exponente resultado es el mayor
    expR <= (exp_diff >= 0) ? exp1 : exp2;

    -- Suma o resta de mantisas según signo
    mant_sum_signed <=
        (sign1 = sign2) ? 
            signed('0' & mant1_shifted) + signed('0' & mant2_shifted) :
            signed('0' & mant1_shifted) - signed('0' & mant2_shifted);

    -- Signo resultado y valor absoluto mantisa
    signR <= (mant_sum_signed < 0) ? not sign1 : sign1;
    mant_sum_abs <= (mant_sum_signed < 0) ? unsigned(-mant_sum_signed) : unsigned(mant_sum_signed);

    -- Detectar el primer bit '1' desde bit 24 hacia abajo para normalizar:
   -- Aquí empieza la detección del primer '1' con when else
    shift_count <=
        0 when mant_sum_abs(25) = '1' else
        0 when mant_sum_abs(24) = '1' else
        1 when mant_sum_abs(23) = '1' else
        2 when mant_sum_abs(22) = '1' else
        3 when mant_sum_abs(21) = '1' else
        4 when mant_sum_abs(20) = '1' else
        5 when mant_sum_abs(19) = '1' else
        6 when mant_sum_abs(18) = '1' else
        7 when mant_sum_abs(17) = '1' else
        8 when mant_sum_abs(16) = '1' else
        9 when mant_sum_abs(15) = '1' else
        10 when mant_sum_abs(14) = '1' else
        11 when mant_sum_abs(13) = '1' else
        12 when mant_sum_abs(12) = '1' else
        13 when mant_sum_abs(11) = '1' else
        14 when mant_sum_abs(10) = '1' else
        15 when mant_sum_abs(9)  = '1' else
        16 when mant_sum_abs(8)  = '1' else
        17 when mant_sum_abs(7)  = '1' else
        18 when mant_sum_abs(6)  = '1' else
        19 when mant_sum_abs(5)  = '1' else
        20 when mant_sum_abs(4)  = '1' else
        21 when mant_sum_abs(3)  = '1' else
        22 when mant_sum_abs(2)  = '1' else
        23 when mant_sum_abs(1)  = '1' else
        24 when mant_sum_abs(0)  = '1' else
        25;

    -- Normalización mantisa y exponente:

    -- Si hay overflow (bit 25 = 1), desplazamos a la derecha 1 bit y sumamos 1 al exponente
    mant_norm <=
        (mant_sum_abs(25) = '1') ? 
            mant_sum_abs(25 downto 1) (24 downto 0) : -- desplazado a la derecha 1
            mant_sum_abs(24 downto 0) sll shift_count;

    exp_norm <=
        (mant_sum_abs(25) = '1') ?
            std_logic_vector(unsigned(expR) + 1) :
            std_logic_vector(unsigned(expR) - to_unsigned(shift_count, 8));

    -- Salida final:
    R7 <= signR & exp_norm & mant_norm(22 downto 0);

end bobostudio;
