# STM32F446 Driver RFID - Sistema MIFARE RC522

Un driver completo de sistemas embebidos para lectura y escritura de tarjetas RFID usando el módulo **RC522** con tarjetas **MIFARE Classic** en un microcontrolador STM32F446. Este sistema se comunica con NodeMCU mediante USART1 y genera información de depuración mediante USART2.

---

## 📋 Tabla de Contenidos

1. [Descripción General del Sistema](#descripción-general-del-sistema)
2. [Configuración de Hardware](#configuración-de-hardware)
3. [Guía de Inicialización](#guía-de-inicialización)
4. [Documentación de la API](#documentación-de-la-api)
5. [Consideraciones Importantes y Características Raras](#consideraciones-importantes-y-características-raras)
6. [Códigos de Error](#códigos-de-error)
7. [Ejemplos de Uso](#ejemplos-de-uso)
8. [Solución de Problemas](#solución-de-problemas)

---

## 🎯 Descripción General del Sistema

### Componentes
- **STM32F446RETx**: Microcontrolador ARM Cortex-M4 a 180 MHz
- **RC522**: Módulo lector/escritor RFID (interfaz SPI)
- **Tarjetas MIFARE Classic**: Tarjetas NFC con almacenamiento de 1KB
- **NodeMCU**: Controlador habilitado para WiFi para integración IoT
- **PuTTY/Monitor Serie**: Terminal de depuración (9600 baudios)

### Arquitectura
```
┌─────────────────────────────────────────────────────────┐
│                  STM32F446RETx (180MHz)                 │
│                                                         │
│  SPI1            USART2              USART1             │
│   │               │                    │                │
│   └─ RC522       └─ PuTTY (9600)      └─ NodeMCU       │
│      (2.8MHz)      (Depuración)         (9600)         │
└─────────────────────────────────────────────────────────┘
```

### Funcionalidad
- **Leer bloques MIFARE** (16 bytes por bloque)
- **Escribir bloques MIFARE** con autenticación
- **Detección de tarjetas** usando REQA/ANTICOLL
- **Extracción de UID** (4-7 bytes)
- **Comunicación dual UART** para depuración e IoT

---

## 🔌 Configuración de Hardware

### Mapeo de Pines

| Pin | Función | Notas |
|-----|---------|-------|
| PA2 | USART2 TX | Salida de depuración (PuTTY) |
| PA3 | USART2 RX | Entrada de depuración |
| PA4 | SPI1 NSS (CS) | Control manual de CS (activo BAJO) |
| PA5 | SPI1 SCK | Línea de reloj |
| PA6 | SPI1 MISO | Datos entrantes |
| PA7 | SPI1 MOSI | Datos salientes |
| PA8 | RC522 RST | Pin de reinicio (activo ALTO) |
| PA9 | USART1 TX | Comunicación con NodeMCU |
| PA10 | USART1 RX | Comunicación con NodeMCU |
| PC13 | LED | Indicador de estado |

### Configuración del Reloj

- **Reloj del Sistema**: 180 MHz (PLL desde HSE de 8MHz)
- **APB1 (USART2)**: 45 MHz
- **APB2 (USART1, SPI1)**: 90 MHz
- **Reloj SPI1**: 90 MHz / 32 = **2.8 MHz** (requisito RC522)

### Configuración UART

| UART | Velocidad en Baudios | Reloj | Dispositivo |
|------|---------------------|-------|-----------|
| USART2 | 9600 | 45 MHz | Depuración/PuTTY |
| USART1 | 9600 | 90 MHz | NodeMCU |

---

## 🚀 Guía de Inicialización

### Paso 1: Inicialización del Sistema

```c
int main(void) {
    // Configurar reloj del sistema y periféricos
    SystemClock_Config();
    confGPIO();
    confUSART();
    confSPI();
    
    // Enviar mensaje de depuración
    USART_SendString("Sistema inicializado\r\n");
    
    // Continuar con inicialización de RC522...
}
```

### Paso 2: Inicialización de RC522

```c
// 1. Mantener RC522 en estado de reinicio
RC522_ResetLow();
delay_ms(50);

// 2. Liberar del reinicio
RC522_ResetHigh();
delay_ms(100);

// 3. Leer y verificar registro de versión
uint8_t version = RC522_ReadReg(VersionReg);
printf("Versión RC522: 0x%02X\r\n", version);
// Esperado: 0x92 (versión) o similar para RC522/RC524

// 4. Inicializar RC522
RC522_Init();

// 5. Habilitar transmisor
RC522_SetBitMask(TxControlReg, 0x03);

USART_SendString("RC522 Listo\r\n");
```

### Paso 3: Bucle de Detección de Tarjetas

```c
uint8_t uid[10];
uint8_t uidLen;
uint8_t atqa[2];
uint8_t atqaLen;

while(1) {
    // RequestA envía el comando REQA
    if(RC522_RequestA(atqa, &atqaLen) == 0) {
        
        // Bucle de anticolisión
        if(RC522_AnticollCL1(uid, &uidLen) == 0) {
            
            // Seleccionar tarjeta
            if(RC522_Select(uid) == 0) {
                // ¡Tarjeta detectada! UID está en array uid[]
                printf("UID de Tarjeta: ");
                for(int i = 0; i < 4; i++) {
                    printf("%02X ", uid[i]);
                }
                printf("\r\n");
                
                // Continuar con operaciones de lectura/escritura...
            }
        }
    }
    delay_ms(300);  // Esperar antes de siguiente sondeo
}
```

---

## 📚 Documentación de la API

### Funciones Principales de RC522

#### `void RC522_Init(void)`
Inicializa el módulo RC522.

**Parámetros**: Ninguno

**Retorna**: Ninguno

**Efectos Secundarios**:
- Reinicio suave de RC522
- Configura temporizador, CRC, configuración de ganancia
- Establece sensibilidad máxima (RxGain = 0x7F)

**Ejemplo**:
```c
RC522_Init();
```

---

#### `int RC522_RequestA(uint8_t *atqa, uint8_t *atqaLen)`
Envía comando REQA para detectar tarjetas.

**Parámetros**:
- `atqa`: Puntero a búfer para respuesta ATQA (2 bytes)
- `atqaLen`: Puntero para almacenar longitud ATQA

**Retorna**:
- `MI_OK (0)`: Tarjeta detectada
- `MI_NOTAGERR (1)`: Ninguna etiqueta detectada
- `MI_ERR (2)`: Error ocurrido

**Efectos Secundarios**: Ninguno

**Ejemplo**:
```c
uint8_t atqa[2], atqaLen;
if(RC522_RequestA(atqa, &atqaLen) == MI_OK) {
    printf("¡Tarjeta detectada! ATQA: %02X %02X\r\n", atqa[0], atqa[1]);
}
```

---

#### `int RC522_AnticollCL1(uint8_t *uid, uint8_t *uidLen)`
Bucle anticolisión para nivel de cascada CL1. Extrae UID de la tarjeta.

**Parámetros**:
- `uid`: Puntero a búfer de 10 bytes para UID
- `uidLen`: Puntero para almacenar longitud de UID (típicamente 4 o 7)

**Retorna**:
- `MI_OK (0)`: UID obtenido exitosamente
- `MI_ERR (2)`: Error durante anticolisión

**Efectos Secundarios**: Ninguno (operación de solo lectura)

**Importante**: 
- Debe llamarse después de `RC522_RequestA()`
- Longitud de UID varía: típicamente 4 bytes para tarjetas estándar

**Ejemplo**:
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
Envía comando SELECT para elegir una tarjeta específica.

**Parámetros**:
- `uid`: Puntero a búfer de UID (extraído de anticolisión)

**Retorna**:
- `MI_OK (0)`: Tarjeta seleccionada exitosamente
- `MI_ERR (2)`: Selección falló

**Efectos Secundarios**: 
- Prepara tarjeta para autenticación
- No se puede leer/escribir hasta que esto se llame

**Ejemplo**:
```c
if(RC522_Select(uid) == MI_OK) {
    printf("Tarjeta seleccionada\r\n");
}
```

---

#### `int RC522_Auth(uint8_t authMode, uint8_t blockAddr, uint8_t *key, uint8_t *uid)`
Autentica acceso a un bloque específico en la tarjeta.

**Parámetros**:
- `authMode`: Tipo de autenticación
  - `PICC_AUTHENT1A (0x60)`: Autenticación con Clave A
  - `PICC_AUTHENT1B (0x61)`: Autenticación con Clave B
- `blockAddr`: Número de bloque (0-63 para tarjeta de 1KB)
- `key`: Puntero a clave de 6 bytes
- `uid`: Puntero a UID de 4 bytes (últimos 4 bytes solamente)

**Retorna**:
- `MI_OK (0)`: Autenticación exitosa
- `-1`: Autenticación falló

**Efectos Secundarios**:
- ⚠️ **CRÍTICO**: Destruye cualquier sesión de autenticación anterior
- Debe llamarse antes de cada lectura/escritura
- Crea sesión de crypto (verificado por bit 3 de Status2Reg)

**Características Raras Importantes**:
- Clave predeterminada para tarjetas nuevas: `{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}`
- La autenticación es por bloque (diferentes bloques pueden tener diferentes claves)
- **Bloques 0 y bloques finales están bloqueados por fabricante**
- Llamar a `RC522_Transceive()` sin autenticación borará la sesión

**Ejemplo**:
```c
uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == MI_OK) {
    printf("Bloque 4 autenticado\r\n");
}
```

---

#### `int MIFARE_Read(uint8_t blockAddr, uint8_t *recvData)`
Lee un bloque de 16 bytes de una tarjeta MIFARE.

**Parámetros**:
- `blockAddr`: Número de bloque a leer (0-63)
- `recvData`: Puntero a búfer de 18 bytes (retorna 16 bytes de datos + estado)

**Retorna**:
- `0`: Lectura exitosa (datos en `recvData[0..15]`)
- `-1`: Lectura falló

**Efectos Secundarios**: 
- Requiere llamada anterior a `RC522_Auth()`
- Sesión de crypto debe estar activa

**Notas Importantes**:
- Bloque 0 (bloque fabricante) es legible pero contiene UID
- Bloques 3, 7, 11, ... 63 son bloques finales (control de acceso, claves)
- Bloques de datos: 1-2, 4-6, 8-10, ... (cada uno de 16 bytes)

**Ejemplo**:
```c
uint8_t blockData[18];
if(MIFARE_Read(4, blockData) == 0) {
    printf("Datos del Bloque 4 (hex): ");
    for(int i = 0; i < 16; i++) {
        printf("%02X ", blockData[i]);
    }
    printf("\r\n");
}
```

---

#### `int MIFARE_Write(uint8_t blockAddr, uint8_t *writeData)`
Escribe un bloque de 16 bytes en una tarjeta MIFARE.

**Parámetros**:
- `blockAddr`: Número de bloque a escribir (0-63)
- `writeData`: Puntero a búfer de 16 bytes con datos a escribir

**Retorna**:
- `0`: Escritura exitosa
- `-1`: Escritura falló

**Efectos Secundarios**:
- Modifica datos de tarjeta (irreversible a menos que se sobrescriba)
- Requiere llamada anterior a `RC522_Auth()`
- Sesión de crypto debe estar activa

**Advertencias Importantes**:
- ⚠️ **No se puede escribir en bloque 0** (bloqueado por fabricante)
- ⚠️ **No se puede escribir en bloques finales** (3, 7, 11, ...) sin procedimientos especiales
- Cada escritura es un proceso de 2 pasos: enviar comando, luego enviar datos
- CRC se calcula automáticamente y se añade

**Ejemplo**:
```c
uint8_t writeData[16] = "ESTUDIANTE  ";  // Rellenado a nulo hasta 16 bytes
if(MIFARE_Write(4, writeData) == 0) {
    printf("Escritura exitosa\r\n");
}
```

---

#### `void RC522_StopCrypto1(void)`
Termina la sesión de autenticación actual.

**Parámetros**: Ninguno

**Retorna**: Ninguno

**Efectos Secundarios**:
- Borra bandera MFCrypto1On (bit 3 de Status2Reg)
- Permite nueva autenticación con bloque/clave diferente

**Importante**:
- Debe llamarse entre autenticaciones consecutivas
- Borrarlo cuando no está en modo crypto es seguro (idempotente)

**Ejemplo**:
```c
RC522_StopCrypto1();  // Terminar sesión
```

---

### Funciones de Registro de Bajo Nivel

#### `void RC522_WriteReg(uint8_t addr, uint8_t val)`
Escribe un solo byte en un registro RC522.

**Parámetros**:
- `addr`: Dirección de registro (0x01-0x37)
- `val`: Valor a escribir

**Retorna**: Ninguno

**Ejemplo**:
```c
RC522_WriteReg(TxControlReg, 0x03);  // Habilitar TX1, TX2
```

---

#### `uint8_t RC522_ReadReg(uint8_t addr)`
Lee un solo byte de un registro RC522.

**Parámetros**:
- `addr`: Dirección de registro

**Retorna**: Valor del registro

**Ejemplo**:
```c
uint8_t version = RC522_ReadReg(VersionReg);
printf("Versión: 0x%02X\r\n", version);
```

---

#### `void RC522_SetBitMask(uint8_t reg, uint8_t mask)`
Establece bits especificados en un registro (operación OR).

**Parámetros**:
- `reg`: Dirección de registro
- `mask`: Bits a establecer (1 = establecer, 0 = sin cambio)

**Retorna**: Ninguno

**Ejemplo**:
```c
RC522_SetBitMask(TxControlReg, 0x03);  // Establecer bits 0 y 1
```

---

#### `void RC522_ClearBitMask(uint8_t reg, uint8_t mask)`
Borra bits especificados en un registro (operación AND NOT).

**Parámetros**:
- `reg`: Dirección de registro
- `mask`: Bits a borrar (1 = borrar, 0 = sin cambio)

**Retorna**: Ninguno

**Ejemplo**:
```c
RC522_ClearBitMask(BitFramingReg, 0x80);  // Borrar bit StartSend
```

---

### Funciones UART

#### `void USART_SendString(const char *str)`
Envía una cadena terminada en nulo por USART2 (depuración).

**Parámetros**:
- `str`: Puntero a cadena

**Retorna**: Ninguno

**Velocidad en Baudios**: 9600

**Ejemplo**:
```c
USART_SendString("Hola, PuTTY!\r\n");
```

---

#### `void USART1_SendString(const char *str)`
Envía una cadena terminada en nulo por USART1 (NodeMCU).

**Parámetros**:
- `str`: Puntero a cadena

**Retorna**: Ninguno

**Velocidad en Baudios**: 9600

**Ejemplo**:
```c
USART1_SendString("UID:1A2B3C4D\r\n");
```

---

#### `void USART_PrintHex(uint8_t *buffer, uint8_t len)`
Imprime datos hex por USART2 en formato: `XX XX XX ...`

**Parámetros**:
- `buffer`: Puntero a búfer de datos
- `len`: Número de bytes a imprimir

**Retorna**: Ninguno

**Ejemplo**:
```c
uint8_t data[4] = {0x1A, 0x2B, 0x3C, 0x4D};
USART_PrintHex(data, 4);  // Salida: 1A 2B 3C 4D
```

---

### Funciones de Utilidad

#### `void delay_ms(volatile uint32_t ms)`
Retardo bloqueante en milisegundos.

**Parámetros**:
- `ms`: Milisegundos a retardar

**Retorna**: Ninguno

**Calibración**: ~45,000 ciclos por ms a 180 MHz

**Ejemplo**:
```c
delay_ms(100);  // Esperar 100ms
```

---

#### `void delay_us(volatile uint32_t us)`
Retardo bloqueante en microsegundos.

**Parámetros**:
- `us`: Microsegundos a retardar

**Retorna**: Ninguno

**Calibración**: ~45 ciclos por µs a 180 MHz

**Ejemplo**:
```c
delay_us(50);  // Esperar 50µs
```

---

## ⚙️ Consideraciones Importantes y Características Raras

### 1. **Gestión de Sesión de Autenticación**

⚠️ **Comportamiento Crítico**:
- Cada llamada a `RC522_Auth()` **termina sesiones anteriores** e inicia una nueva
- La autenticación es **por bloque** (debe re-autenticar para diferentes bloques)
- La sesión de crypto se almacena en hardware RC522 (bit 3 de Status2Reg)
- Llamar a `RC522_Transceive()` sin autenticación **destruirá la sesión**

**Mejor Práctica**:
```c
// Autenticar para bloque 4
if(RC522_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
    // Leer inmediatamente (sesión activa)
    MIFARE_Read(4, blockData);
    
    // Ahora debe re-autenticar para bloque 5
    RC522_Auth(PICC_AUTHENT1A, 5, keyA, uid);
    MIFARE_Read(5, blockData);
}

// Siempre terminar sesión cuando esté listo
RC522_StopCrypto1();
```

---

### 2. **Protocolo SPI de Lectura/Escritura de Registro**

⚠️ **Importante**:
- Formato de dirección de lectura: `((addr << 1) & 0x7E) | 0x80` (bit 7 = 1 para lectura)
- Formato de dirección de escritura: `(addr << 1) & 0x7E` (bit 7 = 0 para escritura)
- La respuesta SPI está **retrasada por un byte** (lectura retorna datos de transferencia anterior)

**Detalle Interno** (normalmente manejado automáticamente):
```c
// Leer VersionReg retorna datos en SEGUNDO byte
uint8_t frame[2];
frame[0] = (VersionReg << 1) | 0x80;  // Dirección con bit de lectura
frame[1] = 0x00;                      // Byte ficticio
spi_transfer(frame[0], frame[1]);
// Los datos válidos están en frame[1], no en frame[0]
```

---

### 3. **Restricciones de Temporización**

| Operación | Tiempo | Notas |
|-----------|--------|-------|
| Reinicio de RC522 | 50ms | Tiempo mínimo de retención |
| Retardo de init | 100ms | Después de liberar del reinicio |
| Ciclo de sondeo de tarjeta | ≥300ms | Intervalo de sondeo recomendado |
| Tiempo agotado de comando | ~25ms | 2000 bucles a reloj actual |
| Espera de transceive | ~100µs por bucle | Usar contador de tiempo agotado |

**Característica Rara**: La función `delay_ms()` depende del compilador que no la optimice. Use palabra clave `volatile`.

---

### 4. **Estructura de Bloque y Control de Acceso**

Diseño de tarjeta MIFARE Classic 1K:
```
Sector 0:  Bloques 0-3    (Bloque 0 = UID, Bloque 3 = Claves y ACL)
Sector 1:  Bloques 4-7    (Bloques 4-6 = Datos, Bloque 7 = Claves y ACL)
...
Sector 15: Bloques 60-63  (Bloques 60-62 = Datos, Bloque 63 = Claves y ACL)
```

⚠️ **Características Raras**:
- Bloque 0 está **bloqueado por fabricante** (UID + info fabricante)
- Bloques finales (3, 7, 11, ...) contienen:
  - Bytes 0-5: Clave A
  - Bytes 6-8: Bits de control de acceso
  - Bytes 9-11: Clave B
- Clave predeterminada (tarjetas nuevas): `0xFF FF FF FF FF FF`
- **Cada sector puede tener diferentes claves y derechos de acceso**

---

### 5. **Cálculo de CRC**

El RC522 añade automáticamente CRC16 a la mayoría de comandos, pero `MIFARE_Read()` y `MIFARE_Write()` lo calculan manualmente:

```c
// CRC se añade automáticamente
RC522_CalculateCRC(data, len, &crc_result);
// Resultado son 2 bytes: [CRC_L, CRC_H]
```

⚠️ **No añadir CRC manualmente** si la función ya lo hace!

---

### 6. **Arquitectura de Dual-Canal UART**

El sistema usa **dos canales UART independientes**:

| Canal | UART | Función | Dispositivo |
|-------|------|---------|-----------|
| Depuración | USART2 | Desarrollo/solución de problemas | PuTTY/Terminal |
| IoT | USART1 | Comunicación de producción | NodeMCU |

**Característica Rara**: Ambos funcionan a 9600 baudios pero tienen diferentes fuentes de reloj (APB1 vs APB2), lo que afecta valores de registro BRR.

**Protocolo** (USART1 a NodeMCU):
```
USART1_SendString("UID:1A2B3C4D\r\n");  // Tarjeta detectada
USART1_SendString("DATA:...\r\n");       // Resultado de lectura
USART1_SendString("WRITE:OK\r\n");       // Estado de escritura
```

---

### 7. **Restricción de Reloj SPI**

⚠️ **Crítico**:
- RC522 requiere **≤5 MHz** reloj SPI
- Configuración actual: **2.8 MHz** (90 MHz / 32)
- **No cambiar prescaler de reloj** sin pruebas!

Si reloj es muy rápido:
- Lecturas de registro retornan basura
- Cálculos de CRC fallan
- Tarjetas no serán detectadas

---

### 8. **Temporización de Pin de Reinicio GPIO**

La secuencia de reinicio de RC522 es **crítica en tiempo**:

```c
// SECUENCIA CRÍTICA:
RC522_ResetLow();           // Establecer PA8 BAJO
delay_ms(50);               // DEBE retener ≥50ms
RC522_ResetHigh();          // Establecer PA8 ALTO  
delay_ms(100);              // DEBE esperar ≥100ms antes de SPI
```

**Característica Rara**: Si el tiempo es muy ajustado, RC522 puede no inicializarse correctamente (aparece versión incorrecta).

---

### 9. **Control Manual de NSS/CS**

⚠️ **Importante**:
- CS se controla **manualmente** via PA4 (no SPI de hardware)
- **Activo BAJO**: CS=0 para transmisión, CS=1 cuando inactivo
- Temporización requerida: retardo de 2µs antes/después de transmisión

```c
void spi_rw(uint8_t *data, uint8_t count) {
    GPIOA->BSRR = (1 << (4 + 16));  // CS BAJO (bit 4+16)
    delay_us(2);
    
    for(uint8_t i = 0; i < count; i++) {
        data[i] = spi_transfer(data[i]);
    }
    
    while(SPI1->SR & SPI_SR_BSY);
    delay_us(2);
    GPIOA->BSRR = (1 << 4);  // CS ALTO
}
```

**Característica Rara**: Establecer bits de orden alto de BSRR borra el pin (parte de reinicio de BSRR).

---

### 10. **Complejidad del Manejo de Interrupciones**

⚠️ **Tema Avanzado**:
La función `RC522_ToCard()` está **basada en sondeo**, no en interrupciones. Espera por:
- Bits `waitIRq` a establecerse en CommIrqReg
- O tiempo agotado de comando (2000 bucles)

**Diferentes comandos esperan diferentes banderas de IRQ**:
- `PCD_AUTHENT`: Espera IdleIRq (bit 4 = 0x10)
- `PCD_Transceive`: Espera RxIRq (bit 5 = 0x20) o IdleIRq (bit 4 = 0x10)

Esto se maneja internamente; no necesita preocuparse por ello.

---

## 🔴 Códigos de Error

| Código | Nombre | Significado | Causas Comunes |
|--------|--------|-------------|-----------------|
| `0` | `MI_OK` | Operación exitosa | - |
| `1` | `MI_NOTAGERR` | Ninguna tarjeta detectada | Tarjeta fuera de rango |
| `2` | `MI_ERR` | Error general | Mala autenticación, colisión, tiempo agotado |
| `-1` | (personalizado) | Operación falló | Verificar ErrorReg para detalles |

### Bits de ErrorReg

| Bit | Bandera | Significado |
|-----|---------|-------------|
| 0 | ProtocolErr | Violación de protocolo |
| 1 | - | (reservado) |
| 2 | - | (reservado) |
| 3 | CRCErr | Desajuste de CRC |
| 4 | CollErr | Colisión detectada |
| 5 | - | (reservado) |
| 6 | BufferOvfl | Desbordamiento de FIFO |

---

## 💡 Ejemplos de Uso

### Ejemplo 1: Detección Básica de Tarjeta y Lectura de UID

```c
#include <stm32f446xx.h>
#include "conf.h"
#include "usart.h"
#include "rc522.h"
#include "mifare.h"

int main(void) {
    // Inicializar sistema
    SystemClock_Config();
    confGPIO();
    confUSART();
    confSPI();
    
    USART_SendString("\r\n=== Lector RFID ===\r\n");
    
    // Inicializar RC522
    RC522_ResetLow();
    delay_ms(50);
    RC522_ResetHigh();
    delay_ms(100);
    
    uint8_t version = RC522_ReadReg(VersionReg);
    printf("Versión RC522: 0x%02X\r\n", version);
    
    RC522_Init();
    RC522_SetBitMask(TxControlReg, 0x03);
    
    USART_SendString("Listo. Coloque tarjeta...\r\n");
    
    // Bucle principal
    uint8_t uid[10], uidLen;
    uint8_t atqa[2], atqaLen;
    
    while(1) {
        if(RC522_RequestA(atqa, &atqaLen) == 0) {
            if(RC522_AnticollCL1(uid, &uidLen) == 0) {
                if(RC522_Select(uid) == 0) {
                    USART_SendString("UID de Tarjeta: ");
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

### Ejemplo 2: Lectura de Datos de Bloque

```c
uint8_t uid[10], uidLen;
uint8_t blockData[18];
uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Detectar y seleccionar tarjeta
if(RC522_RequestA(atqa, &atqaLen) == 0) {
    if(RC522_AnticollCL1(uid, &uidLen) == 0) {
        if(RC522_Select(uid) == 0) {
            
            // Autenticar para bloque 4
            if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                
                // Leer bloque 4
                if(MIFARE_Read(4, blockData) == 0) {
                    USART_SendString("Bloque 4 (Hex): ");
                    USART_PrintHex(blockData, 16);
                    USART_SendString("\r\n");
                    
                    USART_SendString("Bloque 4 (ASCII): ");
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
                    USART_SendString("Lectura falló\r\n");
                }
            } else {
                USART_SendString("Autenticación falló\r\n");
            }
            
            RC522_StopCrypto1();
        }
    }
}
```

---

### Ejemplo 3: Escritura de Datos de Bloque

```c
uint8_t uid[10], uidLen;
uint8_t writeData[16];
uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Preparar datos (rellenados a nulo hasta 16 bytes)
strcpy((char*)writeData, "ESTUDIANTE  ");

// Detectar y seleccionar tarjeta
if(RC522_RequestA(atqa, &atqaLen) == 0) {
    if(RC522_AnticollCL1(uid, &uidLen) == 0) {
        if(RC522_Select(uid) == 0) {
            
            // Autenticar para bloque 4
            if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                
                // Escribir bloque 4
                if(MIFARE_Write(4, writeData) == 0) {
                    USART_SendString("Escritura exitosa\r\n");
                } else {
                    USART_SendString("Escritura falló\r\n");
                }
            } else {
                USART_SendString("Autenticación falló\r\n");
            }
            
            RC522_StopCrypto1();
        }
    }
}
```

---

### Ejemplo 4: Comunicación con NodeMCU (Procesamiento de Comandos)

```c
// Bucle principal - escuchar comandos de NodeMCU
while(1) {
    uint8_t levelCode = 0;
    
    // Verificar comando entrante
    if(USART1_Available()) {
        levelCode = USART1_Receivechar();
        
        if(levelCode == '0' || levelCode == '1' || levelCode == '2') {
            // Comando recibido - esperar tarjeta
            uint8_t uid[10], uidLen;
            uint8_t blockData[18];
            uint8_t writeData[16];
            uint8_t keyA[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
            
            if(RC522_RequestA(atqa, &atqaLen) == 0) {
                if(RC522_AnticollCL1(uid, &uidLen) == 0) {
                    if(RC522_Select(uid) == 0) {
                        
                        // Enviar UID a NodeMCU
                        printf("UID:%02X%02X%02X%02X\r\n", 
                               uid[0], uid[1], uid[2], uid[3]);
                        USART1_SendString((const char*)msg);
                        
                        // Leer bloque 4
                        if(MIFARE_Auth(PICC_AUTHENT1A, 4, keyA, uid) == 0) {
                            if(MIFARE_Read(4, blockData) == 0) {
                                USART1_SendString("DATA:");
                                USART1_SendString((const char*)blockData);
                                USART1_SendString("\r\n");
                            }
                        }
                        
                        // Escribir bloque 4 (si comando indica escribir)
                        if(levelCode == '0') {
                            strcpy((char*)writeData, "ADMIN       ");
                        } else if(levelCode == '1') {
                            strcpy((char*)writeData, "PROFESOR    ");
                        } else {
                            strcpy((char*)writeData, "VISITANTE   ");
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

## 🔧 Solución de Problemas

### RC522 No Detectado (Registro de Versión Incorrecto)

**Síntomas**: `VersionReg` lee como 0x00 o valor basura

**Causas**:
1. Temporización de reinicio muy ajustada
2. Reloj SPI muy rápido
3. Señal CS no alternancia correcta
4. Problema de conexión de hardware

**Soluciones**:
```c
// Aumentar temporización
RC522_ResetLow();
delay_ms(100);  // Aumentar de 50ms
RC522_ResetHigh();
delay_ms(200);  // Aumentar de 100ms

// Verificar reloj SPI (debe ser ~2.8MHz para APB2/32)
// Verificar pin CS con osciloscopio
```

---

### Ninguna Tarjeta Detectada (RequestA Retorna MI_NOTAGERR)

**Síntomas**: Tarjeta colocada en lector pero `RC522_RequestA()` siempre retorna 1

**Causas**:
1. Antena no habilitada
2. RxGain establecido muy bajo
3. Tarjeta fuera de rango
4. Bucle de sondeo incorrecto

**Soluciones**:
```c
// Asegurar que bits TxControl estén establecidos
RC522_SetBitMask(TxControlReg, 0x03);

// Asegurar RxGain máximo
RC522_WriteReg(RFCfgReg, 0x7F);

// Aumentar intervalo de sondeo
while(1) {
    if(RC522_RequestA(atqa, &atqaLen) == 0) {
        // Procesar...
    }
    delay_ms(500);  // Aumentar de 300ms
}
```

---

### Fallos de Autenticación

**Síntomas**: `RC522_Auth()` retorna -1

**Causas**:
1. Clave incorrecta para tarjeta
2. Sesión de auth anterior aún activa
3. Tarjeta no seleccionada correctamente
4. Acceso de bloque denegado por ACL

**Soluciones**:
```c
// Siempre llamar Select antes de Auth
RC522_Select(uid);
delay_ms(10);

// Asegurar sesión anterior borrada
RC522_StopCrypto1();
delay_ms(10);

// Verificar clave (probar clave predeterminada primero)
uint8_t keyDefault[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Si usar clave personalizada, asegurar que coincida con config de tarjeta
```

---

### Fallos de Lectura/Escritura Después de Auth

**Síntomas**: Auth exitosa pero `MIFARE_Read()` o `MIFARE_Write()` fallan

**Causas**:
1. Sesión de autenticación fue destruida
2. Bloque diferente direccionado sin re-auth
3. Escritura a bloque bloqueado por fabricante
4. Error de CRC

**Soluciones**:
```c
// Re-autenticar para cada bloque
MIFARE_Auth(..., 4, ...);
MIFARE_Read(4, ...);

// Debe re-autenticar para bloque diferente
MIFARE_Auth(..., 5, ...);  // NO OPCIONAL
MIFARE_Read(5, ...);

// No intentar escribir bloque 0 o bloques finales
if(blockAddr == 0 || blockAddr % 4 == 3) {
    USART_SendString("No se puede escribir este bloque\r\n");
    return;
}
```

---

### Salida UART Corrompida

**Síntomas**: Salida de depuración muestra caracteres aleatorios o cadenas corrompidas

**Causas**:
1. Desajuste de velocidad en baudios
2. Configuración de reloj incorrecta
3. Registro BRR incorrecto

**Soluciones**:
```c
// Verificar cálculo de BRR (APB1/Baud = BRR)
// USART2: 45MHz / 9600 = 4687.5 ≈ 0x1250 (4688)
// USART1: 90MHz / 9600 = 9375 = 0x249F

// Verificar conf.c para valores correctos:
USART2->BRR = 0x1250;  // Debe ser esto
USART1->BRR = 0x249F;  // Debe ser esto
```

---

### Errores de Comunicación SPI

**Síntomas**: `RC522_ReadReg()` retorna basura, comandos se agotan

**Causas**:
1. Reloj SPI muy rápido
2. Modo no establecido a 0 (CPOL=0, CPHA=0)
3. MSB primero no configurado
4. Temporización CS inadecuada

**Soluciones**:
```c
// Verificar configuración de SPI en conf.c
SPI1->CR1 |= SPI_CR1_MSTR;           // Modo maestro
SPI1->CR1 &= ~SPI_CR1_CPOL;          // CPOL = 0
SPI1->CR1 &= ~SPI_CR1_CPHA;          // CPHA = 0
SPI1->CR1 &= ~SPI_CR1_LSBFIRST;      // MSB primero
SPI1->CR1 |= (4 << 3);               // BR = 100 (dividir por 32)

// Verificar temporización CS
delay_us(5);  // Aumentar tiempo de retención CS si es necesario
```

---

## 📝 Notas de Desarrollo

### Organización de Archivo

```
Driver/
├── main.c           # Punto de entrada, bucle principal
├── conf.c/h         # Configuración de hardware
├── rc522.c/h        # Núcleo del driver RC522
├── mifare.c/h       # Funciones auxiliares MIFARE
├── usart.c/h        # Comunicación UART
└── Objects/         # Artefactos de construcción
```

### Resumen de Configuración

**Sistema**: STM32F446RETx @ 180 MHz
**Periféricos**: SPI1 (2.8 MHz), USART1 & USART2 (9600 baud)
**Uso de Pines**: PA2-PA10, PC13

### Mejoras Futuras

- [ ] UART accionada por interrupciones (actualmente sondeo)
- [ ] Transacciones multi-bloque
- [ ] Gestión de claves a nivel de sector
- [ ] Soporte MIFARE Plus
- [ ] Encriptación de datos en bloques

---

## 📞 Soporte

Para problemas o preguntas:
1. Verificar sección **Solución de Problemas** arriba
2. Revisar sección **Consideraciones Importantes y Características Raras**
3. Verificar que **Configuración de Hardware** coincida con su configuración
4. Verificar salida de depuración vía USART2 (PuTTY @ 9600 baud)

---

---

# 🔌 Implementación Arduino NodeMCU (ESP8266)

Interfaz completa basada en web para el sistema RFID. El NodeMCU actúa como puente entre el lector RFID STM32 y un panel web amigable para el usuario.

---

## 📋 Descripción General del Sistema NodeMCU

### Arquitectura
```
┌─────────────────┐          ┌──────────────────────┐          ┌────────────────┐
│  STM32F446      │          │  NodeMCU (ESP8266)   │          │  Navegador Web │
│  Lector RC522   │◄────────►│  Servidor Web        │◄────────►│  Panel         │
│                 │  UART1   │  WiFi                │  HTTP    │  (192.168.x.x) │
└─────────────────┘          └──────────────────────┘          └────────────────┘
```

### Características
- **Detección de tarjeta en tiempo real** y visualización de estado
- **Panel de control basado en web** (no requiere aplicación móvil)
- **Escribir nivel en tarjetas** (ADMIN, PROFESOR, ESTUDIANTE, VISITANTE)
- **Seguimiento del historial de acceso** (últimas 10 operaciones)
- **Diseño responsivo** con interfaz moderna
- **Actualizaciones de estado en vivo** vía sondeo JavaScript

---

## 🔌 Conexiones de Hardware

### Comunicación Serial (UART)

| Pin STM32 | Pin NodeMCU | Señal | Notas |
|-----------|------------|-------|-------|
| PA9 (USART1 TX) | GPIO12 (D6) | STM32→NodeMCU | Compatible 3.3V |
| PA10 (USART1 RX) | GPIO14 (D5) | NodeMCU→STM32 | Compatible 3.3V |
| GND | GND | Tierra | **Debe conectarse** |
| 3.3V | 3.3V | Alimentación | Opcional (NodeMCU tiene alimentación USB propia) |

⚠️ **Importante**: Ambos dispositivos usan niveles lógicos 3.3V (compatibles). Velocidad en baudios: **9600 baud**

### Mapeo de Pines (NodeMCU)

| GPIO | D-Pin | Función | Notas |
|------|-------|---------|-------|
| GPIO12 | D6 | UART RX (del STM32) | RX de SoftwareSerial |
| GPIO14 | D5 | UART TX (al STM32) | TX de SoftwareSerial |

---

## 💾 Instalación y Configuración

### Requisitos Previos
- Arduino IDE con soporte para placa ESP8266
- NodeMCU v3 (o placa ESP8266 compatible)
- Sketch NUCLEOPY_V3_COMPATIBLE.ino

### Pasos

1. **Instalar Placa ESP8266 en Arduino IDE**:
   - Ir a Preferencias → URLs de Gestor de Tarjetas Adicional
   - Añadir: `http://arduino.esp8266.com/stable/package_esp8266com_index.json`
   - Gestor de Tarjetas → Buscar "esp8266" → Instalar

2. **Seleccionar Configuración de Placa**:
   - Placa: "NodeMCU 1.0 (ESP-12E Module)"
   - LED Integrado: "GPIO16"
   - Velocidad de Carga: "115200"
   - Frecuencia de CPU: "80 MHz"
   - Tamaño de Flash: "4M (3M SPIFFS)"

3. **Configurar Credenciales WiFi**:
   ```cpp
   // Línea 43-44 en NUCLEOPY_V3_COMPATIBLE.ino
   const char* ssid = "TU_SSID";
   const char* password = "TU_CONTRASEÑA";
   ```

4. **Cargar Sketch**:
   - Conectar NodeMCU vía USB
   - Seleccionar puerto COM correcto
   - Arduino IDE → Cargar

5. **Abrir Monitor Serie** (115200 baud):
   ```
   =================================
     NodeMCU RC522 RFID Web Server
     V3 Compatible with STM32
   =================================
   Conectando a WiFi.
   ✓ ¡WiFi conectado!
   ✓ IP Address: http://192.168.x.x
   ✓ Servidor web iniciado
   =================================
   ```

6. **Acceder al Panel Web**:
   - Abrir navegador
   - Ir a: `http://<IP_del_NodeMCU>`
   - Ejemplo: `http://192.168.1.100`

---

## 📡 Protocolo de Comunicación

### Mensajes de STM32 → NodeMCU

| Mensaje | Formato | Ejemplo | Significado |
|---------|---------|---------|-------------|
| Tarjeta Detectada | `UID:AABBCCDD\r\n` | `UID:1A2B3C4D\r\n` | Tarjeta detectada con UID |
| Datos de Bloque | `DATA:AABBCCDD...FF\r\n` | `DATA:535455445...` | 16 bytes = 32 caracteres hex |
| Escritura Exitosa | `WRITE:OK\r\n` | - | Escritura de bloque completada |
| Escritura Fallida | `WRITE:FAIL\r\n` | - | Operación de escritura falló |
| Lectura Exitosa | `READ:OK\r\n` | - | Lectura de bloque completada |
| Lectura Fallida | `READ:FAIL\r\n` | - | Operación de lectura falló |
| Autenticación Fallida | `AUTH:FAIL\r\n` | - | Autenticación falló |
| Tarjeta Removida | `CARD:REMOVED\r\n` | - | Tarjeta retirada |

### Mensajes de NodeMCU → STM32

| Mensaje | Formato | Significado | Notas |
|---------|---------|-------------|-------|
| Comando de Escritura | Byte Único | Código de comando | `'0'`=ADMIN, `'1'`=PROFESOR, `'2'`=ESTUDIANTE/VISITANTE |

**Ejemplo de Comunicación**:
```
STM32 → NodeMCU: UID:1A2B3C4D\r\n
STM32 → NodeMCU: DATA:535455445455455455455455455455\r\n

[Usuario hace clic en botón "Escribir" en panel web]

NodeMCU → STM32: 0        (escribir nivel ADMIN)

STM32 → NodeMCU: WRITE:OK\r\n
```

---

## 🎨 Características del Panel Web

### Página de Inicio (`/`)

#### Sección de Estado
- **ID de Tarjeta Actual**: Última tarjeta RFID detectada
- **Estado de Operación**: DETECTADA, ESCRITA, LECTURA_OK, AUTENTICACIÓN_FALLÓ, etc.
- **Datos de Bloque**: Representación hexadecimal y ASCII del bloque 4
- **Tiempo Transcurrido**: Tiempo transcurrido desde detección de última tarjeta

#### Sección Escribir Tarjeta
- **Campo ID de Tarjeta**: Auto-completado desde STM32
- **Dropdown Nivel**: Elegir nivel de acceso
  - ADMIN (código `0`)
  - PROFESOR (código `1`)
  - ESTUDIANTE (código `2`)
  - VISITANTE (código `2`)
- **Botón Escribir**: Envía comando a STM32

#### Sección de Historial
- **Últimas 10 Operaciones**: Tabla con ID de Tarjeta, Estado, Nivel, Nombre, Marca de Tiempo

### Puntos de Acceso de API

#### `GET /status` (JSON)
Retorna estado actual del sistema.

**Respuesta**:
```json
{
  "lastCard": "1A2B3C4D",
  "status": "DETECTADA",
  "timeSince": "5 segundos",
  "blockData": "535455445455455455455455455455"
}
```

**Sondeo cada 2 segundos** por JavaScript.

---

#### `GET /history` (JSON)
Retorna historial de acceso (últimos 10 registros).

**Respuesta**:
```json
{
  "history": [
    {
      "cardId": "1A2B3C4D",
      "status": "ESCRITA",
      "level": "ESTUDIANTE",
      "name": "",
      "timestamp": "1234s"
    }
  ]
}
```

**Sondeo cada 3 segundos** por JavaScript.

---

#### `GET /write?cardId=AABBCCDD&level=ADMIN`
Envía comando de escritura a STM32.

**Parámetros**:
- `cardId`: ID de Tarjeta (8 caracteres hex)
- `level`: Nivel de acceso (ADMIN, PROFESOR, ESTUDIANTE, VISITANTE)

**Respuesta**:
```
✓ Comando enviado: escribiendo nivel ADMIN en tarjeta AABBCCDD. Por favor, acerca la tarjeta al lector.
```

**Efectos Secundarios**: 
- Envía byte único a STM32: `'0'`, `'1'`, o `'2'`
- Cambia `currentState` a `STATE_WRITING`

---

## 📊 Variables Globales

```cpp
String lastCardId;              // Último UID de tarjeta detectado
String lastAccessStatus;        // Estado de operación actual
String lastAccessLevel;         // Nivel de acceso (sin usar en versión actual)
String lastAccessName;          // Nombre (sin usar en versión actual)
String lastBlockData;           // Datos hexadecimales del bloque 4
unsigned long lastCardTime;     // Marca de tiempo detección última tarjeta

OperationState currentState;    // STATE_IDLE, STATE_READING, STATE_WRITING, etc.

struct AccessLog {
    String cardId;              // UID de Tarjeta
    String status;              // Estado de operación
    String level;               // Nivel de acceso
    String name;                // Nombre
    String timestamp;           // Tiempo desde detección
};
AccessLog accessHistory[10];    // Búfer circular (últimas 10 operaciones)
int historyIndex;               // Índice actual en búfer circular
int historyCount;               // Número de entradas válidas (0-10)
```

---

## 🔄 Flujo del Bucle de Evento Principal

```
┌─────────────────────────┐
│   setup()               │
│ - Init Serial (115200)  │
│ - Init SoftwareSerial   │
│   (9600 a STM32)        │
│ - Conectar WiFi         │
│ - Iniciar Servidor Web  │
└────────────┬────────────┘
             │
             ▼
    ┌─────────────────┐
    │   loop()        │
    ├─────────────────┤
    │ 1. Manejar HTTP │
    │    solicitudes  │
    │    desde Web UI │
    │                 │
    │ 2. Leer UART    │
    │    del STM32    │
    │    - Analizar   │
    │      mensaje    │
    │    - Actualizar │
    │      variables  │
    │      globales   │
    │                 │
    │ (repetir)       │
    └─────────────────┘
```

---

## 📚 Documentación de Funciones

### Inicialización

#### `void setup()`
Inicializa sistema NodeMCU, WiFi y servidor web.

**Operaciones**:
1. Salida serie (115200 baud) para depuración
2. Inicialización de SoftwareSerial (9600 baud a STM32)
3. Conexión WiFi
4. Registro de rutas de servidor web
5. Arranque del servidor

**Salida de Ejemplo**:
```
Conectando a WiFi.
✓ ¡WiFi conectado!
✓ IP Address: http://192.168.1.100
✓ Servidor web iniciado
```

---

### Manejadores de Mensajes UART

#### `void handleUID(String data)`
Procesa mensaje `UID:AABBCCDD` de STM32.

**Parámetros**:
- `data`: Mensaje completo incluyendo prefijo "UID:"

**Efectos Secundarios**:
- Actualiza `lastCardId`
- Reinicia `lastAccessStatus` y `lastBlockData`
- Actualiza `lastCardTime`
- Añade entrada al historial

**Ejemplo**:
```cpp
// Mensaje: "UID:1A2B3C4D"
handleUID("UID:1A2B3C4D");
// Resultado: lastCardId = "1A2B3C4D"
```

---

#### `void handleBlockData(String data)`
Procesa mensaje `DATA:AABBCCDD...FF` de STM32.

**Parámetros**:
- `data`: Mensaje completo con 32 caracteres hexadecimales

**Efectos Secundarios**:
- Almacena datos hex en `lastBlockData`
- Los datos se muestran en Web UI en hexadecimal y ASCII

**Ejemplo**:
```cpp
handleBlockData("DATA:535455445455455455455455455455");
// Hex: 53 54 55 44 45 4E 54... 
// ASCII: "STUDENT..."
```

---

#### `void handleWriteResult(String data)`
Procesa mensaje `WRITE:OK` o `WRITE:FAIL`.

**Parámetros**:
- `data`: Ya sea "WRITE:OK" o "WRITE:FAIL"

**Efectos Secundarios**:
- Actualiza `lastAccessStatus`
- Añade entrada al historial
- Establece `currentState = STATE_IDLE`

---

#### `void handleReadResult(String data)`
Procesa mensaje `READ:OK` o `READ:FAIL`.

**Parámetros**:
- `data`: Ya sea "READ:OK" o "READ:FAIL"

**Efectos Secundarios**:
- Actualiza `lastAccessStatus`
- Establece `currentState = STATE_IDLE`

---

#### `void handleAuthResult(String data)`
Procesa mensaje `AUTH:FAIL` (fallo de autenticación).

**Parámetros**:
- `data`: "AUTH:FAIL"

**Efectos Secundarios**:
- Actualiza estado a "AUTH_FAILED"
- Añade entrada al historial
- Establece `currentState = STATE_IDLE`

---

#### `void handleCardRemoved()`
Procesa mensaje `CARD:REMOVED`.

**Efectos Secundarios**:
- Borra `lastCardId`, `lastAccessStatus`, `lastBlockData`
- Establece `currentState = STATE_IDLE`

---

#### `void addToHistory(String cardId, String status, String level, String name)`
Añade entrada al búfer de historial circular.

**Parámetros**:
- `cardId`: UID de Tarjeta
- `status`: Estado de operación
- `level`: Nivel de acceso
- `name`: Nombre de usuario (sin usar en versión actual)

**Efectos Secundarios**:
- Incrementa `historyIndex` (envuelve alrededor a 10)
- Actualiza `historyCount` (limitado a 10)

**Ejemplo**:
```cpp
addToHistory("1A2B3C4D", "ESCRITA", "ESTUDIANTE", "");
```

---

### Manejadores de Servidor Web

#### `void handleRoot()`
Sirve el panel HTML principal.

**Ruta**: `GET /`

**Retorna**: Página HTML con CSS y JavaScript incrustados

**Características**:
- Visualización de estado en tiempo real
- Interfaz de escritura
- Tabla de historial de operaciones
- Auto-actualización cada 2-3 segundos

---

#### `void handleStatus()`
Retorna JSON con estado actual del sistema.

**Ruta**: `GET /status`

**Retorna**:
```json
{
  "lastCard": "1A2B3C4D",
  "status": "ESCRITA",
  "timeSince": "45 segundos",
  "blockData": "535455445455455455455455455455"
}
```

**Llamado Por**: JavaScript `refreshStatus()` cada 2 segundos

---

#### `void handleHistory()`
Retorna JSON con historial de acceso.

**Ruta**: `GET /history`

**Retorna**: Array de últimas 10 operaciones

**Llamado Por**: JavaScript `refreshHistory()` cada 3 segundos

---

#### `void handleWrite()`
Procesa comando de escritura desde Web UI.

**Ruta**: `GET /write?cardId=AABBCCDD&level=ADMIN`

**Parámetros**:
- `cardId`: ID de Tarjeta (8 caracteres hexadecimales)
- `level`: Cadena de nivel de acceso

**Procesamiento**:
1. Valida parámetros
2. Convierte nivel a código de byte único:
   - "ADMIN" → `'0'`
   - "PROFESOR" → `'1'`
   - "ESTUDIANTE" o "VISITANTE" → `'2'`
3. Envía byte a STM32 vía UART
4. Cambia estado a `STATE_WRITING`
5. Retorna mensaje de confirmación

**Ejemplo**:
```
URL: /write?cardId=1A2B3C4D&level=ESTUDIANTE
→ Envía: '2' a STM32
```

---

## 🌐 Funciones JavaScript de Web UI

### `refreshStatus()`
Obtiene estado actual del punto de acceso `/status` y actualiza HTML.

**Frecuencia**: Cada 2 segundos

**Actualiza**:
- Campo ID de Tarjeta
- Caja de visualización de estado (con codificación de color)
- Datos de bloque (hexadecimal y ASCII)
- Tiempo transcurrido

---

### `refreshHistory()`
Obtiene historial del punto de acceso `/history` y renderiza tabla.

**Frecuencia**: Cada 3 segundos

**Renderiza**: Tabla con últimas 10 operaciones

---

### `writeCard()`
Envía comando de escritura a STM32 vía punto de acceso `/write`.

**Validación**:
- ID de Tarjeta debe tener 8 caracteres

**Acciones**:
1. Obtiene ID de Tarjeta y Nivel del formulario
2. Llama a `/write?cardId=...&level=...`
3. Muestra mensaje de éxito/error

---

### `showMessage(msg, type)`
Muestra notificación temporal en Web UI.

**Parámetros**:
- `msg`: Texto del mensaje
- `type`: "success" o "error"

**Duración**: Se oculta automáticamente después de 5 segundos

---

## ⚙️ Configuración y Personalización

### Credenciales WiFi

```cpp
// Línea 43-44 de NUCLEOPY_V3_COMPATIBLE.ino
const char* ssid = "TU_SSID";
const char* password = "TU_CONTRASEÑA";
```

---

### Puerto del Servidor Web

```cpp
// Línea 47
ESP8266WebServer server(80);  // Puerto HTTP predeterminado
```

Cambiar a 8080 u otro puerto si es necesario:
```cpp
ESP8266WebServer server(8080);
```

Luego acceder a: `http://192.168.x.x:8080`

---

### Pines UART

```cpp
// Línea 46
SoftwareSerial stm32Serial(12, 14);  // RX=GPIO12(D6), TX=GPIO14(D5)
```

Para usar pines diferentes:
```cpp
SoftwareSerial stm32Serial(D7, D8);  // Pines D7 y D8
```

---

### Velocidad en Baudios

```cpp
stm32Serial.begin(9600);  // Velocidad actual
```

⚠️ **Crítico**: Debe coincidir con STM32 (9600)

---

### Tamaño de Búfer de Historial

```cpp
AccessLog accessHistory[10];  // Cambiar 10 a número más grande
int historyCount = 0;         // Máximo de entradas
```

Para rastrear últimas 50 operaciones:
```cpp
AccessLog accessHistory[50];
```

Luego actualizar bucle de historial y acceso de array.

---

## 🔴 Solución de Problemas

### NodeMCU No Se Conecta a WiFi

**Síntomas**: Muestra "✗ No se pudo conectar al WiFi"

**Causas**:
1. SSID/contraseña incorrectos
2. Red WiFi no disponible
3. NodeMCU muy lejos del router

**Soluciones**:
```cpp
// Verificar que credenciales coincidan exactamente (sensible a mayúsculas/minúsculas)
const char* ssid = "TU_SSID";
const char* password = "TU_CONTRASEÑA";

// Aumentar tiempo de espera de conexión
int attempts = 0;
while (WiFi.status() != WL_CONNECTED && attempts < 60) {  // 30s → 60s
    delay(500);
    Serial.print(".");
    attempts++;
}
```

---

### Comunicación UART No Funciona

**Síntomas**: Monitor serie no muestra mensajes de STM32

**Causas**:
1. Pines incorrectos configurados
2. Desajuste de velocidad en baudios
3. Conexión de hardware suelta
4. TX/RX cruzados

**Soluciones**:
```cpp
// Verificar pines (D6=GPIO12, D5=GPIO14)
SoftwareSerial stm32Serial(12, 14);

// Verificar velocidad en baudios
stm32Serial.begin(9600);  // STM32 envía a 9600

// Probar con monitor serie en Arduino IDE:
// Serial.println("Escuchando en pines 12, 14 a 9600 baud");

// Añadir salida de depuración en loop()
if (stm32Serial.available()) {
    String data = stm32Serial.readStringUntil('\n');
    Serial.println("From STM32: " + data);  // Salida de depuración
}
```

---

### Web UI No Actualiza

**Síntomas**: Estado e historial no se actualizan

**Causas**:
1. Sondeo de JavaScript deshabilitado
2. Problema de caché del navegador
3. Puntos de acceso de servidor no responden

**Soluciones**:
```cpp
// Actualización completa del navegador (Ctrl+Shift+R o Cmd+Shift+R)

// Verificar consola de errores (F12 → pestaña Consola)

// Verificar que puntos de acceso funcionen:
// - http://192.168.x.x/status
// - http://192.168.x.x/history

// Aumentar intervalos de sondeo si se sobrecarga:
setInterval(refreshStatus, 3000);   // 2s → 3s
setInterval(refreshHistory, 5000);  // 3s → 5s
```

---

### Comando de Escritura No Se Envía a STM32

**Síntomas**: Hace clic en "Escribir" pero STM32 no recibe comando

**Causas**:
1. Validación de ID de Tarjeta falló (no 8 caracteres)
2. UART no inicializado
3. Comando anterior aún en procesamiento

**Soluciones**:
```cpp
// Verificar consola web (F12) para mensajes de error

// Asegurar que ID de Tarjeta esté completado (auto-completado por mensaje UID)
// Si vacío, colocar tarjeta cerca del lector primero

// Verificar salida serie STM32:
// [RX: 0x30='0'] significa comando escribir ADMIN recibido

// Añadir depuración en handleWrite():
Serial.println("Card ID: " + cardId);
Serial.println("Level: " + level);
Serial.println("Level code: " + String(levelCode));
```

---

### Uso Alto de RAM / Reinicios Frecuentes

**Síntomas**: NodeMCU se reinicia aleatoriamente

**Causas**:
1. Operaciones de cadena causando fragmentación de memoria
2. Búfer de historial demasiado grande
3. Página web demasiado grande

**Soluciones**:
```cpp
// Usar const char* en lugar de String donde sea posible
const char* msg = "Status OK";

// Reducir tamaño de historial
AccessLog accessHistory[5];  // En lugar de 10

// Habilitar salida de depuración
Serial.setDebugOutput(true);
```

---

## 📈 Notas de Desempeño

### Uso de Memoria
- **Flash**: ~350KB (sketch + SPIFFS)
- **RAM**: ~40KB típico (durante operación)
- **Búfer de Historial**: 10 entradas × ~200 bytes = 2KB

### Desempeño de Red
- **Frecuencia de Sondeo**: intervalos de 2-3 segundos
- **Tiempo de Respuesta**: <100ms típico
- **Ancho de Banda**: ~5KB por ciclo de sondeo

### Limitaciones
- Máximo 4 conexiones simultáneas (predeterminado ESP8266)
- Procesador de un solo núcleo (WiFi y aplicación comparten CPU)
- SPIFFS no se usa (sin almacenamiento de archivo)

---

## 🚀 Temas Avanzados

### Niveles de Acceso Personalizados

Para añadir más niveles (más allá de ADMIN/PROFESOR/ESTUDIANTE/VISITANTE):

1. **Modificar handleWrite()** en Arduino:
```cpp
char levelCode;
if (level == "ADMIN") {
    levelCode = '0';
} else if (level == "PROFESOR") {
    levelCode = '1';
} else if (level == "ESTUDIANTE") {
    levelCode = '2';
} else if (level == "GUEST") {        // NUEVO
    levelCode = '3';
} else {
    levelCode = '2';  // Predeterminado
}
```

2. **Modificar código STM32** para manejar nuevos códigos (1-9)

3. **Actualizar formulario web** para mostrar nuevas opciones

---

### Añadir Registro de Datos

Para almacenar historial en SPIFFS (almacenamiento de archivo):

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

### Soporte HTTPS

Para habilitar conexión encriptada:

```cpp
#include <ESP8266WebServerSecure.h>

// Generar certificado (tema avanzado)
// Usar certificado en código:
BearSSL::ServerSockets server(443);
```

⚠️ **Nota**: Requiere generación de certificado autofirmado

---

**Última Actualización**: Diciembre 2025  
**Hardware**: STM32F446RETx con Módulo RFID RC522 y NodeMCU ESP8266  
**Estado**: Listo para producción con documentación completa
