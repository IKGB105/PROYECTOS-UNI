--IKER GARCÍA BARRERA
library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.STD_LOGIC_ARITH.ALL;
use IEEE.STD_LOGIC_UNSIGNED.ALL;
entity NOTAS is
Port ( CLK : in STD_LOGIC; BOTON: in std_logic; buzzer : out STD_LOGIC ;buzzer2 : out STD_LOGIC);
end NOTAS;
architecture Behavioral of NOTAS is
	signal contador : STD_LOGIC_VECTOR(11 downto 0) := x"000";
	signal silencio : STD_LOGIC;
	signal burrito: STD_LOGIC;
	signal EN : STD_LOGIC;
	signal tono : STD_LOGIC_VECTOR(17 downto 0) := "000000000000000000"; --0000000000000000
    signal tono2 : STD_LOGIC_VECTOR(17 downto 0) := "000000000000000000"; --0000000000000000
	signal Q : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal estadoSiguiente : STD_LOGIC_VECTOR(18 downto 0) := "0000000000000000000";
	signal octava : STD_LOGIC_VECTOR(27 downto 0) :="0000000000000000000000000000";
	signal octavaSiguiente : STD_LOGIC_VECTOR(27 downto 0) :="0000000000000000000000000000";

    constant C4  : STD_LOGIC_VECTOR(17 downto 0) :=  "001100100101101000"; -- C4
    constant CM4 : STD_LOGIC_VECTOR(17 downto 0) :=  "001011110111000111"; -- Cm4
    constant D4   : STD_LOGIC_VECTOR(17 downto 0) := "001011001111000000"; -- D4
    constant DM4 : STD_LOGIC_VECTOR(17 downto 0) :=  "001010100100100000"; -- Dm4
    constant E4   : STD_LOGIC_VECTOR(17 downto 0) := "001010000000000000"; -- E4
    constant F4   : STD_LOGIC_VECTOR(17 downto 0) := "001001011011011111"; -- F4
    constant FM4  : STD_LOGIC_VECTOR(17 downto 0) := "001000110111110110"; -- Fm4
    constant G4  : STD_LOGIC_VECTOR(17 downto 0) :=  "001000011001100001"; -- G4
    constant GM : STD_LOGIC_VECTOR(17 downto 0) :=   "000111111100000000"; -- Gm4
    constant A4   : STD_LOGIC_VECTOR(17 downto 0) := "000111100000100000"; -- A4
    constant Am4  : STD_LOGIC_VECTOR(17 downto 0) := "000111000100000000"; -- Am4
    constant B4   : STD_LOGIC_VECTOR(17 downto 0) := "000111000100000000"; -- B4

    constant C3  : STD_LOGIC_VECTOR(17 downto 0) :=  "011001001011010000"; -- C3
    constant CM3: STD_LOGIC_VECTOR(17 downto 0) :=   "010111101110001110"; -- C#3
    constant D3   : STD_LOGIC_VECTOR(17 downto 0) := "010110011110000000"; -- D3
    constant DM3 : STD_LOGIC_VECTOR(17 downto 0) :=  "010101001001000000"; -- D#3
    constant E3   : STD_LOGIC_VECTOR(17 downto 0) := "010100000000000000"; -- E3
    constant F3   : STD_LOGIC_VECTOR(17 downto 0) := "010010110110111110"; -- F3
    constant FM3  : STD_LOGIC_VECTOR(17 downto 0) := "010001101111101100"; -- F#3
    constant G3  : STD_LOGIC_VECTOR(17 downto 0) :=  "010000110011000010"; -- G3
    constant GM3 : STD_LOGIC_VECTOR(17 downto 0) :=  "001111111000000000"; -- G#3
    constant A3   : STD_LOGIC_VECTOR(17 downto 0) := "001111000001000000"; -- A3
    constant Am3  : STD_LOGIC_VECTOR(17 downto 0) := "001110001000000000"; -- A#3
    constant B3   : STD_LOGIC_VECTOR(17 downto 0) := "001110001000000000"; -- B3 01101010011111110
    
    constant C2  : STD_LOGIC_VECTOR(17 downto 0) := "110010010110100000";
    constant CM2 : STD_LOGIC_VECTOR(17 downto 0) := "101111011100011100";
    constant D2  : STD_LOGIC_VECTOR(17 downto 0) := "101100111100000000";
    constant DM2 : STD_LOGIC_VECTOR(17 downto 0) := "101010010010000000";
    constant E2  : STD_LOGIC_VECTOR(17 downto 0) := "101000000000000000";
    constant F2  : STD_LOGIC_VECTOR(17 downto 0) := "100101101101111100";
    constant FM2 : STD_LOGIC_VECTOR(17 downto 0) := "100011011111011000";
    constant G2  : STD_LOGIC_VECTOR(17 downto 0) := "100001100110000100";
    constant GM2 : STD_LOGIC_VECTOR(17 downto 0) := "011111110000000000";
    constant A2  : STD_LOGIC_VECTOR(17 downto 0) := "011110000010000000";
    constant Am2 : STD_LOGIC_VECTOR(17 downto 0) := "011100010000000000";
    constant B2  : STD_LOGIC_VECTOR(17 downto 0) := "011010100111111100";

