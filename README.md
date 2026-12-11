# STM32F446 Register-Level Driver Library

A modular **register-level peripheral driver library and embedded application framework** developed from scratch for the **STM32F446RE** microcontroller using Embedded C and CMSIS.

The project focuses on understanding STM32 peripherals at the register and hardware level, implementing reusable drivers, and developing practical embedded applications without using STM32 HAL APIs for peripheral configuration.

The drivers and applications are developed, debugged, and progressively validated on a **NUCLEO-F446RE development board** using an ST-LINK debugger, USB logic analyzer, PulseView, and a serial terminal.

---

## Project Overview

The objective is to develop a reusable STM32 peripheral driver library while building a strong understanding of:

- ARM Cortex-M4 architecture
- STM32F4 peripheral architecture
- Memory-mapped peripheral registers
- Embedded C and modular programming
- GPIO and Alternate Function configuration
- Interrupt architecture, EXTI, and NVIC
- UART polling and interrupt-driven communication
- UART ring buffers and callback mechanisms
- UART IDLE line detection
- Command-line interface development
- SysTick-based timekeeping
- Hardware timers and PWM
- ADC conversion
- SPI and I2C communication
- EEPROM interfacing
- Hardware debugging and verification
- Non-blocking embedded application design
- Git and GitHub-based version control

### Development Workflow

```text
Peripheral Theory
       ↓
Reference Manual Study
       ↓
Register Analysis
       ↓
Driver Implementation
       ↓
Debugging
       ↓
Hardware Verification
       ↓
Advanced Driver Development
       ↓
Embedded Application Development
```

## Hardware & Development Environment

| Component            | Details                      |
| :------------------- | :--------------------------- |
| Microcontroller      | STM32F446RE                  |
| Development Board    | NUCLEO-F446RE                |
| CPU Core             | ARM Cortex-M4                |
| Programming Language | Embedded C                   |
| IDE                  | STM32CubeIDE                 |
| Low-Level Framework  | CMSIS                        |
| Debugger/Programmer  | ST-LINK                      |
| Logic Analyzer       | 8-channel USB logic analyzer |
| Waveform Software    | PulseView                    |
| Serial Terminal      | PuTTY                        |
| Version Control      | Git / GitHub                 |

## Register-Level Development Approach

The drivers use CMSIS peripheral definitions and direct register manipulation.

Example:

```c
RCC->AHB1ENR |= (1U << 0);
GPIOA->MODER |= (1U << 10);
GPIOA->ODR ^= (1U << 5);
```

STM32 HAL peripheral APIs are not used for configuring the implemented drivers.

This approach provides practical experience with:

- Peripheral clock enable registers
- GPIO mode and output registers
- Alternate Function registers
- Peripheral control and status registers
- Interrupt enable registers
- Timer registers
- ADC registers
- SPI registers
- I2C registers
- UART control and status registers

---

# Implemented Drivers

| Driver                   | Implementation | Verification                  |
| :----------------------- | :------------- | :---------------------------- |
| GPIO                     | Implemented    | Hardware verified             |
| EXTI / Interrupt         | Implemented    | Hardware verified             |
| UART Polling             | Implemented    | Hardware verified             |
| UART Interrupt           | Implemented    | Tested                        |
| UART Ring Buffers        | Implemented    | Tested                        |
| UART IDLE Line Detection | Implemented    | Tested                        |
| UART CLI                 | Implemented    | Application tested            |
| SysTick                  | Implemented    | Application tested            |
| Timer                    | Implemented    | Hardware verified             |
| PWM                      | Implemented    | Hardware verified             |
| Servo Control            | Implemented    | Application tested            |
| ADC                      | Implemented    | Hardware verified             |
| SPI                      | Implemented    | Hardware verified             |
| I2C                      | Implemented    | Hardware verification pending |
| EEPROM                   | Implemented    | Hardware verification pending |

# Peripheral Driver Details

## 1. GPIO Driver

A register-level GPIO driver was developed for configuring and controlling STM32 GPIO peripherals.

**Features:**

- GPIO input and output configuration
- Pin mode configuration
- Pull-up / Pull-down configuration
- Pin read, write, and toggle operations
- Alternate Function configuration
- GPIO peripheral clock configuration
- Analog mode configuration

**Hardware Verification:**

GPIO output operation was verified using PA5, connected to the onboard user LED on the NUCLEO-F446RE.

## 2. EXTI / Interrupt Driver

A register-level external interrupt driver was implemented using the STM32 interrupt architecture.

**Features:**

- SYSCFG configuration
- EXTI line configuration
- NVIC configuration
- Rising-edge, falling-edge, and both-edge trigger selection
- External button interrupt handling

**Test Configuration:**

