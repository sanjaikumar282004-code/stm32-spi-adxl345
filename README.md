# STM32 SPI ADXL345

## Hardware

- STM32F401RE Nucleo Board
- ADXL345 Accelerometer

## Project Included

### SPI_ADXL345

Read acceleration values from the ADXL345 accelerometer using SPI communication and display X, Y and Z axis data through UART.

## Hardware Connections

```text
STM32F401RE      ADXL345

PA5 (SPI1_SCK)  → SCL
PA6 (SPI1_MISO) → SDO
PA7 (SPI1_MOSI) → SDA
PA9 (CS)        → CS

3V3             → VCC
GND             → GND
```

## Peripherals Used

- SPI1
- UART2
- GPIO Alternate Function

## Concepts Learned

- SPI Master Configuration
- CPOL and CPHA Configuration
- Software Chip Select
- Register Read and Write
- Multi-byte Read
- ADXL345 Register Configuration
- ADXL345 Initialization
- Accelerometer Data Acquisition
- UART Debugging
- Register-Level Programming

## Flow Diagram

```text
System Start
      │
      ▼
Initialize UART
      │
      ▼
Initialize SPI GPIO
      │
      ▼
Configure SPI1 as Master
      │
      ▼
Configure ADXL345
      │
      ├── Set ±4g Range
      │
      ├── Reset Power Control
      │
      └── Enable Measure Mode
      │
      ▼
Read X,Y,Z Registers
      │
      ▼
Enable Chip Select (CS)
      │
      ▼
Send Read Command + Multi-byte Command
      │
      ▼
Receive 6 Bytes of Data
      │
      ▼
Disable Chip Select (CS)
      │
      ▼
Combine High and Low Bytes
      │
      ▼
Convert to Signed 16-bit Values
      │
      ▼
Transmit Values via UART
      │
      ▼
Display in RealTerm
      │
      ▼
Repeat
```

## Output

Output screenshot is available in:

```text
SPI_ADXL345/Output.png
```

Example:

```text
X = -10
Y = 111
Z = 110

X = -29
Y = -8
Z = 110

X = -19
Y = -19
Z = 108
```

## Result

Successfully established SPI communication between STM32F401RE and ADXL345 accelerometer using register-level programming.

The STM32 configures the ADXL345, performs multi-byte register reads, acquires real-time acceleration values from the X, Y and Z axes, and transmits the data through UART for monitoring in RealTerm.
