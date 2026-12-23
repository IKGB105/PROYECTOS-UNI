# STM32F446 RFID Driver - RC522 MIFARE System

A complete embedded systems driver for RFID card reading and writing using the **RC522** module with **MIFARE Classic** cards on an STM32F446 microcontroller. This system communicates with NodeMCU via USART1 and outputs debug information via USART2.

---

## 📋 Table of Contents

1. [System Overview](#system-overview)
2. [Hardware Configuration](#hardware-configuration)
3. [Initialization Guide](#initialization-guide)
4. [API Documentation](#api-documentation)
5. [Important Considerations & Quirks](#important-considerations--quirks)
6. [Error Codes](#error-codes)
7. [Usage Examples](#usage-examples)
8. [Troubleshooting](#troubleshooting)

---

## 🎯 System Overview

### Components
- **STM32F446RETx**: 180MHz ARM Cortex-M4 microcontroller
- **RC522**: RFID reader/writer module (SPI interface)
- **MIFARE Classic Cards**: NFC cards with 1KB storage
- **NodeMCU**: WiFi-enabled controller for IoT integration
- **PuTTY/Serial Monitor**: Debug terminal (9600 baud)

### Architecture
```
┌─────────────────────────────────────────────────────────┐
│                  STM32F446RETx (180MHz)                 │
│                                                         │
│  SPI1            USART2              USART1             │
│   │               │                    │                │
│   └─ RC522       └─ PuTTY (9600)      └─ NodeMCU       │
│      (2.8MHz)      (Debug)               (9600)         │
└─────────────────────────────────────────────────────────┘
```

### Functionality
- **Read MIFARE blocks** (16 bytes per block)
- **Write MIFARE blocks** with authentication
- **Card detection** using REQA/ANTICOLL
- **UID extraction** (4-7 bytes)
- **Dual-UART communication** for debug and IoT

---

## 🔌 Hardware Configuration

### Pin Mapping

| Pin | Function | Notes |
|-----|----------|-------|
| PA2 | USART2 TX | Debug output (PuTTY) |
| PA3 | USART2 RX | Debug input |
| PA4 | SPI1 NSS (CS) | Manual CS control (active LOW) |
| PA5 | SPI1 SCK | Clock line |
| PA6 | SPI1 MISO | Data in |
| PA7 | SPI1 MOSI | Data out |
| PA8 | RC522 RST | Reset pin (active HIGH) |
| PA9 | USART1 TX | NodeMCU communication |
| PA10 | USART1 RX | NodeMCU communication |
| PC13 | LED | Status indicator |

### Clock Configuration

- **System Clock**: 180 MHz (PLL from 8MHz HSE)
- **APB1 (USART2)**: 45 MHz
- **APB2 (USART1, SPI1)**: 90 MHz
- **SPI1 Clock**: 90 MHz / 32 = **2.8 MHz** (RC522 requirement)

### UART Settings

| UART | Baud Rate | Clock | Device |
|------|-----------|-------|--------|
| USART2 | 9600 | 45 MHz | Debug/PuTTY |
| USART1 | 9600 | 90 MHz | NodeMCU |

---

## 🚀 Initialization Guide

### Step 1: System Initialization

```c
int main(void) {
    // Configure system clock and peripherals
    SystemClock_Config();
    confGPIO();
    confUSART();
    confSPI();
    
    // Send debug message
    USART_SendString("System initialized\r\n");
    
    // Continue to RC522 init...
}
```

### Step 2: RC522 Initialization

```c
// 1. Hold RC522 in reset state
RC522_ResetLow();
delay_ms(50);

// 2. Release reset
RC522_ResetHigh();
delay_ms(100);

// 3. Read and verify version register
uint8_t version = RC522_ReadReg(VersionReg);
printf("RC522 Version: 0x%02X\r\n", version);
// Expected: 0x92 (version) or similar for RC522/RC524

// 4. Initialize RC522
RC522_Init();

// 5. Enable transmitter
RC522_SetBitMask(TxControlReg, 0x03);

USART_SendString("RC522 Ready\r\n");
```

### Step 3: Card Detection Loop

```c
uint8_t uid[10];
uint8_t uidLen;
uint8_t atqa[2];
uint8_t atqaLen;

while(1) {
    // RequestA sends the REQA command
    if(RC522_RequestA(atqa, &atqaLen) == 0) {
        
        // Anticollision collision loop
        if(RC522_AnticollCL1(uid, &uidLen) == 0) {
            
            // Select card
            if(RC522_Select(uid) == 0) {
                // Card detected! UID is in uid[] array
                printf("Card UID: ");
                for(int i = 0; i < 4; i++) {
                    printf("%02X ", uid[i]);
                }
                printf("\r\n");
                
                // Continue with read/write operations...
            }
        }
    }
    delay_ms(300);  // Wait before next poll
}
```

---

## 📚 API Documentation

### Core RC522 Functions

#### `void RC522_Init(void)`
Initializes the RC522 module.

**Parameters**: None

**Return**: None

**Side Effects**:
- Soft resets RC522
- Configures timer, CRC, gain settings
- Sets maximum sensitivity (RxGain = 0x7F)

**Example**:
```c
RC522_Init();
```

---

#### `int RC522_RequestA(uint8_t *atqa, uint8_t *atqaLen)`
Sends REQA command to detect cards.

**Parameters**:
- `atqa`: Pointer to buffer for ATQA response (2 bytes)
- `atqaLen`: Pointer to store ATQA length

**Return**:
- `MI_OK (0)`: Card detected
- `MI_NOTAGERR (1)`: No tag detected
- `MI_ERR (2)`: Error occurred

**Side Effects**: None

**Example**:
```c
uint8_t atqa[2], atqaLen;
if(RC522_RequestA(atqa, &atqaLen) == MI_OK) {
    printf("Card detected! ATQA: %02X %02X\r\n", atqa[0], atqa[1]);
}
```

---

#### `int RC522_AnticollCL1(uint8_t *uid, uint8_t *uidLen)`
Anti-collision loop for CL1 (main) cascade level. Extracts UID from card.

**Parameters**:
- `uid`: Pointer to 10-byte buffer for UID
- `uidLen`: Pointer to store UID length (typically 4 or 7)

**Return**:
- `MI_OK (0)`: UID obtained successfully
- `MI_ERR (2)`: Error during anti-collision

**Side Effects**: None (read-only operation)

**Important**: 
- Must be called after `RC522_RequestA()`
- UID length varies: typically 4 bytes for standard cards

**Example**:
```c
uint8_t uid[10], uidLen;
if(RC522_AnticollCL1(uid, &uidLen) == MI_OK) {
    printf("UID (%d bytes): ", uidLen);
    for(int i = 0; i < uidLen; i++) {
        printf("%02X ", uid[i]);
    }
    printf("\r\n");
}
```

---

#### `int RC522_Select(uint8_t *uid)`
Sends SELECT command to choose a specific card.

**Parameters**:
- `uid`: Pointer to UID buffer (extracted from anti-collision)

**Return**:
- `MI_OK (0)`: Card selected successfully
- `MI_ERR (2)`: Selection failed

**Side Effects**: 
- Prepares card for authentication
- Cannot read/write until this is called

**Example**:
```c
if(RC522_Select(uid) == MI_OK) {
    printf("Card selected\r\n");
}
```

---

#### `int RC522_Auth(uint8_t authMode, uint8_t blockAddr, uint8_t *key, uint8_t *uid)`
Authenticates access to a specific block on the card.

**Parameters**:
- `authMode`: Authentication type
  - `PICC_AUTHENT1A (0x60)`: Key A authentication
  - `PICC_AUTHENT1B (0x61)`: Key B authentication
- `blockAddr`: Block number (0-63 for 1KB card)
- `key`: Pointer to 6-byte key
- `uid`: Pointer to 4-byte UID (last 4 bytes only)

**Return**:
- `MI_OK (0)`: Authentication successful
- `-1`: Authentication failed

**Side Effects**:
- ⚠️ **CRITICAL**: Destroys any previous authentication session
- Must be called before each read/write
- Creates crypto session (checked by Status2Reg bit 3)

**Important Quirks**:
- Default key for new cards: `{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}`
- Authentication is per-block (different blocks may have different keys)
- **Blocks 0 and trailer blocks are manufacturer locked**
- Calling `RC522_Transceive()` without authentication will clear the session

**Example**:
```c
uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == MI_OK) {
    printf("Block 4 authenticated\r\n");
}
```

---

#### `int MIFARE_Read(uint8_t blockAddr, uint8_t *recvData)`
Reads a 16-byte block from a MIFARE card.

**Parameters**:
- `blockAddr`: Block number to read (0-63)
- `recvData`: Pointer to 18-byte buffer (returns 16 data bytes + status)

**Return**:
- `0`: Read successful (data in `recvData[0..15]`)
- `-1`: Read failed

**Side Effects**: 
- Requires prior `RC522_Auth()` call
- Crypto session must be active

**Important Notes**:
- Block 0 (manufacturer block) is readable but contains UID
- Blocks 3, 7, 11, ... 63 are trailer blocks (access control, keys)
- Data blocks: 1-2, 4-6, 8-10, ... (each 16 bytes)

**Example**:
```c
uint8_t blockData[18];
if(MIFARE_Read(4, blockData) == 0) {
    printf("Block 4 data (hex): ");
    for(int i = 0; i < 16; i++) {
        printf("%02X ", blockData[i]);
    }
    printf("\r\n");
}
```

---

#### `int MIFARE_Write(uint8_t blockAddr, uint8_t *writeData)`
Writes a 16-byte block to a MIFARE card.

**Parameters**:
- `blockAddr`: Block number to write (0-63)
- `writeData`: Pointer to 16-byte buffer with data to write

**Return**:
- `0`: Write successful
- `-1`: Write failed

**Side Effects**:
- Modifies card data (irreversible unless overwritten)
- Requires prior `RC522_Auth()` call
- Crypto session must be active

**Important Warnings**:
- ⚠️ **Cannot write to block 0** (manufacturer locked)
- ⚠️ **Cannot write to trailer blocks** (3, 7, 11, ...) without special procedures
- Each write is a 2-step process: send command, then send data
- CRC is automatically calculated and appended

**Example**:
```c
uint8_t writeData[16] = "STUDENT     ";  // Null-padded to 16 bytes
if(MIFARE_Write(4, writeData) == 0) {
    printf("Write successful\r\n");
}
```

---

#### `void RC522_StopCrypto1(void)`
Terminates the current authentication session.

**Parameters**: None

**Return**: None

**Side Effects**:
- Clears MFCrypto1On flag (Status2Reg bit 3)
- Allows new authentication with different block/key

**Important**:
- Must be called between consecutive authentications
- Clearing it when not in crypto mode is safe (idempotent)

**Example**:
```c
RC522_StopCrypto1();  // End session
```

---

### Low-Level Register Functions

#### `void RC522_WriteReg(uint8_t addr, uint8_t val)`
Writes a single byte to an RC522 register.

**Parameters**:
- `addr`: Register address (0x01-0x37)
- `val`: Value to write

**Return**: None

**Example**:
```c
RC522_WriteReg(TxControlReg, 0x03);  // Enable TX1, TX2
```

---

#### `uint8_t RC522_ReadReg(uint8_t addr)`
Reads a single byte from an RC522 register.

**Parameters**:
- `addr`: Register address

**Return**: Register value

**Example**:
```c
uint8_t version = RC522_ReadReg(VersionReg);
printf("Version: 0x%02X\r\n", version);
```

---

#### `void RC522_SetBitMask(uint8_t reg, uint8_t mask)`
Sets specified bits in a register (OR operation).

**Parameters**:
- `reg`: Register address
- `mask`: Bits to set (1 = set, 0 = no change)

**Return**: None

**Example**:
```c
RC522_SetBitMask(TxControlReg, 0x03);  // Set bits 0 and 1
```

---

#### `void RC522_ClearBitMask(uint8_t reg, uint8_t mask)`
Clears specified bits in a register (AND NOT operation).

**Parameters**:
- `reg`: Register address
- `mask`: Bits to clear (1 = clear, 0 = no change)

**Return**: None

**Example**:
```c
RC522_ClearBitMask(BitFramingReg, 0x80);  // Clear StartSend bit
```

---

### UART Functions

#### `void USART_SendString(const char *str)`
Sends a null-terminated string via USART2 (debug).

**Parameters**:
- `str`: Pointer to string

**Return**: None

**Baud Rate**: 9600

**Example**:
```c
USART_SendString("Hello, PuTTY!\r\n");
```

---

#### `void USART1_SendString(const char *str)`
Sends a null-terminated string via USART1 (NodeMCU).

**Parameters**:
- `str`: Pointer to string

**Return**: None

**Baud Rate**: 9600

**Example**:
```c
USART1_SendString("UID:1A2B3C4D\r\n");
```

---

#### `void USART_PrintHex(uint8_t *buffer, uint8_t len)`
Prints hex data via USART2 in format: `XX XX XX ...`

**Parameters**:
- `buffer`: Pointer to data buffer
- `len`: Number of bytes to print

**Return**: None

**Example**:
```c
uint8_t data[4] = {0x1A, 0x2B, 0x3C, 0x4D};
USART_PrintHex(data, 4);  // Output: 1A 2B 3C 4D
```

---

### Utility Functions

#### `void delay_ms(volatile uint32_t ms)`
Blocking delay in milliseconds.

**Parameters**:
- `ms`: Milliseconds to delay

**Return**: None

**Calibration**: ~45,000 cycles per ms at 180 MHz

**Example**:
```c
delay_ms(100);  // Wait 100ms
```

---

#### `void delay_us(volatile uint32_t us)`
Blocking delay in microseconds.

**Parameters**:
- `us`: Microseconds to delay

**Return**: None

**Calibration**: ~45 cycles per µs at 180 MHz

**Example**:
```c
delay_us(50);  // Wait 50µs
```

---

## ⚙️ Important Considerations & Quirks

### 1. **Authentication Session Management**

⚠️ **Critical Behavior**:
- Each `RC522_Auth()` call **terminates previous sessions** and starts a new one
- Authentication is **per-block** (must re-authenticate for different blocks)
- The crypto session is stored in RC522 hardware (Status2Reg bit 3)
- Calling `RC522_Transceive()` without authentication will **destroy the session**

**Best Practice**:
```c
// Authenticate for block 4
if(RC522_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
    // Read immediately (session active)
    MIFARE_Read(4, blockData);
    
    // Now must re-authenticate for block 5
    RC522_Auth(PICC_AUTHENT1A, 5, keyA, uid);
    MIFARE_Read(5, blockData);
}

// Always terminate session when done
RC522_StopCrypto1();
```

---

### 2. **Register Read/Write SPI Protocol**

⚠️ **Important**:
- Read address format: `((addr << 1) & 0x7E) | 0x80` (bit 7 = 1 for read)
- Write address format: `(addr << 1) & 0x7E` (bit 7 = 0 for write)
- The SPI response is **delayed by one byte** (read returns previous transfer's data)

**Internal Detail** (usually handled automatically):
```c
// Reading VersionReg returns data in SECOND byte
uint8_t frame[2];
frame[0] = (VersionReg << 1) | 0x80;  // Address with read bit
frame[1] = 0x00;                      // Dummy byte
spi_transfer(frame[0], frame[1]);
// Valid data is in frame[1], not frame[0]
```

---

### 3. **Timing Constraints**

| Operation | Time | Notes |
|-----------|------|-------|
| RC522 Reset | 50ms | Minimum hold time |
| Init delay | 100ms | After release from reset |
| Card poll cycle | ≥300ms | Recommended polling interval |
| Command timeout | ~25ms | 2000 loops at current clock |
| Transceive wait | ~100µs per loop | Use timeout counter |

**Quirk**: The `delay_ms()` function relies on compiler not optimizing it out. Use `volatile` keyword.

---

### 4. **Block Structure & Access Control**

MIFARE Classic 1K card layout:
```
Sector 0:  Blocks 0-3    (Block 0 = UID, Block 3 = Keys & ACL)
Sector 1:  Blocks 4-7    (Blocks 4-6 = Data, Block 7 = Keys & ACL)
...
Sector 15: Blocks 60-63  (Blocks 60-62 = Data, Block 63 = Keys & ACL)
```

⚠️ **Quirks**:
- Block 0 is **manufacturer locked** (UID + manufacturer info)
- Trailer blocks (3, 7, 11, ...) contain:
  - Bytes 0-5: Key A
  - Bytes 6-8: Access control bits
  - Bytes 9-11: Key B
- Default key (new cards): `0xFF FF FF FF FF FF`
- **Each sector can have different keys and access rights**

---

### 5. **CRC Calculation**

The RC522 automatically appends CRC16 to most commands, but `MIFARE_Read()` and `MIFARE_Write()` manually calculate it:

```c
// CRC is added automatically
RC522_CalculateCRC(data, len, &crc_result);
// Result is 2 bytes: [CRC_L, CRC_H]
```

⚠️ **Do not manually add CRC** if the function already does it!

---

### 6. **UART Dual-Channel Architecture**

The system uses **two independent UART channels**:

| Channel | UART | Function | Device |
|---------|------|----------|--------|
| Debug | USART2 | Development/troubleshooting | PuTTY/Terminal |
| IoT | USART1 | Production communication | NodeMCU |

**Quirk**: Both run at 9600 baud but have different clock sources (APB1 vs APB2), which affects BRR register values.

**Protocol** (USART1 to NodeMCU):
```
USART1_SendString("UID:1A2B3C4D\r\n");  // Card detected
USART1_SendString("DATA:...\r\n");       // Read result
USART1_SendString("WRITE:OK\r\n");       // Write status
```

---

### 7. **SPI Clock Constraint**

⚠️ **Critical**:
- RC522 requires **≤5 MHz** SPI clock
- Current config: **2.8 MHz** (90 MHz / 32)
- **Do not change clock prescaler** without testing!

If clock is too fast:
- Register reads return garbage
- CRC calculations fail
- Cards won't be detected

---

### 8. **GPIO Reset Pin Timing**

The RC522 reset sequence is **time-critical**:

```c
// CRITICAL SEQUENCE:
RC522_ResetLow();           // Set PA8 LOW
delay_ms(50);               // MUST hold ≥50ms
RC522_ResetHigh();          // Set PA8 HIGH  
delay_ms(100);              // MUST wait ≥100ms before SPI
```

**Quirk**: If timing is too tight, RC522 may not initialize properly (shows as wrong version).

---

### 9. **NSS/CS Manual Control**

⚠️ **Important**:
- CS is controlled **manually** via PA4 (not hardware SPI)
- **Active LOW**: CS=0 for transmission, CS=1 when idle
- Timing: 2µs delay before/after transmission required

```c
void spi_rw(uint8_t *data, uint8_t count) {
    GPIOA->BSRR = (1 << (4 + 16));  // CS LOW (bit 4+16)
    delay_us(2);
    
    for(uint8_t i = 0; i < count; i++) {
        data[i] = spi_transfer(data[i]);
    }
    
    while(SPI1->SR & SPI_SR_BSY);
    delay_us(2);
    GPIOA->BSRR = (1 << 4);  // CS HIGH
}
```

**Quirk**: Setting BSRR high-order bits clears the pin (reset part of BSRR).

---

### 10. **Interrupt Handling Complexity**

⚠️ **Advanced Topic**:
The `RC522_ToCard()` function is **polling-based**, not interrupt-driven. It waits for:
- `waitIRq` bits to be set in CommIrqReg
- Or command timeout (2000 loops)

**Different commands expect different IRQ flags**:
- `PCD_AUTHENT`: Waits for IdleIRq (bit 4 = 0x10)
- `PCD_Transceive`: Waits for RxIRq (bit 5 = 0x20) or IdleIRq (bit 4 = 0x10)

This is handled internally; you don't need to worry about it.

---

## 🔴 Error Codes

| Code | Name | Meaning | Common Causes |
|------|------|---------|----------------|
| `0` | `MI_OK` | Operation successful | - |
| `1` | `MI_NOTAGERR` | No card detected | Card out of range |
| `2` | `MI_ERR` | General error | Bad auth, collision, timeout |
| `-1` | (custom) | Operation failed | Check ErrorReg for details |

### ErrorReg Bits

| Bit | Flag | Meaning |
|-----|------|---------|
| 0 | ProtocolErr | Protocol violation |
| 1 | - | (reserved) |
| 2 | - | (reserved) |
| 3 | CRCErr | CRC mismatch |
| 4 | CollErr | Collision detected |
| 5 | - | (reserved) |
| 6 | BufferOvfl | FIFO overflow |

---

## 💡 Usage Examples

### Example 1: Basic Card Detection & UID Reading

```c
#include <stm32f446xx.h>
#include "conf.h"
#include "usart.h"
#include "rc522.h"
#include "mifare.h"

int main(void) {
    // Initialize system
    SystemClock_Config();
    confGPIO();
    confUSART();
    confSPI();
    
    USART_SendString("\r\n=== RFID Reader ===\r\n");
    
    // Initialize RC522
    RC522_ResetLow();
    delay_ms(50);
    RC522_ResetHigh();
    delay_ms(100);
    
    uint8_t version = RC522_ReadReg(VersionReg);
    printf("RC522 Version: 0x%02X\r\n", version);
    
    RC522_Init();
    RC522_SetBitMask(TxControlReg, 0x03);
    
    USART_SendString("Ready. Place card...\r\n");
    
    // Main loop
    uint8_t uid[10], uidLen;
    uint8_t atqa[2], atqaLen;
    
    while(1) {
        if(RC522_RequestA(atqa, &atqaLen) == 0) {
            if(RC522_AnticollCL1(uid, &uidLen) == 0) {
                if(RC522_Select(uid) == 0) {
                    USART_SendString("Card UID: ");
                    for(int i = 0; i < uidLen; i++) {
                        printf("%02X ", uid[i]);
                    }
                    USART_SendString("\r\n");
                    
                    delay_ms(1000);
                }
            }
        }
        delay_ms(300);
    }
    
    return 0;
}
```

---

### Example 2: Reading Block Data

```c
uint8_t uid[10], uidLen;
uint8_t blockData[18];
uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Detect and select card
if(RC522_RequestA(atqa, &atqaLen) == 0) {
    if(RC522_AnticollCL1(uid, &uidLen) == 0) {
        if(RC522_Select(uid) == 0) {
            
            // Authenticate for block 4
            if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                
                // Read block 4
                if(MIFARE_Read(4, blockData) == 0) {
                    USART_SendString("Block 4 (Hex): ");
                    USART_PrintHex(blockData, 16);
                    USART_SendString("\r\n");
                    
                    USART_SendString("Block 4 (ASCII): ");
                    for(int i = 0; i < 16; i++) {
                        uint8_t ch = blockData[i];
                        if(ch >= 32 && ch <= 126) {
                            USART_Sendchar(ch);
                        } else {
                            USART_Sendchar('.');
                        }
                    }
                    USART_SendString("\r\n");
                } else {
                    USART_SendString("Read failed\r\n");
                }
            } else {
                USART_SendString("Auth failed\r\n");
            }
            
            RC522_StopCrypto1();
        }
    }
}
```

---

### Example 3: Writing Block Data

```c
uint8_t uid[10], uidLen;
uint8_t writeData[16];
uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Prepare data (null-padded to 16 bytes)
strcpy((char*)writeData, "STUDENT     ");

// Detect and select card
if(RC522_RequestA(atqa, &atqaLen) == 0) {
    if(RC522_AnticollCL1(uid, &uidLen) == 0) {
        if(RC522_Select(uid) == 0) {
            
            // Authenticate for block 4
            if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                
                // Write block 4
                if(MIFARE_Write(4, writeData) == 0) {
                    USART_SendString("Write successful\r\n");
                } else {
                    USART_SendString("Write failed\r\n");
                }
            } else {
                USART_SendString("Auth failed\r\n");
            }
            
            RC522_StopCrypto1();
        }
    }
}
```

---

### Example 4: NodeMCU Communication (Command Processing)

```c
// Main loop - listen for commands from NodeMCU
while(1) {
    uint8_t levelCode = 0;
    
    // Check for incoming command
    if(USART1_Available()) {
        levelCode = USART1_Receivechar();
        
        if(levelCode == '0' || levelCode == '1' || levelCode == '2') {
            // Command received - wait for card
            uint8_t uid[10], uidLen;
            uint8_t blockData[18];
            uint8_t writeData[16];
            uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
            
            if(RC522_RequestA(atqa, &atqaLen) == 0) {
                if(RC522_AnticollCL1(uid, &uidLen) == 0) {
                    if(RC522_Select(uid) == 0) {
                        
                        // Send UID to NodeMCU
                        printf("UID:%02X%02X%02X%02X\r\n", 
                               uid[0], uid[1], uid[2], uid[3]);
                        USART1_SendString((const char*)msg);
                        
                        // Read block 4
                        if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                            if(MIFARE_Read(4, blockData) == 0) {
                                USART1_SendString("DATA:");
                                USART1_SendString((const char*)blockData);
                                USART1_SendString("\r\n");
                            }
                        }
                        
                        // Write block 4 (if command indicates write)
                        if(levelCode == '0') {
                            strcpy((char*)writeData, "ADMIN       ");
                        } else if(levelCode == '1') {
                            strcpy((char*)writeData, "STUDENT     ");
                        } else {
                            strcpy((char*)writeData, "VISITOR     ");
                        }
                        
                        if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                            if(MIFARE_Write(4, writeData) == 0) {
                                USART1_SendString("WRITE:OK\r\n");
                            } else {
                                USART1_SendString("WRITE:FAIL\r\n");
                            }
                        }
                        
                        RC522_StopCrypto1();
                        delay_ms(3000);
                    }
                }
            }
        }
    }
    
    delay_ms(300);
}
```

---

## 🔧 Troubleshooting

### RC522 Not Detected (Wrong Version Register)

**Symptoms**: `VersionReg` reads as 0x00 or garbage value

**Causes**:
1. Reset timing too tight
2. SPI clock too fast
3. CS signal not toggling properly
4. Hardware connection issue

**Solutions**:
```c
// Increase timing
RC522_ResetLow();
delay_ms(100);  // Increase from 50ms
RC522_ResetHigh();
delay_ms(200);  // Increase from 100ms

// Verify SPI clock (should be ~2.8MHz for APB2/32)
// Check CS pin with oscilloscope
```

---

### No Cards Detected (RequestA Returns MI_NOTAGERR)

**Symptoms**: Card placed on reader but `RC522_RequestA()` always returns 1

**Causes**:
1. Antenna not enabled
2. RxGain set too low
3. Card out of range
4. Incorrect polling loop

**Solutions**:
```c
// Ensure TxControl bits are set
RC522_SetBitMask(TxControlReg, 0x03);

// Ensure max RxGain
RC522_WriteReg(RFCfgReg, 0x7F);

// Increase polling interval
while(1) {
    if(RC522_RequestA(atqa, &atqaLen) == 0) {
        // Process...
    }
    delay_ms(500);  // Increase from 300ms
}
```

---

### Authentication Failures

**Symptoms**: `RC522_Auth()` returns -1

**Causes**:
1. Wrong key for card
2. Previous auth session still active
3. Card not properly selected
4. Block access denied by ACL

**Solutions**:
```c
// Always call Select before Auth
RC522_Select(uid);
delay_ms(10);

// Ensure previous session cleared
RC522_StopCrypto1();
delay_ms(10);

// Verify key (try default first)
uint8_t keyDefault[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// If using custom key, ensure it matches card config
```

---

### Read/Write Failures After Auth

**Symptoms**: Auth succeeds but `MIFARE_Read()` or `MIFARE_Write()` fails

**Causes**:
1. Authentication session was destroyed
2. Different block addressed without re-auth
3. Writing to manufacturer-locked block
4. CRC error

**Solutions**:
```c
// Re-authenticate for each block
MIFARE_Auth(..., 4, ...);
MIFARE_Read(4, ...);

// Must re-auth for different block
MIFARE_Auth(..., 5, ...);  // NOT OPTIONAL
MIFARE_Read(5, ...);

// Don't try to write block 0 or trailer blocks
if(blockAddr == 0 || blockAddr % 4 == 3) {
    USART_SendString("Cannot write this block\r\n");
    return;
}
```

---

### UART Garbled Output

**Symptoms**: Debug output shows random characters or corrupted strings

**Causes**:
1. Baud rate mismatch
2. Clock configuration wrong
3. BRR register incorrect

**Solutions**:
```c
// Verify BRR calculation (APB1/Baud = BRR)
// USART2: 45MHz / 9600 = 4687.5 ≈ 0x1250 (4688)
// USART1: 90MHz / 9600 = 9375 = 0x249F

// Check conf.c for correct values:
USART2->BRR = 0x1250;  // Should be this
USART1->BRR = 0x249F;  // Should be this
```

---

### SPI Communication Errors

**Symptoms**: `RC522_ReadReg()` returns garbage, commands time out

**Causes**:
1. SPI clock too fast
2. Mode not set to 0 (CPOL=0, CPHA=0)
3. MSB first not configured
4. Inadequate CS timing

**Solutions**:
```c
// Verify SPI configuration in conf.c
SPI1->CR1 |= SPI_CR1_MSTR;           // Master mode
SPI1->CR1 &= ~SPI_CR1_CPOL;          // CPOL = 0
SPI1->CR1 &= ~SPI_CR1_CPHA;          // CPHA = 0
SPI1->CR1 &= ~SPI_CR1_LSBFIRST;      // MSB first
SPI1->CR1 |= (4 << 3);               // BR = 100 (divide by 32)

// Verify CS timing
delay_us(5);  // Increase CS hold time if needed
```

---

## 📝 Development Notes

### File Organization

```
Driver/
├── main.c           # Entry point, main loop
├── conf.c/h         # Hardware configuration
├── rc522.c/h        # RC522 driver core
├── mifare.c/h       # MIFARE helper functions
├── usart.c/h        # UART communication
└── Objects/         # Build artifacts
```

### Configuration Summary

**System**: STM32F446RETx @ 180 MHz
**Peripherals**: SPI1 (2.8 MHz), USART1 & USART2 (9600 baud)
**Pin Usage**: PA2-PA10, PC13

### Future Enhancements

- [ ] Interrupt-driven UART (currently polling)
- [ ] Multi-block transactions
- [ ] Sector-level key management
- [ ] MIFARE Plus support
- [ ] Data encryption in blocks

---

## 📞 Support

For issues or questions:
1. Check the **Troubleshooting** section above
2. Review the **Important Considerations & Quirks** section
3. Verify **Hardware Configuration** matches your setup
4. Check debug output via USART2 (PuTTY @ 9600 baud)

---

---

# 🔌 NodeMCU (ESP8266) Arduino Implementation

Complete web-based interface for the RFID system. The NodeMCU acts as a bridge between the STM32 RFID reader and a user-friendly web dashboard.

---

## 📋 NodeMCU System Overview

### Architecture
```
┌─────────────────┐          ┌──────────────────────┐          ┌────────────────┐
│  STM32F446      │          │  NodeMCU (ESP8266)   │          │  Web Browser   │
│  RC522 Reader   │◄────────►│  Web Server          │◄────────►│  Dashboard     │
│                 │  UART1   │  WiFi                │  HTTP    │  (192.168.x.x) │
└─────────────────┘          └──────────────────────┘          └────────────────┘
```

### Features
- **Real-time card detection** and status display
- **Web-based control panel** (no mobile app needed)
- **Write level to cards** (ADMIN, PROFESOR, ESTUDIANTE, VISITANTE)
- **Access history tracking** (last 10 operations)
- **Responsive design** with modern UI
- **Live status updates** via JavaScript polling

---

## 🔌 Hardware Connections

### Serial Communication (UART)

| STM32 Pin | NodeMCU Pin | Signal | Notes |
|-----------|------------|--------|-------|
| PA9 (USART1 TX) | GPIO12 (D6) | STM32→NodeMCU | 3.3V compatible |
| PA10 (USART1 RX) | GPIO14 (D5) | NodeMCU→STM32 | 3.3V compatible |
| GND | GND | Ground | **Must connect** |
| 3.3V | 3.3V | Power | Optional (NodeMCU has own USB power) |

⚠️ **Important**: Both devices use 3.3V logic levels (compatible). Baud rate: **9600 baud**

### Pin Mapping (NodeMCU)

| GPIO | D-Pin | Function | Notes |
|------|-------|----------|-------|
| GPIO12 | D6 | UART RX (from STM32) | SoftwareSerial RX |
| GPIO14 | D5 | UART TX (to STM32) | SoftwareSerial TX |

---

## 💾 Installation & Setup

### Prerequisites
- Arduino IDE with ESP8266 board support
- NodeMCU v3 (or compatible ESP8266 board)
- NUCLEOPY_V3_COMPATIBLE.ino sketch

### Steps

1. **Install ESP8266 Board in Arduino IDE**:
   - Go to Preferences → Additional Boards Manager URLs
   - Add: `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
   - Board Manager → Search "esp8266" → Install

2. **Select Board Configuration**:
   - Board: "NodeMCU 1.0 (ESP-12E Module)"
   - Builtin LED: "GPIO16"
   - Upload Speed: "115200"
   - CPU Frequency: "80 MHz"
   - Flash Size: "4M (3M SPIFFS)"

3. **Configure WiFi Credentials**:
   ```cpp
   // Line 43-44 in NUCLEOPY_V3_COMPATIBLE.ino
   const char* ssid = "YOUR_SSID";
   const char* password = "YOUR_PASSWORD";
   ```

4. **Upload Sketch**:
   - Connect NodeMCU via USB
   - Select correct COM port
   - Arduino IDE → Upload

5. **Open Serial Monitor** (115200 baud):
   ```
   =================================
     NodeMCU RC522 RFID Web Server
     V3 Compatible with STM32
   =================================
   Conectando a WiFi.
   ✓ WiFi conectado!
   ✓ IP Address: http://192.168.x.x
   ✓ Servidor web iniciado
   =================================
   ```

6. **Access Web Dashboard**:
   - Open browser
   - Go to: `http://<NodeMCU_IP_Address>`
   - Example: `http://192.168.1.100`

---

## 📡 Communication Protocol

### Messages from STM32 → NodeMCU

| Message | Format | Example | Meaning |
|---------|--------|---------|---------|
| Card Detected | `UID:AABBCCDD\r\n` | `UID:1A2B3C4D\r\n` | Card detected with UID |
| Block Data | `DATA:AABBCCDD...FF\r\n` | `DATA:535455445...` | 16 bytes = 32 hex chars |
| Write Success | `WRITE:OK\r\n` | - | Block write completed |
| Write Failed | `WRITE:FAIL\r\n` | - | Write operation failed |
| Read Success | `READ:OK\r\n` | - | Block read completed |
| Read Failed | `READ:FAIL\r\n` | - | Read operation failed |
| Auth Failed | `AUTH:FAIL\r\n` | - | Authentication failed |
| Card Removed | `CARD:REMOVED\r\n` | - | Card taken away |

### Messages from NodeMCU → STM32

| Message | Format | Meaning | Notes |
|---------|--------|---------|-------|
| Write Command | Single Byte | Command code | `'0'`=ADMIN, `'1'`=PROFESOR, `'2'`=ESTUDIANTE/VISITANTE |

**Example Communication**:
```
STM32 → NodeMCU: UID:1A2B3C4D\r\n
STM32 → NodeMCU: DATA:535455445455455455455455455455\r\n

[User clicks "Write" button on web dashboard]

NodeMCU → STM32: 0        (write ADMIN level)

STM32 → NodeMCU: WRITE:OK\r\n
```

---

## 🎨 Web Dashboard Features

### Homepage (`/`)

#### Status Section
- **Current Card ID**: Last detected RFID card
- **Operation Status**: DETECTED, WRITTEN, READ_OK, AUTH_FAILED, etc.
- **Block Data**: Hex and ASCII representation of block 4
- **Time Since Detection**: Elapsed time since last card

#### Write Card Section
- **Card ID Field**: Auto-populated from STM32
- **Level Dropdown**: Choose access level
  - ADMIN (code `0`)
  - PROFESOR (code `1`)
  - ESTUDIANTE (code `2`)
  - VISITANTE (code `2`)
- **Write Button**: Sends command to STM32

#### History Section
- **Last 10 Operations**: Table with Card ID, Status, Level, Name, Timestamp

### API Endpoints

#### `GET /status` (JSON)
Returns current system status.

**Response**:
```json
{
  "lastCard": "1A2B3C4D",
  "status": "DETECTED",
  "timeSince": "5 segundos",
  "blockData": "535455445455455455455455455455"
}
```

**Polled every 2 seconds** by JavaScript.

---

#### `GET /history` (JSON)
Returns access history (last 10 records).

**Response**:
```json
{
  "history": [
    {
      "cardId": "1A2B3C4D",
      "status": "WRITTEN",
      "level": "ESTUDIANTE",
      "name": "",
      "timestamp": "1234s"
    }
  ]
}
```

**Polled every 3 seconds** by JavaScript.

---

#### `GET /write?cardId=AABBCCDD&level=ADMIN`
Sends write command to STM32.

**Parameters**:
- `cardId`: Card ID (8 hex chars)
- `level`: Access level (ADMIN, PROFESOR, ESTUDIANTE, VISITANTE)

**Response**:
```
✓ Comando enviado: escribiendo nivel ADMIN en tarjeta AABBCCDD. Por favor, acerca la tarjeta al lector.
```

**Side Effects**: 
- Sends single byte to STM32: `'0'`, `'1'`, or `'2'`
- Changes `currentState` to `STATE_WRITING`

---

## 📊 Global Variables

```cpp
String lastCardId;              // Last detected card UID
String lastAccessStatus;        // Current operation status
String lastAccessLevel;         // Access level (unused in current version)
String lastAccessName;          // Name (unused in current version)
String lastBlockData;           // Hex data from block 4
unsigned long lastCardTime;     // Timestamp of last card detection

OperationState currentState;    // STATE_IDLE, STATE_READING, STATE_WRITING, etc.

struct AccessLog {
    String cardId;              // Card UID
    String status;              // Operation status
    String level;               // Access level
    String name;                // Name
    String timestamp;           // Time since detection
};
AccessLog accessHistory[10];    // Circular buffer (last 10 operations)
int historyIndex;               // Current index in circular buffer
int historyCount;               // Number of valid entries (0-10)
```

---

## 🔄 Main Event Loop Flow

```
┌─────────────────────────┐
│   setup()               │
│ - Init Serial (115200)  │
│ - Init SoftwareSerial   │
│   (9600 to STM32)       │
│ - Connect WiFi          │
│ - Start Web Server      │
└────────────┬────────────┘
             │
             ▼
    ┌─────────────────┐
    │   loop()        │
    ├─────────────────┤
    │ 1. Handle HTTP  │
    │    requests     │
    │    from web UI  │
    │                 │
    │ 2. Read UART    │
    │    from STM32   │
    │    - Parse msg  │
    │    - Update     │
    │      globals    │
    │                 │
    │ (repeat)        │
    └─────────────────┘
```

---

## 📚 Function Documentation

### Initialization

#### `void setup()`
Initializes NodeMCU system, WiFi, and web server.

**Operations**:
1. Serial output (115200 baud) for debugging
2. SoftwareSerial init (9600 baud to STM32)
3. WiFi connection
4. Web server route registration
5. Server startup

**Example Output**:
```
Conectando a WiFi.
✓ WiFi conectado!
✓ IP Address: http://192.168.1.100
✓ Servidor web iniciado
```

---

### UART Message Handlers

#### `void handleUID(String data)`
Processes `UID:AABBCCDD` message from STM32.

**Parameters**:
- `data`: Full message including "UID:" prefix

**Side Effects**:
- Updates `lastCardId`
- Resets `lastAccessStatus` and `lastBlockData`
- Updates `lastCardTime`
- Adds entry to history

**Example**:
```cpp
// Message: "UID:1A2B3C4D"
handleUID("UID:1A2B3C4D");
// Result: lastCardId = "1A2B3C4D"
```

---

#### `void handleBlockData(String data)`
Processes `DATA:AABBCCDD...FF` message from STM32.

**Parameters**:
- `data`: Full message with 32 hex characters

**Side Effects**:
- Stores hex data in `lastBlockData`
- Data is displayed in web UI in both hex and ASCII

**Example**:
```cpp
handleBlockData("DATA:535455445455455455455455455455");
// Hex: 53 54 55 44 45 4E 54... 
// ASCII: "STUDENT..."
```

---

#### `void handleWriteResult(String data)`
Processes `WRITE:OK` or `WRITE:FAIL` message.

**Parameters**:
- `data`: Either "WRITE:OK" or "WRITE:FAIL"

**Side Effects**:
- Updates `lastAccessStatus`
- Adds entry to history
- Sets `currentState = STATE_IDLE`

---

#### `void handleReadResult(String data)`
Processes `READ:OK` or `READ:FAIL` message.

**Parameters**:
- `data`: Either "READ:OK" or "READ:FAIL"

**Side Effects**:
- Updates `lastAccessStatus`
- Sets `currentState = STATE_IDLE`

---

#### `void handleAuthResult(String data)`
Processes `AUTH:FAIL` message (authentication failure).

**Parameters**:
- `data`: "AUTH:FAIL"

**Side Effects**:
- Updates status to "AUTH_FAILED"
- Adds entry to history
- Sets `currentState = STATE_IDLE`

---

#### `void handleCardRemoved()`
Processes `CARD:REMOVED` message.

**Side Effects**:
- Clears `lastCardId`, `lastAccessStatus`, `lastBlockData`
- Sets `currentState = STATE_IDLE`

---

#### `void addToHistory(String cardId, String status, String level, String name)`
Adds entry to circular history buffer.

**Parameters**:
- `cardId`: Card UID
- `status`: Operation status
- `level`: Access level
- `name`: User name (unused in current version)

**Side Effects**:
- Increments `historyIndex` (wraps around at 10)
- Updates `historyCount` (capped at 10)

**Example**:
```cpp
addToHistory("1A2B3C4D", "WRITTEN", "ESTUDIANTE", "");
```

---

### Web Server Handlers

#### `void handleRoot()`
Serves the main HTML dashboard.

**Route**: `GET /`

**Returns**: HTML page with embedded CSS and JavaScript

**Features**:
- Real-time status display
- Write interface
- Operation history table
- Auto-refresh every 2-3 seconds

---

#### `void handleStatus()`
Returns JSON with current system status.

**Route**: `GET /status`

**Returns**:
```json
{
  "lastCard": "1A2B3C4D",
  "status": "WRITTEN",
  "timeSince": "45 segundos",
  "blockData": "535455445455455455455455455455"
}
```

**Called By**: JavaScript `refreshStatus()` every 2 seconds

---

#### `void handleHistory()`
Returns JSON with access history.

**Route**: `GET /history`

**Returns**: Array of last 10 operations

**Called By**: JavaScript `refreshHistory()` every 3 seconds

---

#### `void handleWrite()`
Processes write command from web UI.

**Route**: `GET /write?cardId=AABBCCDD&level=ADMIN`

**Parameters**:
- `cardId`: Card ID (8 hex characters)
- `level`: Access level string

**Processing**:
1. Validates parameters
2. Converts level to single-byte code:
   - "ADMIN" → `'0'`
   - "PROFESOR" → `'1'`
   - "ESTUDIANTE" or "VISITANTE" → `'2'`
3. Sends byte to STM32 via UART
4. Changes state to `STATE_WRITING`
5. Returns confirmation message

**Example**:
```
URL: /write?cardId=1A2B3C4D&level=ESTUDIANTE
→ Sends: '2' to STM32
```

---

## 🌐 Web UI JavaScript Functions

### `refreshStatus()`
Fetches current status from `/status` endpoint and updates HTML.

**Frequency**: Every 2 seconds

**Updates**:
- Card ID field
- Status display box (with color coding)
- Block data (hex and ASCII)
- Time elapsed

---

### `refreshHistory()`
Fetches history from `/history` endpoint and renders table.

**Frequency**: Every 3 seconds

**Renders**: Table with last 10 operations

---

### `writeCard()`
Sends write command to STM32 via `/write` endpoint.

**Validation**:
- Card ID must be 8 characters

**Actions**:
1. Gets Card ID and Level from form
2. Calls `/write?cardId=...&level=...`
3. Shows success/error message

---

### `showMessage(msg, type)`
Displays temporary notification in web UI.

**Parameters**:
- `msg`: Message text
- `type`: "success" or "error"

**Duration**: Auto-hides after 5 seconds

---

## ⚙️ Configuration & Customization

### WiFi Credentials

```cpp
// Line 43-44 of NUCLEOPY_V3_COMPATIBLE.ino
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";
```

---

### Web Server Port

```cpp
// Line 47
ESP8266WebServer server(80);  // Default HTTP port
```

Change to 8080 or other port if needed:
```cpp
ESP8266WebServer server(8080);
```

Then access: `http://192.168.x.x:8080`

---

### UART Pins

```cpp
// Line 46
SoftwareSerial stm32Serial(12, 14);  // RX=GPIO12(D6), TX=GPIO14(D5)
```

To use different pins:
```cpp
SoftwareSerial stm32Serial(D7, D8);  // Pins D7 and D8
```

---

### Baud Rate

```cpp
stm32Serial.begin(9600);  // Current rate
```

⚠️ **Critical**: Must match STM32 (9600)

---

### History Buffer Size

```cpp
AccessLog accessHistory[10];  // Change 10 to larger number
int historyCount = 0;         // Max entries
```

To track last 50 operations:
```cpp
AccessLog accessHistory[50];
```

Then update history loop and array access.

---

## 🔴 Troubleshooting

### NodeMCU Won't Connect to WiFi

**Symptoms**: Shows "✗ No se pudo conectar al WiFi"

**Causes**:
1. Wrong SSID/password
2. WiFi network not available
3. NodeMCU too far from router

**Solutions**:
```cpp
// Verify credentials match exactly (case-sensitive)
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Increase connection timeout
int attempts = 0;
while (WiFi.status() != WL_CONNECTED && attempts < 60) {  // 30s → 60s
    delay(500);
    Serial.print(".");
    attempts++;
}
```

---

### UART Communication Not Working

**Symptoms**: Serial monitor shows no messages from STM32

**Causes**:
1. Wrong pins configured
2. Baud rate mismatch
3. Hardware connection loose
4. Crossed TX/RX

**Solutions**:
```cpp
// Verify pins (D6=GPIO12, D5=GPIO14)
SoftwareSerial stm32Serial(12, 14);

// Verify baud rate
stm32Serial.begin(9600);  // STM32 sends at 9600

// Test with serial monitor on Arduino IDE:
// Serial.println("Listening on pins 12, 14 at 9600 baud");

// Add debug output in loop()
if (stm32Serial.available()) {
    String data = stm32Serial.readStringUntil('\n');
    Serial.println("From STM32: " + data);  // Debug output
}
```

---

### Web UI Not Updating

**Symptoms**: Status and history don't refresh

**Causes**:
1. JavaScript polling disabled
2. Browser cache issue
3. Server endpoints not responding

**Solutions**:
```cpp
// Hard refresh browser (Ctrl+Shift+R or Cmd+Shift+R)

// Check console for errors (F12 → Console tab)

// Verify endpoints work:
// - http://192.168.x.x/status
// - http://192.168.x.x/history

// Increase polling intervals if overloading:
setInterval(refreshStatus, 3000);   // 2s → 3s
setInterval(refreshHistory, 5000);  // 3s → 5s
```

---

### Write Command Not Sent to STM32

**Symptoms**: Click "Write" but STM32 doesn't receive command

**Causes**:
1. Card ID validation failing (not 8 characters)
2. UART not initialized
3. Previous command still processing

**Solutions**:
```cpp
// Check web console (F12) for error messages

// Ensure Card ID is populated (auto-filled by UID message)
// If empty, place card near reader first

// Check STM32 serial output:
// [RX: 0x30='0'] means write ADMIN command received

// Add debug in handleWrite():
Serial.println("Card ID: " + cardId);
Serial.println("Level: " + level);
Serial.println("Level code: " + String(levelCode));
```

---

### High RAM Usage / Frequent Resets

**Symptoms**: NodeMCU resets randomly

**Causes**:
1. String operations causing memory fragmentation
2. History buffer too large
3. Webpage too large

**Solutions**:
```cpp
// Use const char* instead of String where possible
const char* msg = "Status OK";

// Reduce history size
AccessLog accessHistory[5];  // Instead of 10

// Enable debug output
Serial.setDebugOutput(true);
```

---

## 📈 Performance Notes

### Memory Usage
- **Flash**: ~350KB (sketch + SPIFFS)
- **RAM**: ~40KB typical (during operation)
- **History Buffer**: 10 entries × ~200 bytes = 2KB

### Network Performance
- **Poll Frequency**: 2-3 second intervals
- **Response Time**: <100ms typical
- **Bandwidth**: ~5KB per poll cycle

### Limitations
- Max 4 simultaneous connections (ESP8266 default)
- Single-core processor (WiFi and app share CPU)
- SPIFFS not used (no file storage)

---

## 🚀 Advanced Topics

### Custom Access Levels

To add more levels (beyond ADMIN/PROFESOR/ESTUDIANTE/VISITANTE):

1. **Modify handleWrite()** in Arduino:
```cpp
char levelCode;
if (level == "ADMIN") {
    levelCode = '0';
} else if (level == "PROFESOR") {
    levelCode = '1';
} else if (level == "ESTUDIANTE") {
    levelCode = '2';
} else if (level == "GUEST") {        // NEW
    levelCode = '3';
} else {
    levelCode = '2';  // Default
}
```

2. **Modify STM32 code** to handle new codes (1-9)

3. **Update web form** to show new options

---

### Adding Data Logging

To store history to SPIFFS (file storage):

```cpp
#include <FS.h>

void saveToFile(String entry) {
    File f = SPIFFS.open("/history.txt", "a");
    if(f) {
        f.println(entry);
        f.close();
    }
}
```

---

### HTTPS Support

To enable encrypted connection:

```cpp
#include <ESP8266WebServerSecure.h>

// Generate certificate (advanced topic)
// Use certificate in code:
BearSSL::ServerSockets server(443);
```

⚠️ **Note**: Requires self-signed certificate generation

---

**Last Updated**: December 2025  
**Hardware**: STM32F446RETx with RC522 RFID Module & NodeMCU ESP8266  
**Status**: Production-ready with comprehensive documentation