The onboard B1 user button (PC13) was configured as an external interrupt source. The interrupt handler toggles PA5 when the button interrupt occurs.

```text
B1 Button
    ↓
   PC13
    ↓
  SYSCFG
    ↓
   EXTI
    ↓
   NVIC
    ↓
Interrupt Handler
    ↓
   PA5 LED
```

## 3. UART Driver

A modular register-level UART driver was developed for USART communication.

The driver initially supported polling-based communication and was subsequently extended with interrupt-driven transmission and reception.

**Core Features:**

- UART peripheral initialization
- Baud-rate configuration
- Transmitter and receiver configuration
- Polling-based transmission and reception
- Character and string transmission
- UART echo functionality

**Advanced Features:**

- Interrupt-driven UART transmission
- Interrupt-driven UART reception
- TX and RX circular ring buffers
- TXE and RXNE interrupt handling
- Transmission-complete notification
- Buffer availability and callback mechanisms
- UART IDLE line detection
- Non-blocking data reception through a software buffer

**UART Architecture:**

```text
                USART2
                   |
          -------------------
          |                 |
         TX                RX
          |                 |
       TXE/TC             RXNE
          |                 |
    TX Interrupt       RX Interrupt
          |                 |
      TX Ring Buffer   RX Ring Buffer
          |                 |
          -------------------
                   |
              Main Loop
                   |
          Application Processing
```

**Test Configuration:**

| Parameter          | Configuration |
| :----------------- | :------------ |
| Peripheral         | USART2        |
| TX Pin             | PA2           |
| RX Pin             | PA3           |
| Alternate Function | AF7           |
| Baud Rate          | 115200        |
| Data Bits          | 8             |
| Parity             | None          |
| Stop Bits          | 1             |
| Mode               | TX / RX       |

UART communication was tested using PuTTY over the ST-LINK virtual COM port.

## 4. UART IDLE Line Detection

UART IDLE line detection was implemented to identify periods of inactivity on the UART receive line.

**Concepts Covered:**

- USART IDLE status flag
- IDLE interrupt enable
- Interrupt-based idle detection
- Status register and data register clearing sequence
- Integration with the UART receive mechanism

IDLE detection is particularly useful when receiving variable-length messages, where a fixed message length or a dedicated terminator may not be available.

## 5. UART Command-Line Interface (CLI)

A command-line interface was developed on top of the interrupt-driven UART driver.

The CLI allows the user to interact with the STM32 application through a serial terminal.

**Implemented Commands:**

| Command   | Function                     |
| :-------- | :--------------------------- |
| `help`    | Displays available commands  |
| `led_on`  | Turns ON the onboard LED     |
| `led_off` | Turns OFF the onboard LED    |
| `toggle`  | Toggles the onboard LED      |
| `blink`   | Starts periodic LED blinking |
|           |                              |

**CLI Features:**

- Character-by-character command reception
- Command buffer management
- Command termination using Enter
- CR/LF handling
- Backspace handling
- Command length and overflow handling
- Command parsing using string comparison
- Command execution through a dedicated parser
- UART-based command responses

**Application Architecture:**

```text
          PuTTY Terminal
                 |
              USART2
                 |
        UART RX Interrupt
                 |
           RX Ring Buffer
                 |
          Main Application
                 |
          CLI Process Char
                 |
         Command Buffer
                 |
          CLI Parser
                 |
       -------------------
       |        |        |
     LED ON   LED OFF   BLINK
                          |
                     Periodic Toggle
```

The CLI separates command reception, parsing, and execution from the underlying UART peripheral driver.
### Hardware Demonstration

The UART CLI was tested on the NUCLEO-F446RE using USART2 and PuTTY.

The demonstration verifies:
- Command parsing and execution
- GPIO control through UART commands
- LED blinking
- Backspace handling

[Watch UART CLI Hardware Demonstration](docs/uart_cli/uart_cli_demo.mp4)

## 6. Timer Driver

A generalized register-level timer driver was developed using STM32 hardware timers.

The driver was tested using TIM2 and TIM3.

**Features:**

- Timer peripheral clock configuration
- Prescaler and auto-reload configuration
- Counter reset and reading
- Timer start and stop
- Update event configuration
- Update interrupt configuration
- NVIC timer interrupt configuration
- Timer-based delay generation

**Timer Periodic Interrupt Project:**

A periodic interrupt application was implemented using TIM2.

| Parameter            | Value                  |
| :------------------- | :--------------------- |
| Timer Clock          | 84 MHz                 |
| Prescaler            | 8399                   |
| Auto Reload Register | 9999                   |
| Interrupt Period     | Approximately 1 second |

## 7. PWM Driver

The timer driver was extended to support generalized PWM generation.

**Features:**

