#include "lcdi2c.h"

/*Funciones internas*/
static void Lcd_Send_Command(uint8_t cmd);
static void LCD_Write4Bits(uint8_t data);
static void LCD_PulseEnable(uint8_t data);

// Delay en milisegundos usando SysTick (funciona a cualquier frecuencia)
void delay_ms(uint32_t ms){
    // Usar SysTick: carga el valor para contar 1ms a la frecuencia del sistema
    // SystemCoreClock = frecuencia del core (configurada por confRCC)
    // A 16MHz: SystemCoreClock/1000 = 16000 ticks por ms
    for(uint32_t i = 0; i < ms; i++) {
        SysTick->LOAD = (SystemCoreClock / 1000) - 1;
        SysTick->VAL  = 0;
        SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
        while(!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
        SysTick->CTRL = 0;
    }
}

// Inicializar LCD (secuencia exacta del datasheet HD44780)
void Lcd_Init(void){
    // Esperar >40ms después de encendido
    delay_ms(50);
    I2C_Write(ADRS_LCD_IC, LCD_BACKLIGHT);
    delay_ms(50);

    // Paso 1: Forzar modo 8-bit (3 veces) con delays del datasheet
    LCD_Write4Bits(INTERFACE_8B);
    delay_ms(5);   // >4.1ms
    LCD_Write4Bits(INTERFACE_8B);
    delay_ms(2);   // >100us
    LCD_Write4Bits(INTERFACE_8B);
    delay_ms(2);

    // Paso 2: Cambiar a modo 4-bit
    LCD_Write4Bits(INTERFACE_4B);
    delay_ms(2);

    // Paso 3: Configuración completa en 4-bit
    Lcd_Send_Command(FUN_SET_4B);   // 2 líneas, fuente 5x8
    delay_ms(2);
    Lcd_Send_Command(DISLAY_OFF);   // Display OFF
    delay_ms(2);
    Lcd_Send_Command(CLEAR_DISPLAY); // Clear display
    delay_ms(5);                     // >1.52ms para clear
    Lcd_Send_Command(ENTRY_MODE);   // Modo entrada: izq a der, sin shift
    delay_ms(2);
    Lcd_Send_Command(COMBINADO_FUNSET); // Display ON, cursor OFF, blink OFF
    delay_ms(2);
}

// Limpiar LCD
void Lcd_Clear(void){
	Lcd_Send_Command(CLEAR_DISPLAY);
	delay_ms(2);
}

// Regresar cursor a inicio
void Lcd_Return_Home(void){
	Lcd_Send_Command(RET_HOME);
	delay_ms(2);
}

// Enviar un carácter
void Lcd_Send_Char(char c){
	uint8_t high = c & 0xF0;
	uint8_t low = (c << 4) & 0xF0;
	LCD_Write4Bits(high | REGISTER_SELECT | LCD_BACKLIGHT);
	LCD_Write4Bits(low  | REGISTER_SELECT | LCD_BACKLIGHT);
}

// Enviar una cadena
void Lcd_Send_String(const char * str){
	while(*str){
		Lcd_Send_Char(*str++);
	}
}

/*Funciones internas*/

static void Lcd_Send_Command(uint8_t data){
	uint8_t high = data & 0xF0;
	uint8_t low = (data << 4) & 0xF0;
	LCD_Write4Bits(high | LCD_BACKLIGHT);
	LCD_Write4Bits(low | LCD_BACKLIGHT);
}

static void LCD_Write4Bits(uint8_t data){ 
	I2C_Write(ADRS_LCD_IC, data);
	LCD_PulseEnable(data);
}

static void LCD_PulseEnable(uint8_t data){
	I2C_Write(ADRS_LCD_IC, data | ENABLE_BIT);
	delay_ms(1);
	I2C_Write(ADRS_LCD_IC, data & (~ENABLE_BIT));
}

// Posicionar cursor en LCD (fila 0-1, columna 0-15)
void Lcd_SetCursor(uint8_t row, uint8_t col) {
	uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
	Lcd_Send_Command(addr);
}
