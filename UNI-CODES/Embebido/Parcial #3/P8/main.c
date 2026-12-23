#include"conf.h"
// Iker y Sara EL MEJOR EQUIPO  <3
/*Variable global*/
uint16_t buffer[21];
uint16_t Convolucion(uint16_t *)();
#define Orden 21

//Falta Voltear vector
const double filtro[Orden] = {0, 0.0008661866575345, -1.862664770708e-18, -0.009379606223572, 6.739184450067e-18,
    0.03185584403768, -1.276689426737e-17, -0.08430039893725, 1.764341394673e-17, 0.310762760459,
    0.5003904280133, 0.310762760459, 1.764341394673e-17, -0.08430039893725, -1.276689426737e-17,
    0.03185584403768, 6.739184450067e-18, -0.009379606223572, -1.862664770708e-18, 0.0008661866575345, 0
};

uint16_t Convolucion(uint16_t *buffer){
    double acumulador = 0.0;

    // Realizar convolución
    for (int i = 0; i < Orden; i++) {
        acumulador += filtro[i] * (double)buffer[i];
    }

    // Limitar salida al rango del DAC (0-4095 para 12 bits)
    if (acumulador < 0) acumulador = 0;
    if (acumulador > 4095) acumulador = 4095;

    return (uint16_t)acumulador;
}

int main(void){
	confALL();

    // Inicializar buffer con ceros
    for(int i = 0; i < Orden; i++) { buffer[i] = 0; }

    //inicar ADC
    ADC1->CR2 |= ADC_CR2_SWSTART;
	while{}
}

void TIM3_IRQHandler(void){
	if(TIM3->SR & TIM_SR_UIF){
		while(!(ADC1->SR & ADC_SR_EOC));

        // Recorrimiento de buffer
		for(uint8_t i = Orden-1; i > 0; i--) {
            buffer[i] = buffer[i-1];
        }

		buffer[0] = ADC1->DR;

        uint16_t salida_filtrada = Convolucion(buffer);

        // Enviar resultado al DAC
        DAC->DHR12R2 = salida_filtrada;
        DAC->SWTRIGR |= (1 << 1);

        //Limpiar registro convolucion
        TIM3->SR &= ~(1<<0);
	}
}
