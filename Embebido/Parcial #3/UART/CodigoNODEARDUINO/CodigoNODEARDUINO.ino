// NodeMCU V3 UART Communication with STM32
// Uses SoftwareSerial for STM32, Hardware Serial for USB debugging

#include <SoftwareSerial.h>

#define CMD_START 0xA1  // Command to start counter
#define CMD_FINISH 0xB1 // Command when counter is done

// SoftwareSerial for STM32 communication
// RX = D6 (GPIO12), TX = D5 (GPIO14)
SoftwareSerial stm32Serial(12, 14); // RX=GPIO12, TX=GPIO14

void setup() {
  // Hardware Serial for USB debugging
  Serial.begin(115200);
  Serial.println("\n\nNodeMCU Starting...");
  
  // Software Serial for STM32 communication
  stm32Serial.begin(9600);
  
  delay(1000);
  Serial.println("NodeMCU Ready!");
  stm32Serial.println("NodeMCU Ready via SoftwareSerial!");
}

void loop() {
  // Check if data received from STM32
  if (stm32Serial.available() > 0) {
    char receivedByte = stm32Serial.read();
    
    // Show on USB Serial Monitor
    Serial.print("From STM32: ");
    Serial.println(receivedByte);
    
    // Process commands
    if (receivedByte == CMD_START) {
      Serial.println(">> Received CMD_START");
      stm32Serial.println("ACK: CMD_START received");
      
    } else if (receivedByte == CMD_FINISH) {
      Serial.println(">> Received CMD_FINISH");
      stm32Serial.println("ACK: CMD_FINISH received");
      
    } else {
      // Echo back to STM32
      stm32Serial.print("Echo: ");
      stm32Serial.println(receivedByte);
    }
  }
  
  // Send test message to STM32 every 2 seconds
  static unsigned long lastSend = 0;
  if (millis() - lastSend > 2000) {
    stm32Serial.println("Hello from NodeMCU!");
    Serial.println("Sent to STM32: Hello from NodeMCU!");
    lastSend = millis();
  }
}

// Function to send a command to STM32
void sendCommand(uint8_t cmd) {
  stm32Serial.write(cmd);
  Serial.print("Sent command: 0x");
  Serial.println(cmd, HEX);
}

// Function to send a string to STM32
void sendString(const char* str) {
  stm32Serial.print(str);
  Serial.print("Sent string: ");
  Serial.println(str);
}