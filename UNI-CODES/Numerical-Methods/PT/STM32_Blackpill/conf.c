#include "conf.h"

// ===== CONFIGURACIÓN DE RELOJES =====
void confRCC(void) {
    // Habilitar relojes para GPIO
    RCC->AHB1ENR |= (1 << 0);  // GPIOA
    RCC->AHB1ENR |= (1 << 1);  // GPIOB
    
    // Habilitar reloj para USART1 (APB2)
    RCC->APB2ENR |= (1 << 4);  // USART1
    
    // Habilitar reloj para I2C1 (APB1)
    RCC->APB1ENR |= (1 << 21); // I2C1
}

// ===== CONFIGURACIÓN DE GPIO =====
void confGPIO(void) {
    // ===== CONFIGURACIÓN USART1 (Blackpill) =====
    // PA9 -> TX (Alternate Function)
    // PA10 -> RX (Alternate Function)
    GPIOA->MODER |= (2 << (2*9)) | (2 << (2*10));  // Modo AF
    GPIOA->AFR[1] |= (7 << (4*1)) | (7 << (4*2));  // AF7 = USART1 (AFR[1] para PA9-PA10)
    
    // ===== CONFIGURACIÓN I2C1 (PB6 = SCL, PB7 = SDA) =====
    // PB6 y PB7 como Alternate Function (AF4 = I2C1)
    GPIOB->MODER |= (2 << (6*2)) | (2 << (7*2));     // AF mode
    GPIOB->OTYPER |= (1 << 6) | (1 << 7);             // Open Drain
    GPIOB->OSPEEDR |= (3 << (6*2)) | (3 << (7*2));   // High speed
    GPIOB->AFR[0] |= (4 << (6*4)) | (4 << (7*4));    // AF4 = I2C1
}

// ===== CONFIGURACIÓN DE USART1 (Blackpill) =====
void confUSART(void) {
    // Configuración USART1: 9600 baudios, 8N1
    // PA9 = TX, PA10 = RX
    USART1->CR1 |= (1 << 15)  // Oversampling by 8
                |  (1 << 3)   // Transmitter enable
                |  (1 << 2)   // Receiver enable
                |  (1 << 13); // USART enable
    
    // BRR para 9600 baudios @ 16MHz con oversampling 8
    USART1->BRR = 0xD06;
}

// ===== CONFIGURACIÓN DE I2C1 =====
void confI2C(void) {
    I2C1->CR2 |= (16 << 0);    // Frecuencia del periférico: 16MHz
    I2C1->CCR |= (80 << 0);    // Modo estándar 100kHz
    I2C1->TRISE |= (17 << 0);  // Tiempo de subida: 17
    I2C1->CR1 |= (1 << 0);     // Habilitar I2C
}

// ===== CONFIGURACIÓN COMPLETA =====
void confALL(void) {
    confRCC();
    confGPIO();
    confUSART();
    confI2C();
}