- PWM Mode 1
- Duty-cycle control
- ARR / CCR configuration
- Output Compare preload
- Output channel enable
- Output polarity configuration
- PWM channels 1–4

**PWM Configuration Example:**

```c
Timer_Handle_t htim3;

htim3.Instance = TIM3;
htim3.Init.Prescaler = 83;
htim3.Init.Period = 999;
htim3.Channel = TIMER_CHANNEL_1;
htim3.GPIOx = GPIOA;
htim3.Pin = GPIO_PIN_6;
htim3.AFno = 2;

Timer_PWM_Init(&htim3);
Timer_PWM_SetDuty(&htim3, 50);
Timer_PWM_Start(&htim3);
```

**Configuration:**

- Timer: TIM3
- Channel: CH1
- Output: PA6
- Alternate Function: AF2
- PWM Frequency: 1 kHz
- Duty Cycle: 50%

The PWM output was verified using a USB logic analyzer.

**Servo Motor Control:**

A servo-control application was also developed using timer-based PWM.

| Parameter     | Value                      |
| :------------ | :------------------------- |
| Frequency     | 50 Hz                      |
| Period        | 20 ms                      |
| 0° Position   | Approximately 1.0 ms pulse |
| 90° Position  | Approximately 1.5 ms pulse |
| 180° Position | Approximately 2.0 ms pulse |

## 8. ADC Driver

A generalized register-level ADC driver was implemented.

**Features:**

- ADC peripheral clock configuration
- ADC initialization and enable/disable
- Channel selection
- Conversion start
- End-of-conversion status checking
- Data register reading
- Software-triggered conversion

**Hardware Verification:**

ADC1 Channel 0 on PA0 was tested.

| Input | Observed ADC Value |
| :---- | :----------------- |
| 3.3 V | Approximately 4093 |
| GND   | Approximately 1    |

## 9. SPI Driver

A register-level SPI driver was implemented for synchronous serial communication.

**Features:**

- SPI peripheral initialization
- Master mode configuration
- Clock polarity and phase configuration
- Baud-rate prescaler configuration
- Software NSS
- MSB / LSB first configuration
- SPI transmission
- Status flag handling

**Test Configuration:**

```c
Mode: Master
CPOL: 0
CPHA: 0
SPI Mode: Mode 0
Bit Order: MSB First
NSS: Software

uint8_t buffer[] = {0x55, 0xAA, 0xA5};
```

**Loopback Hardware Test:**

MOSI and MISO were connected together for physical loopback verification.

```text
SPI1

PA5 / SCK  -> Logic Analyzer CH0
PA7 / MOSI -> Logic Analyzer CH1
PA6 / MISO -> Logic Analyzer CH2

MOSI and MISO connected together
```

The transmitted data was captured and decoded using the SPI protocol decoder in PulseView.

**Evidence:**



## 10. I2C Driver

A register-level I2C driver was implemented.

**Features:**

- I2C peripheral initialization
- GPIO Alternate Function configuration
- Open-drain configuration
- START and STOP condition generation
- Address and data transmission
- Status flag handling

**Pin Configuration:**

- PB6 → I2C1_SCL
- PB7 → I2C1_SDA
- Alternate Function: AF4
- Output Type: Open-Drain

**Current Status:** Driver implemented. Hardware verification is pending because an external I2C slave device is required.

## 11. EEPROM Driver

A register-level EEPROM driver was implemented on top of the I2C driver.

**Features:**

- EEPROM memory addressing
- Data write operations
- Data read operations
- I2C-based communication

Hardware verification will be performed after an appropriate I2C EEPROM device is available.

---

# Hardware Verification

Implemented drivers are progressively validated on the NUCLEO-F446RE development board.

| Peripheral / Application | Verification Method                | Status             |
| :----------------------- | :--------------------------------- | :----------------- |
| GPIO                     | PA5 LED / Logic analyzer           | Verified           |
| EXTI                     | PC13 button + PA5 LED              | Verified           |
| UART Polling             | PuTTY serial terminal              | Verified           |
| UART Interrupt           | Serial communication testing       | Tested             |
| UART Ring Buffers        | TX/RX terminal testing             | Tested             |
| UART IDLE Detection      | Receive interrupt testing          | Tested             |
| UART CLI                 | PuTTY command interaction          | Application tested |
|                          |                                    |                    |
| Timer                    | Logic analyzer / interrupt testing | Verified           |
| PWM                      | Logic analyzer waveform            | Verified           |
| ADC                      | UART terminal measurements         | Verified           |
| SPI                      | Logic analyzer + SPI decoder       | Verified           |
| I2C                      | External slave required            | Pending            |
| EEPROM                   | External I2C EEPROM required       | Pending            |

### Verification Evidence

