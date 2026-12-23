#include "conf.h"

int main(void){
	//lcdClear();
	//lcdCursorOFF();
	//lcdCursorON();
	//lcdBlinkOFF();
	//lcdBlinkON();
	confRCC(); /*Llamada de la funcion*/
	confGPIO();

	initLCD();

	//lcdImprimir("Calamargo Elegante");
	
	lcdImprimir("Helado de jamon");
 
	while(1){
		lcdScrollLeft(5);
				delay_ms();

				delay_ms();

				delay_ms();

		lcdScrollRight(5);
		delay_ms();
				delay_ms();

				delay_ms();

				delay_ms();

	}
}