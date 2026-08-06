// main.c - STM32 Dual UART Test
// USART2 (PA2/PA3) -> PuTTY/USB
// USART1 (PA9/PA10) -> NodeMCU

#include <stm32f446xx.h>
#include "conf.h"
#include "comusart.h"

// Simple delay function
void delay_ms(uint32_t ms) {
    for(uint32_t i = 0; i < ms * 4000; i++) {
        __NOP();
    }
}

int main(void) {
    // Initialize all peripherals
    confALL();
    
    // Wait for system stabilization
    delay_ms(1000);
    
    // Send welcome messages
    USART2_New_Line("=== STM32 Dual UART Test ===");
    USART2_New_Line("USART2: PuTTY (You are here)");
    USART2_New_Line("USART1: NodeMCU");
    USART2_New_Line("");
    
    USART1_New_Line("STM32 Ready on USART1!");
    
    uint8_t counter = 0;
    
    while(1) {
        // ===== Check data from NodeMCU (USART1) =====
        if(USART1_Available()) {
            uint8_t received = USART1_Receivechar();
            
            // Echo to NodeMCU
            USART1_SendString("Echo: ");
            USART1_Sendchar(received);
            USART1_New_Line("");
            
            // Report to PuTTY
            USART2_SendString("[NodeMCU -> STM32] Received: ");
            USART2_Sendchar(received);
            USART2_SendString(" (0x");
            // Convert to hex for display
            uint8_t high = (received >> 4) & 0x0F;
            uint8_t low = received & 0x0F;
            USART2_Sendchar(high < 10 ? '0' + high : 'A' + high - 10);
            USART2_Sendchar(low < 10 ? '0' + low : 'A' + low - 10);
            USART2_New_Line(")");
            
            // Process commands
            if(received == CMD_START) {
                USART2_New_Line("[CMD] Starting counter...");
                USART1_New_Line("Starting counter...");
                
                for(int i = 0; i < 5; i++) {
                    char msg[20];
                    msg[0] = 'C';
                    msg[1] = 'o';
                    msg[2] = 'u';
                    msg[3] = 'n';
                    msg[4] = 't';
                    msg[5] = ':';
                    msg[6] = ' ';
                    msg[7] = '0' + i;
                    msg[8] = '\0';
                    
                    USART1_New_Line(msg);
                    USART2_New_Line(msg);
                    delay_ms(500);
                }
                
                // Send finish command
                USART1_Sendchar(CMD_FINISH);
                USART2_New_Line("[CMD] Counter finished!");
                USART1_New_Line("Counter finished!");
            }
        }
        
        // ===== Check data from PuTTY (USART2) =====
        if(USART2_Available()) {
            uint8_t received = USART2_Receivechar();
            
            // Echo to PuTTY
            USART2_SendString("[PuTTY -> STM32] You sent: ");
            USART2_Sendchar(received);
            USART2_New_Line("");
            
            // Forward to NodeMCU
            USART1_SendString("From PuTTY: ");
            USART1_Sendchar(received);
            USART1_New_Line("");
            
            // Special commands from PuTTY
            if(received == 's' || received == 'S') {
                USART2_New_Line("[CMD] Sending START to NodeMCU...");
                USART1_Sendchar(CMD_START);
            }
            else if(received == 'f' || received == 'F') {
                USART2_New_Line("[CMD] Sending FINISH to NodeMCU...");
                USART1_Sendchar(CMD_FINISH);
            }
            else if(received == 't' || received == 'T') {
                USART2_New_Line("[TEST] Sending test message to NodeMCU...");
                USART1_New_Line("Test from PuTTY!");
            }
        }
        
        // ===== Send periodic heartbeat every ~5 seconds =====
        static uint32_t heartbeat = 0;
        heartbeat++;
        if(heartbeat > 1000000) {
            USART2_SendString("[Heartbeat] STM32 alive #");
            USART2_Sendchar('0' + (counter % 10));
            USART2_New_Line("");
            
            USART1_SendString("Heartbeat #");
            USART1_Sendchar('0' + (counter % 10));
            USART1_New_Line("");
            
            counter++;
            heartbeat = 0;
        }
    }
}