Hardware verification evidence is stored inside the `docs/` directory.

```text
docs/
├── gpio/
│   └── pa5_waveform.jpeg
├── exti/
│   └── exti_button_test.mp4
├── adc/
│   └── adc_waveform.jpeg
├── uart/
│   └── uart_putty_115200.jpeg
├── timer/
│   └── tim2_1s_interrupt_waveform.jpeg
├── pwm/
│   └── pwm_verification_reference.jpeg
└── spi/
    └── spi_loopback_waveform.jpeg
```

---

# Project Structure

```text
stm32-driver-library/
│
├── Core/
│   ├── Inc/
│   │   ├── gpio_driver.h
│   │   ├── uart_driver.h
│   │   ├── uart_cli.h
│   │   ├── systick.h
│   │   ├── timer_driver.h
│   │   ├── adc_driver.h
│   │   ├── spi_driver.h
│   │   ├── i2c_driver.h
│   │   └── eeprom_driver.h
│   │
│   └── Src/
│       ├── gpio_driver.c
│       ├── uart_driver.c
│       ├── uart_cli.c
│       ├── systick.c
│       ├── timer_driver.c
│       ├── adc_driver.c
│       ├── spi_driver.c
│       ├── i2c_driver.c
│       ├── eeprom_driver.c
│       ├── main.c
│       └── stm32f4xx_it.c
│
├── docs/
│   ├── gpio/
│   ├── exti/
│   ├── adc/
│   ├── uart/
│   ├── timer/
│   ├── pwm/
│   └── spi/
│
└── README.md
```

---

# Development Philosophy

1. **Register-Level Understanding:** Peripheral configuration is performed through direct register manipulation using CMSIS definitions.
2. **Modular Driver Design:** Each peripheral is implemented as a reusable driver with a structured API.
3. **Generalization:** Drivers are designed to support multiple pins, channels, peripherals, and configurations where applicable.
4. **Interrupt-Driven Design:** Interrupts and software buffers are used to handle asynchronous peripheral communication.
5. **Non-Blocking Applications:** Application logic is designed to avoid unnecessary blocking delays.
6. **Hardware Validation:** Drivers are tested on actual STM32F446RE hardware wherever applicable.
7. **Incremental Development:** Each peripheral is studied using the reference manual and datasheet before implementation.

# Current Progress

### Completed

- [x] GPIO Driver
- [x] EXTI Driver
- [x] UART Polling Driver
- [x] UART Interrupt-Driven TX/RX
- [x] UART TX/RX Ring Buffers
- [x] UART Callback Mechanisms
- [x] UART IDLE Line Detection
- [x] UART Command-Line Interface
- [x] SysTick-Based Timekeeping
- [x] Timer Driver
- [x] PWM Driver
- [x] Servo Control
- [x] ADC Driver
- [x] SPI Driver
- [x] I2C Driver
- [x] EEPROM Driver
- [x] Advanced Embedded C

### Pending / Future Development

- [ ] I2C hardware verification
- [ ] EEPROM hardware verification
- [ ] UART CLI documentation and demonstration evidence
- [ ] Advanced UART driver improvements
- [ ] SPI sensor interfacing
- [ ] I2C sensor integration
- [ ] I2C ACK polling and EEPROM read/write testing
- [ ] CAN driver and communication application
- [ ] DMA-based peripheral communication
- [ ] FreeRTOS integration
- [ ] Sensor data acquisition and data logging
- [ ] Advanced embedded applications

# Key Technical Skills Demonstrated

**Embedded Software:** Embedded C, modular programming, function pointers, callbacks, macros, conditional compilation, assertions, linking, and build systems.

**Microcontroller Architecture:** ARM Cortex-M4, STM32F4, CMSIS, memory-mapped registers, interrupt handling, NVIC.

**Peripheral Drivers:** GPIO, EXTI, UART, Timers, PWM, ADC, SPI, I2C, and EEPROM.

**Advanced Firmware Concepts:** Interrupt-driven communication, circular ring buffers, callback mechanisms, IDLE line detection, command parsing, and non-blocking application design.

**Hardware Debugging:** ST-LINK debugging, serial terminal testing, logic analyzer-based verification, and PulseView protocol decoding.

**Development Tools:** STM32CubeIDE, Git, and GitHub.

---

## Author

**Sai Gagan E**
B.Tech Electrical Engineering
Maulana Azad National Institute of Technology (MANIT), Bhopal

## Repository

[STM32F446 Register-Level Driver Library](https://github.com/saigagan03/stm32-driver-library)

This repository contains the source code, peripheral drivers, embedded applications, and hardware verification evidence developed throughout the project. Development is ongoing, with a focus on advanced communication protocols, real-time firmware, and practical embedded applications.
