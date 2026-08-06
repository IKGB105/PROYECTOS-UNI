/**
 * @file main.c
 * @brief STM32F446 RFID Reader with NodeMCU UART Communication
 * 
 * Based on proven STM32F103 reference implementation
 * Key insight: Use RC522_ToCard() for ALL operations, not separate Transceive
 */

#include "stm32f446xx.h"
#include "rc522.h"
#include <stdio.h>
#include <string.h>

// Forward declarations
void SystemClock_Config(void);
void confGPIO(void);
void confUSART(void);
void confSPI(void);
extern void delay_ms(volatile uint32_t ms);

// External UART functions (defined in comusart.c)
extern void USART_Sendchar(uint8_t ch);
extern void USART_SendString(const char *str);
extern void USART1_Sendchar(uint8_t ch);
extern void USART1_SendString(const char *str);
extern uint8_t USART1_Available(void);
extern uint8_t USART1_Receivechar(void);

// =================== UART2 DEBUG ===================
// Functions defined in comusart.c - only declare them here
// void USART_Sendchar(uint8_t ch);
// void USART_SendString(const char *str);

void printHex(uint8_t *buffer, uint8_t len) {
    char msg[128];
    for(uint8_t i = 0; i < len; i++) {
        sprintf(msg, "%02X ", buffer[i]);
        USART_SendString(msg);
    }
}

// =================== UART1 NODEMCU ===================
// Functions defined in comusart.c - only declare them here
// void USART1_Sendchar(uint8_t ch);
// void USART1_SendString(const char *str);
// uint8_t USART1_Available(void);
// uint8_t USART1_Receivechar(void);

// =================== COMMAND BUFFER ===================
char cmdBuffer[128];
uint8_t cmdIndex = 0;

// Write data based on level code
void prepareWriteData(uint8_t levelCode, uint8_t *writeData) {
    memset(writeData, 0, 16);
    if (levelCode == '0') {
        memcpy(writeData, "ADMIN       ", 16);
    } else if (levelCode == '1') {
        memcpy(writeData, "STUDENT     ", 16);
    } else if (levelCode == '2') {
        memcpy(writeData, "VISITOR     ", 16);
    } else {
        memcpy(writeData, "UNKNOWN     ", 16);
    }
}

// Print block data as both HEX and ASCII
void printBlockDataFormatted(uint8_t *blockData) {
    USART_SendString("   HEX: ");
    printHex(blockData, 16);
    USART_SendString("\r\n   TXT: ");
    
    for(uint8_t i = 0; i < 16; i++) {
        uint8_t ch = blockData[i];
        if (ch >= 32 && ch <= 126) {
            USART_Sendchar(ch);
        } else {
            USART_Sendchar('.');
        }
    }
    USART_SendString("\r\n");
}

// =================== MIFARE OPERATIONS ===================

/**
 * Read block - using RC522_ToCard like the reference
 */
int MIFARE_Read(uint8_t blockAddr, uint8_t *recvData) {
    uint8_t status;
    uint16_t unLen;

    recvData[0] = 0x30;  // READ command
    recvData[1] = blockAddr;
    RC522_CalculateCRC(recvData, 2, &recvData[2]);
    
    status = RC522_ToCard(PCD_Transceive, recvData, 4, recvData, &unLen);

    if ((status != MI_OK) || (unLen != 0x90)) {  // 0x90 = 144 bits = 16 bytes * 8 + 2 bytes CRC
        return -1;
    }

    return 0;
}

/**
 * Write block - using RC522_ToCard like the reference
 */
int MIFARE_Write(uint8_t blockAddr, uint8_t *writeData) {
    uint8_t status;
    uint16_t recvBits;
    uint8_t i;
    uint8_t buff[18];

    // Step 1: Send write command
    buff[0] = 0xA0;  // WRITE command
    buff[1] = blockAddr;
    RC522_CalculateCRC(buff, 2, &buff[2]);
    
    status = RC522_ToCard(PCD_Transceive, buff, 4, buff, &recvBits);

    if (status != MI_OK) {
        return -1;
    }

    // Step 2: Send data
    if (status == MI_OK) {
        for (i = 0; i < 16; i++) {
            buff[i] = writeData[i];
        }
        RC522_CalculateCRC(buff, 16, &buff[16]);
        status = RC522_ToCard(PCD_Transceive, buff, 18, buff, &recvBits);

        if (status != MI_OK) {
            return -1;
        }
    }

    return 0;
}