begin
Q <= estadoSiguiente when clk'event and clk = '1' and EN = '1';
estadoSiguiente <= Q + '1' when Q < (tono*"10") else "0000000000000000000";
buzzer <= '1' when (Q < tono) and EN = '1' and burrito = '1' else '0' ;
buzzer2 <= '1' when (Q < tono2) and EN = '1' and burrito = '1' else '0' ;
burrito <= '0' when octavaSiguiente > "1110100101010000000011" and silencio = '1' else '1'; --1001101110001011000010000  10193672

octavaSiguiente <= octava + "1" when octava <= "1110100101010000110011" else "0000000000000000000000000000"; --100110111000100011000011000 --40772364
octava <= octavaSiguiente when clk'event and clk = '1';

contador <= contador + '1' when clk'event and clk = '1' and octavaSiguiente = "00000000000000000000000000";
EN <= '0' when octava <= "0" else '1';

tono <=
    A4 when contador >= x"001" and contador <= x"006" else
    G4 when contador >= x"007" and contador <= x"00A" else
    A4 when contador = x"00B" else
    B4 when contador = x"00C" else
    A4 when contador >= x"00D" and contador <= x"00E" else
    G4 when contador >= x"00F" and contador <= x"010" else
    A4 when contador >= x"011" and contador <= x"01A" else
    G4 when contador >= x"01B" and contador <= x"01E" else
    A4 when contador = x"01F" else
    B4 when contador = x"020" else
    A4 when contador >= x"021" and contador <= x"022" else
    G4 when contador >= x"023" and contador <= x"024" else
    A4 when contador >= x"025" and contador <= x"02E" else
    G4 when contador >= x"02F" and contador <= x"032" else
    A4 when contador = x"033" else
    B4 when contador = x"034" else
    A4 when contador >= x"035" and contador <= x"036" else
    G4 when contador >= x"037" and contador <= x"038" else
    A4 when contador >= x"039" and contador <= x"040" else
    G4 when contador >= x"041" and contador <= x"044" else
    F4 when contador >= x"045" and contador <= x"048" else
    E4 when contador >= x"049" and contador <= x"04A" else
    D4 when contador >= x"04B" and contador <= x"04C" else
    E4 when contador >= x"04D" and contador <= x"04E" else
    A4 when contador >= x"04F" and contador <= x"052" else
    G4 when contador >= x"053" and contador <= x"056" else
    F4 when contador >= x"057" and contador <= x"05A" else
    E4 when contador >= x"05B" and contador <= x"05C" else
    D4 when contador >= x"05D" and contador <= x"05E" else
    E4 when contador >= x"05F" and contador <= x"060" else
    A4 when contador >= x"061" and contador <= x"064" else
    G4 when contador >= x"065" and contador <= x"068" else
    F4 when contador >= x"069" and contador <= x"06C" else
    E4 when contador >= x"06D" and contador <= x"06E" else
    D4 when contador >= x"06F" and contador <= x"070" else
    E4 when contador >= x"071" and contador <= x"072" else
    E4 when contador >= x"07D" and contador <= x"07E" else
    G4 when contador >= x"07F" and contador <= x"084" else
    B4 when contador >= x"085" and contador <= x"088" else
    G4 when contador >= x"089" and contador <= x"08C" else
    A4 when contador >= x"08D" and contador <= x"090" else
    A4 when contador >= x"099" and contador <= x"09C" else
    G4 when contador >= x"09D" and contador <= x"0A0" else
    F4 when contador >= x"0A1" and contador <= x"0A4" else
    E4 when contador >= x"0A5" and contador <= x"0A8" else
    D4 when contador >= x"0A9" and contador <= x"0AA" else
    E4 when contador >= x"0AB" and contador <= x"0AE" else
    G4 when contador >= x"0AF" and contador <= x"0B4" else
    B4 when contador >= x"0B5" and contador <= x"0B8" else
    G4 when contador >= x"0B9" and contador <= x"0BC" else
    A4 when contador >= x"0BD" and contador <= x"0C0" else
    A4 when contador >= x"0C9" and contador <= x"0CC" else
    G4 when contador >= x"0CD" and contador <= x"0D0" else
    F4 when contador >= x"0D1" and contador <= x"0D4" else
    E4 when contador >= x"0D5" and contador <= x"0D8" else
    D4 when contador >= x"0D9" and contador <= x"0DA" else
    E4 when contador >= x"0DB" and contador <= x"0DE" else
    G4 when contador >= x"0DF" and contador <= x"0E4" else
    B4 when contador >= x"0E5" and contador <= x"0E8" else
    G4 when contador >= x"0E9" and contador <= x"0EC" else
    A4 when contador >= x"0ED" and contador <= x"0F0" else
    A4 when contador >= x"0F9" and contador <= x"0FC" else
    G4 when contador >= x"0FD" and contador <= x"100" else
    F4 when contador >= x"101" and contador <= x"104" else
    E4 when contador >= x"105" and contador <= x"108" else
    D4 when contador >= x"109" and contador <= x"10A" else
    E4 when contador >= x"10B" and contador <= x"10C" else
    E4 when contador >= x"117" and contador <= x"118" else
    G4 when contador >= x"119" and contador <= x"11E" else
    B4 when contador >= x"11F" and contador <= x"122" else
    G4 when contador >= x"123" and contador <= x"124" else
    A4 when contador >= x"125" and contador <= x"12C" else
    A4 when contador >= x"135" and contador <= x"138" else
    C4 when contador >= x"139" and contador <= x"140" else
    B4 when contador >= x"141" and contador <= x"144" else
    A4 when contador >= x"145" and contador <= x"146" else
    G4 when contador >= x"147" and contador <= x"148" else
    E4 when contador >= x"149" and contador <= x"14A" else
    G4 when contador >= x"14B" and contador <= x"150" else
    B4 when contador >= x"151" and contador <= x"154" else
    G4 when contador >= x"155" and contador <= x"156" else
    A4 when contador >= x"157" and contador <= x"15E" else
    A4 when contador >= x"167" and contador <= x"16A" else
    C4 when contador >= x"16B" and contador <= x"172" else
    B4 when contador >= x"173" and contador <= x"176" else
    A4 when contador >= x"177" and contador <= x"178" else
    G4 when contador >= x"179" and contador <= x"17A" else
    E4 when contador >= x"17B" and contador <= x"17C" else
    G4 when contador >= x"17D" and contador <= x"182" else
    B4 when contador >= x"183" and contador <= x"186" else
    G4 when contador >= x"187" and contador <= x"188" else
    A4 when contador >= x"189" and contador <= x"190" else
    A4 when contador >= x"199" and contador <= x"19C" else
    C4 when contador >= x"19D" and contador <= x"1A4" else
    B4 when contador >= x"1A5" and contador <= x"1A8" else
    A4 when contador >= x"1A9" and contador <= x"1AA" else
    G4 when contador >= x"1AB" and contador <= x"1AC" else
    G4 when contador >= x"1B5" and contador <= x"1B8" else
    D4 when contador >= x"1B9" and contador <= x"1C0" else
    C4 when contador >= x"1C1" and contador <= x"1C4" else
    B4 when contador >= x"1C5" and contador <= x"1C8" else
    A4 when contador >= x"1C9" and contador <= x"1D8" else
    B4 when contador >= x"1D9" and contador <= x"1DC" else
    A4 when contador >= x"1DD" and contador <= x"1E0" else
    F4 when contador >= x"1E1" and contador <= x"1E4" else
    A4 when contador >= x"1ED" and contador <= x"1F0" else
    G4 when contador >= x"1F1" and contador <= x"1F4" else
    F4 when contador >= x"1F5" and contador <= x"1F8" else
    E4 when contador >= x"1F9" and contador <= x"1FC" else
    D4 when contador >= x"1FD" and contador <= x"1FE" else
    E4 when contador >= x"1FF" and contador <= x"200" else
    G4 when contador >= x"209" and contador <= x"20C" else
    D4 when contador >= x"20D" and contador <= x"214" else
    C4 when contador >= x"215" and contador <= x"218" else
    B4 when contador >= x"219" and contador <= x"21C" else
    A4 when contador >= x"21D" and contador <= x"22C" else
    B4 when contador >= x"22D" and contador <= x"230" else
    A4 when contador >= x"231" and contador <= x"234" else
    F4 when contador >= x"235" and contador <= x"238" else
    A4 when contador >= x"241" and contador <= x"244" else
    G4 when contador >= x"245" and contador <= x"248" else
    F4 when contador >= x"249" and contador <= x"24C" else
    E4 when contador >= x"24D" and contador <= x"250" else
    D4 when contador >= x"251" and contador <= x"252" else
    E4 when contador >= x"253" and contador <= x"254" else
    G4 when contador >= x"25D" and contador <= x"260" else
    D4 when contador >= x"261" and contador <= x"268" else
    C4 when contador >= x"269" and contador <= x"26C" else
    B4 when contador >= x"26D" and contador <= x"270" else
    A4 when contador >= x"271" and contador <= x"280" else
    B4 when contador >= x"281" and contador <= x"284" else
    A4 when contador >= x"285" and contador <= x"288" else
    F4 when contador >= x"289" and contador <= x"28C" else
    A4 when contador >= x"295" and contador <= x"298" else
    G4 when contador >= x"299" and contador <= x"29C" else
    F4 when contador >= x"29D" and contador <= x"2A0" else
    E4 when contador >= x"2A1" and contador <= x"2A4" else
    D4 when contador >= x"2A5" and contador <= x"2A6" else
    E4 when contador >= x"2A7" and contador <= x"2A8" else
    D4 when contador >= x"2C1" and contador <= x"2C2" else
    C4 when contador >= x"2C3" and contador <= x"2C4" else
    D4 when contador >= x"2C5" and contador <= x"2C6" else
    C4 when contador >= x"2C7" and contador <= x"2C8" else
    D4 when contador >= x"2C9" and contador <= x"2CA" else
    C4 when contador >= x"2CB" and contador <= x"2CC" else
    D4 when contador >= x"2D5" and contador <= x"2D6" else
    C4 when contador >= x"2D7" and contador <= x"2D8" else
    D4 when contador >= x"2E1" and contador <= x"2E2" else
    C4 when contador >= x"2E3" and contador <= x"2E4" else
    D4 when contador >= x"2ED" and contador <= x"2EE" else
    C4 when contador >= x"2EF" and contador <= x"2F0" else
    D4 when contador >= x"2F9" and contador <= x"2FA" else
    C4 when contador >= x"2FB" and contador <= x"2FC" else
    D4 when contador >= x"305" and contador <= x"306" else
    C4 when contador >= x"307" and contador <= x"308" else
    C4 when contador >= x"30D" and contador <= x"312" else
    B4 when contador >= x"313" and contador <= x"314" else
    C4 when contador >= x"319" and contador <= x"31E" else
    B4 when contador >= x"31F" and contador <= x"320" else
    C4 when contador >= x"325" and contador <= x"32A" else
    B4 when contador >= x"32B" and contador <= x"330" else
    C4 when contador >= x"331" and contador <= x"332" else
    A4 when contador >= x"333" and contador <= x"334" else
    B4 when contador >= x"335" and contador <= x"338" else
    C4 when contador >= x"339" and contador <= x"33A" else
    A4 when contador >= x"33B" and contador <= x"33C" else
    B4 when contador >= x"33D" and contador <= x"340" else
    C4 when contador >= x"341" and contador <= x"342" else
    A4 when contador >= x"343" and contador <= x"344" else
    B4 when contador >= x"345" and contador <= x"348" else
    C4 when contador >= x"349" and contador <= x"34A" else
    A4 when contador >= x"34B" and contador <= x"34C" else
    B4 when contador >= x"34D" and contador <= x"350" else
    C4 when contador >= x"351" and contador <= x"352" else
    A4 when contador >= x"353" and contador <= x"354" else
    D4 when contador >= x"359" and contador <= x"35A" else
    C4 when contador >= x"35B" and contador <= x"35C" else
    D4 when contador >= x"361" and contador <= x"362" else
    C4 when contador >= x"363" and contador <= x"364" else
    D4 when contador >= x"369" and contador <= x"36A" else
    C4 when contador >= x"36B" and contador <= x"36C" else
    D4 when contador >= x"375" and contador <= x"376" else
    C4 when contador >= x"377" and contador <= x"378" else
    D4 when contador >= x"381" and contador <= x"382" else
    C4 when contador >= x"383" and contador <= x"384" else
    D4 when contador >= x"38D" and contador <= x"38E" else
    C4 when contador >= x"38F" and contador <= x"390" else
    D4 when contador >= x"399" and contador <= x"39A" else
    C4 when contador >= x"39B" and contador <= x"39C" else
    D4 when contador >= x"3A5" and contador <= x"3A6" else
    C4 when contador >= x"3A7" and contador <= x"3A8" else
    C4 when contador >= x"3AD" and contador <= x"3B2" else
    B4 when contador >= x"3B3" and contador <= x"3B4" else
    C4 when contador >= x"3B9" and contador <= x"3BE" else
    B4 when contador >= x"3BF" and contador <= x"3C0" else
    C4 when contador >= x"3C5" and contador <= x"3CA" else
    B4 when contador >= x"3CB" and contador <= x"3D0" else
    C4 when contador >= x"3D1" and contador <= x"3D2" else
    A4 when contador >= x"3D3" and contador <= x"3D4" else
    "000000000000000000";  -- Default case (silence)