/**
 * Authentication - using RC522_ToCard like the reference
 */
int MIFARE_Auth(uint8_t authMode, uint8_t blockAddr, uint8_t *key, uint8_t *uid) {
    uint8_t status;
    uint16_t recvBits;
    uint8_t i;
    uint8_t buff[12];

    // Build auth command
    buff[0] = authMode;
    buff[1] = blockAddr;
    for (i = 0; i < 6; i++) {
        buff[i + 2] = key[i];
    }
    for (i = 0; i < 4; i++) {
        buff[i + 8] = uid[i];
    }

    status = RC522_ToCard(PCD_AUTHENT, buff, 12, buff, &recvBits);

    if ((status != MI_OK) || (!(RC522_ReadReg(Status2Reg) & 0x08))) {
        return -1;
    }

    return 0;
}

// =================== MAIN ===================
int main(void) {
    char msg[128];
    
    // System init
    SystemClock_Config();
    confGPIO();
    confUSART();
    confSPI();
    
    USART_SendString("\r\n\r\n");
    USART_SendString("=========================================\r\n");
    USART_SendString("  STM32 RFID + NodeMCU Communication\r\n");
    USART_SendString("=========================================\r\n");
    USART_SendString("USART2: Debug (PuTTY)\r\n");
    USART_SendString("USART1: NodeMCU Web Server\r\n");
    delay_ms(100);
    
    // Send init message to NodeMCU
    USART1_SendString("STM32_READY\r\n");
    
    // Reset RC522
    RC522_ResetLow();
    delay_ms(50);
    RC522_ResetHigh();
    delay_ms(100);
    
    // Check version
    uint8_t version = RC522_ReadReg(VersionReg);
    sprintf(msg, "RC522 Version: 0x%02X\r\n", version);
    USART_SendString(msg);
    
    // Initialize RC522
    RC522_Init();
    RC522_SetBitMask(TxControlReg, 0x03);
    
    USART_SendString("RC522 Initialized\r\n");
    USART_SendString("=========================================\r\n");
    USART_SendString("Place a card...\r\n\r\n");
    
    uint8_t atqa[2], atqaLen, uid[10], uidLen;
    uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    uint32_t cardCount = 0;
    
    // Command buffer
    uint8_t pendingWrite = 0;
    uint32_t lastRxTime = 0;
    
    while(1) {
        // Drain UART buffer - simple protocol: just read a single character (0, 1, or 2)
        uint8_t levelCode = 0;
        uint32_t uart_wait_count = 0;
        
        while(USART1_Available() && uart_wait_count < 100) {
            levelCode = USART1_Receivechar();
            
            // Debug: show received character
            char msg2[64];
            sprintf(msg2, "[RX: 0x%02X='%c'] ", levelCode, (levelCode >= 32 && levelCode <= 126) ? levelCode : '.');
            USART_SendString(msg2);
            
            if (levelCode == '0' || levelCode == '1' || levelCode == '2') {
                char level_name[20];
                if (levelCode == '0') strcpy(level_name, "ADMIN");
                else if (levelCode == '1') strcpy(level_name, "STUDENT");
                else strcpy(level_name, "VISITOR");
                
                sprintf(msg2, "\r\n[NodeMCU] Write level: %s\r\n", level_name);
                USART_SendString(msg2);
                pendingWrite = levelCode;  // Store the level code
                break;
            }
            uart_wait_count++;
        }
        
        // Detect card
        if(RC522_RequestA(atqa, &atqaLen) == 0) {
            // Get UID
            if(RC522_AnticollCL1(uid, &uidLen) == 0) {
                // Select card
                if(RC522_Select(uid) == 0) {
                    cardCount++;
                    
                    sprintf(msg, "\r\n[%u] CARD DETECTED\r\n", (unsigned int)cardCount);
                    USART_SendString(msg);
                    
                    USART_SendString("UID: ");
                    printHex(uid, 4);
                    USART_SendString("\r\n");
                    
                    // Send UID to NodeMCU
                    sprintf(msg, "UID:%02X%02X%02X%02X\r\n", uid[0], uid[1], uid[2], uid[3]);
                    USART1_SendString(msg);
                    USART_SendString("[SENT to NodeMCU] ");
                    USART_SendString(msg);
                    
                    // --- BLOCK 4 READ ---
                    USART_SendString("\n1. READING block 4...\r\n");
                    uint8_t blockData[18];
                    
                    if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                        if(MIFARE_Read(4, blockData) == 0) {
                            printBlockDataFormatted(blockData);
                            
                            // Send block data to NodeMCU
                            sprintf(msg, "DATA:");
                            USART1_SendString(msg);
                            for(uint8_t i = 0; i < 16; i++) {
                                sprintf(msg, "%02X", blockData[i]);
                                USART1_SendString(msg);
                            }
                            USART1_SendString("\r\n");
                        } else {
                            USART_SendString("   FAILED\r\n");
                            USART1_SendString("READ:FAIL\r\n");
                        }
                    } else {
                        USART_SendString("   Auth FAILED\r\n");
                        USART1_SendString("AUTH:FAIL\r\n");
                    }
                    
                    delay_ms(50);
                    
                    // --- BLOCK 4 WRITE (if pending) ---
                    if (pendingWrite >= '0' && pendingWrite <= '2') {
                        USART_SendString("\n2. WRITING to block 4...\r\n");
                        uint8_t writeData[16];
                        prepareWriteData(pendingWrite, writeData);
                        
                        USART_SendString("   Data to write: ");
                        printBlockDataFormatted(writeData);
                        
                        if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                            if(MIFARE_Write(4, writeData) == 0) {
                                USART_SendString("   WRITE OK\r\n");
                                USART1_SendString("WRITE:OK\r\n");
                            } else {
                                USART_SendString("   WRITE FAILED\r\n");
                                USART1_SendString("WRITE:FAIL\r\n");
                            }
                        } else {
                            USART_SendString("   Auth FAILED\r\n");
                            USART1_SendString("AUTH:FAIL\r\n");
                        }
                        
                        pendingWrite = 0;
                    }
                    
                    // Stop crypto session after all operations
                    RC522_StopCrypto1();
                    delay_ms(50);
                    
                    RC522_StopCrypto1();
                    USART_SendString("\r\n=== DONE ===\r\n");
                    delay_ms(3000);
                }
            }
        }
        
        delay_ms(300);
    }
}

// =================== SYSTEM CONFIG ===================

void SystemClock_Config(void) {
    RCC->CR |= RCC_CR_HSEON;
    while(!(RCC->CR & RCC_CR_HSERDY));
    
    RCC->PLLCFGR = 0;
    RCC->PLLCFGR |= (8 << RCC_PLLCFGR_PLLM_Pos);
    RCC->PLLCFGR |= (360 << RCC_PLLCFGR_PLLN_Pos);
    RCC->PLLCFGR |= (0 << RCC_PLLCFGR_PLLP_Pos);
    RCC->PLLCFGR |= (7 << RCC_PLLCFGR_PLLQ_Pos);
    RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_HSE;
    
    RCC->CR |= RCC_CR_PLLON;
    while(!(RCC->CR & RCC_CR_PLLRDY));
    
    FLASH->ACR = FLASH_ACR_ICEN | FLASH_ACR_DCEN | 
                 FLASH_ACR_PRFTEN | FLASH_ACR_LATENCY_5WS;
    
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV4;
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV2;
    
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
    
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    
    volatile uint32_t temp = RCC->AHB1ENR;
    (void)temp;
}