tono2 <=
    F2 when contador >= x"041" and contador <= x"046" else
    C2 when contador >= x"047" and contador <= x"04E" else
    E2 when contador >= x"04F" and contador <= x"050" else
    F2 when contador >= x"051" and contador <= x"056" else
    C2 when contador >= x"057" and contador <= x"05A" else
    F2 when contador >= x"05B" and contador <= x"05C" else
    E2 when contador >= x"05D" and contador <= x"05E" else
    DM2 when contador >= x"05F" and contador <= x"060" else
    D2 when contador >= x"061" and contador <= x"070" else
    F2 when contador >= x"071" and contador <= x"076" else
    C2 when contador >= x"077" and contador <= x"07E" else
    E2 when contador >= x"07F" and contador <= x"080" else
    F2 when contador >= x"081" and contador <= x"086" else
    C2 when contador >= x"087" and contador <= x"08A" else
    F2 when contador >= x"08B" and contador <= x"08C" else
    E2 when contador >= x"08D" and contador <= x"08E" else
    DM2 when contador >= x"08F" and contador <= x"090" else
    D2 when contador >= x"091" and contador <= x"0A0" else
    A2 when contador >= x"0A1" and contador <= x"0A4" else
    A3 when contador >= x"0A5" and contador <= x"0A6" else
    E2 when contador >= x"0A7" and contador <= x"0AA" else
    A3 when contador >= x"0AB" and contador <= x"0AE" else
    E2 when contador >= x"0AF" and contador <= x"0B0" else
    A2 when contador >= x"0B1" and contador <= x"0B4" else
    A2 when contador >= x"0B7" and contador <= x"0BA" else
    GM2 when contador >= x"0BB" and contador <= x"0BC" else
    A2 when contador >= x"0BD" and contador <= x"0BE" else
    B2 when contador >= x"0BF" and contador <= x"0C0" else
    D2 when contador >= x"0C1" and contador <= x"0C6" else
    A3 when contador >= x"0C7" and contador <= x"0CA" else
    D2 when contador >= x"0CB" and contador <= x"0CC" else
    A2 when contador >= x"0CD" and contador <= x"0D0" else
    A3 when contador >= x"0D1" and contador <= x"0D2" else
    E2 when contador >= x"0D3" and contador <= x"0D6" else
    A3 when contador >= x"0D7" and contador <= x"0DA" else
    E2 when contador >= x"0DB" and contador <= x"0DC" else
    A2 when contador >= x"0DD" and contador <= x"0E0" else
    A2 when contador >= x"0E3" and contador <= x"0E6" else
    Gm2 when contador >= x"0E7" and contador <= x"0E8" else
    A2 when contador >= x"0E9" and contador <= x"0EA" else
    B2 when contador >= x"0EB" and contador <= x"0EC" else
    D2 when contador >= x"0ED" and contador <= x"0F2" else
    A3 when contador >= x"0F3" and contador <= x"0F6" else
    D2 when contador >= x"0F7" and contador <= x"0F8" else
    A2 when contador >= x"0F9" and contador <= x"0FC" else
    A3 when contador >= x"0FD" and contador <= x"0FE" else
    E2 when contador >= x"0FF" and contador <= x"102" else
    A3 when contador >= x"103" and contador <= x"106" else
    E2 when contador >= x"107" and contador <= x"108" else
    A2 when contador >= x"109" and contador <= x"10C" else
    A2 when contador >= x"10F" and contador <= x"112" else
    GM2 when contador >= x"113" and contador <= x"114" else
    A2 when contador >= x"115" and contador <= x"116" else
    B2 when contador >= x"117" and contador <= x"118" else
    D2 when contador >= x"119" and contador <= x"11E" else
    A3 when contador >= x"11F" and contador <= x"122" else
    D2 when contador >= x"123" and contador <= x"124" else
    A2 when contador >= x"125" and contador <= x"128" else
    A3 when contador >= x"129" and contador <= x"12A" else
    E2 when contador >= x"12B" and contador <= x"12E" else
    A3 when contador >= x"12F" and contador <= x"132" else
    E2 when contador >= x"133" and contador <= x"134" else
    A2 when contador >= x"135" and contador <= x"138" else
    A2 when contador >= x"13B" and contador <= x"13E" else
    Gm2 when contador >= x"13F" and contador <= x"140" else
    A2 when contador >= x"141" and contador <= x"142" else
    B2 when contador >= x"143" and contador <= x"144" else
    D2 when contador >= x"145" and contador <= x"14A" else
    A3 when contador >= x"14B" and contador <= x"14E" else
    D2 when contador >= x"14F" and contador <= x"150" else
    A2 when contador >= x"151" and contador <= x"154" else
    A3 when contador >= x"155" and contador <= x"156" else
    E2 when contador >= x"157" and contador <= x"15A" else
    A3 when contador >= x"15B" and contador <= x"15E" else
    E2 when contador >= x"15F" and contador <= x"160" else
    A2 when contador >= x"161" and contador <= x"164" else
    A2 when contador >= x"167" and contador <= x"16A" else
    GM2 when contador >= x"16B" and contador <= x"16C" else
    A2 when contador >= x"16D" and contador <= x"16E" else
    B2 when contador >= x"16F" and contador <= x"170" else
    D2 when contador >= x"171" and contador <= x"176" else
    A3 when contador >= x"177" and contador <= x"17A" else
    D2 when contador >= x"17B" and contador <= x"17C" else
    A2 when contador >= x"17D" and contador <= x"180" else
    A3 when contador >= x"181" and contador <= x"182" else
    E2 when contador >= x"183" and contador <= x"186" else
    A3 when contador >= x"187" and contador <= x"18A" else
    E2 when contador >= x"18B" and contador <= x"18C" else
    A2 when contador >= x"18D" and contador <= x"190" else
    A2 when contador >= x"193" and contador <= x"196" else
    Gm2 when contador >= x"197" and contador <= x"198" else
    A2 when contador >= x"199" and contador <= x"19A" else
    B2 when contador >= x"19B" and contador <= x"19C" else
    D2 when contador >= x"19D" and contador <= x"1A2" else
    A3 when contador >= x"1A3" and contador <= x"1A6" else
    D2 when contador >= x"1A7" and contador <= x"1A8" else
    A2 when contador >= x"1A9" and contador <= x"1AC" else
    A3 when contador >= x"1AD" and contador <= x"1AE" else
    E2 when contador >= x"1AF" and contador <= x"1B2" else
    A3 when contador >= x"1B3" and contador <= x"1B6" else
    E2 when contador >= x"1B7" and contador <= x"1B8" else
    A2 when contador >= x"1B9" and contador <= x"1BC" else
    A2 when contador >= x"1BF" and contador <= x"1C2" else
    Gm2 when contador >= x"1C3" and contador <= x"1C4" else
    A2 when contador >= x"1C5" and contador <= x"1C6" else
    B2 when contador >= x"1C7" and contador <= x"1C8" else
    D2 when contador >= x"1C9" and contador <= x"1CE" else
    A3 when contador >= x"1CF" and contador <= x"1D2" else
    D2 when contador >= x"1D3" and contador <= x"1D4" else
    A2 when contador >= x"1D5" and contador <= x"1D8" else
    A3 when contador >= x"1D9" and contador <= x"1DA" else
    E2 when contador >= x"1DB" and contador <= x"1DE" else
    A3 when contador >= x"1DF" and contador <= x"1E2" else
    E2 when contador >= x"1E3" and contador <= x"1E4" else
    A2 when contador >= x"1E5" and contador <= x"1E8" else
    A2 when contador >= x"1EB" and contador <= x"1EE" else
    Gm2 when contador >= x"1EF" and contador <= x"1F0" else
    A2 when contador >= x"1F1" and contador <= x"1F2" else
    B2 when contador >= x"1F3" and contador <= x"1F4" else
    D2 when contador >= x"1F5" and contador <= x"1FA" else
    A3 when contador >= x"1FB" and contador <= x"1FE" else
    D2 when contador >= x"1FF" and contador <= x"200" else
    A3 when contador >= x"201" and contador <= x"208" else
    D2 when contador >= x"209" and contador <= x"238" else
    G3 when contador >= x"239" and contador <= x"240" else
    B2 when contador >= x"241" and contador <= x"244" else
    A2 when contador >= x"245" and contador <= x"25E" else
    E2 when contador >= x"25F" and contador <= x"262" else
    A2 when contador >= x"263" and contador <= x"264" else
    A3 when contador >= x"265" and contador <= x"266" else
    A2 when contador >= x"267" and contador <= x"26E" else
    A3 when contador >= x"26F" and contador <= x"272" else
    Gm3 when contador >= x"273" and contador <= x"274" else
    G3 when contador >= x"275" and contador <= x"276" else
    F3 when contador >= x"277" and contador <= x"278" else
    F3 when contador >= x"279" and contador <= x"27E" else
    C3 when contador >= x"27F" and contador <= x"282" else
    F3 when contador >= x"283" and contador <= x"292" else
    G3 when contador >= x"293" and contador <= x"294" else
    F3 when contador >= x"295" and contador <= x"296" else
    D2 when contador >= x"297" and contador <= x"298" else
    C2 when contador >= x"299" and contador <= x"29E" else
    G2 when contador >= x"29F" and contador <= x"2A2" else
    C2 when contador >= x"2A3" and contador <= x"2A4" else
    A2 when contador >= x"2A5" and contador <= x"2A6" else
    C2 when contador >= x"2A7" and contador <= x"2B2" else
    D2 when contador >= x"2B3" and contador <= x"2B4" else
    C2 when contador >= x"2B5" and contador <= x"2B6" else
    A2 when contador >= x"2B7" and contador <= x"2BE" else
    A3 when contador >= x"2BF" and contador <= x"2C2" else
    A2 when contador >= x"2C3" and contador <= x"2C4" else
    E2 when contador >= x"2C5" and contador <= x"2C6" else
    A2 when contador >= x"2C7" and contador <= x"2CC" else
    A3 when contador >= x"2CD" and contador <= x"2CE" else
    A2 when contador >= x"2CF" and contador <= x"2D0" else
    D2 when contador >= x"2D1" and contador <= x"2D6" else
    A3 when contador >= x"2D7" and contador <= x"2DA" else
    D2 when contador >= x"2DB" and contador <= x"2DC" else
    D3 when contador >= x"2DD" and contador <= x"2DE" else
    A3 when contador >= x"2DF" and contador <= x"2E4" else
    D3 when contador >= x"2E5" and contador <= x"2E6" else
    A3 when contador >= x"2E7" and contador <= x"2EA" else
    D2 when contador >= x"2EB" and contador <= x"2EC" else
    A3 when contador >= x"2ED" and contador <= x"2EE" else
    D2 when contador >= x"2EF" and contador <= x"2F0" else
    C3 when contador >= x"2F1" and contador <= x"2F2" else
    D3 when contador >= x"2F3" and contador <= x"2F4" else
    E3 when contador >= x"2F5" and contador <= x"2F6" else
    F3 when contador >= x"2F7" and contador <= x"2F8" else
    G3 when contador >= x"2F9" and contador <= x"2FA" else
    A3 when contador >= x"2FB" and contador <= x"2FC" else
    Am3 when contador >= x"2FD" and contador <= x"2FE" else
    C4 when contador >= x"2FF" and contador <= x"300" else
    F2 when contador >= x"301" and contador <= x"302" else
    G2 when contador >= x"303" and contador <= x"304" else
    A2 when contador >= x"305" and contador <= x"306" else
    Am2 when contador >= x"307" and contador <= x"308" else
    C3 when contador >= x"309" and contador <= x"30A" else
    D3 when contador >= x"30B" and contador <= x"30C" else
    E3 when contador >= x"30D" and contador <= x"30E" else
    F3 when contador >= x"30F" and contador <= x"310" else
    Cm2 when contador >= x"311" and contador <= x"312" else
    A2 when contador >= x"313" and contador <= x"314" else
    E2 when contador >= x"315" and contador <= x"318" else
    A2 when contador >= x"319" and contador <= x"31A" else
    A3 when contador >= x"31B" and contador <= x"31C" else
    A2 when contador >= x"31D" and contador <= x"324" else
    A3 when contador >= x"325" and contador <= x"328" else
    Gm3 when contador >= x"329" and contador <= x"32A" else
    G3 when contador >= x"32B" and contador <= x"32C" else
    FM3 when contador >= x"32D" and contador <= x"32E" else
    F3 when contador >= x"32F" and contador <= x"334" else
    C3 when contador >= x"335" and contador <= x"338" else
    F3 when contador >= x"339" and contador <= x"348" else
    G3 when contador >= x"349" and contador <= x"34A" else
    F3 when contador >= x"34B" and contador <= x"34C" else
    D2 when contador >= x"34D" and contador <= x"34E" else
    C2 when contador >= x"34F" and contador <= x"354" else
    "000000000000000000";  -- Default case (silence)

with contador select
silencio <= '0' When others;
			
end Behavioral;