# FreeRTOS Temperature-Based Motor Control System 

A professional embedded system implementation using **FreeRTOS** on the **ATmega169PA** microcontroller. This project demonstrates real-time task orchestration, inter-task communication via Queues, and resource protection using Mutexes.

# Project Overview
This system is designed to monitor ambient temperature using an **LM35 sensor** and control a DC motor accordingly. It features a high-priority **Manual Override** via a physical push button, allowing users to stop the motor regardless of the temperature reading. All system states and readings are logged in real-time via **UART**.

# Key Features
- **Real-time Multitasking:** Managed by FreeRTOS scheduler with prioritized tasks.
- **Inter-Task Communication:** Uses a `Queue` to pass motor state commands between logic and execution tasks.
- **Concurrency Control:** Implements a `Mutex` to ensure synchronized access to the UART peripheral, preventing message corruption.
- **Memory Optimized:** Custom lightweight UART printing library (no `sprintf`) to fit within the 1KB SRAM of the ATmega169PA.
- **Debounced Input:** Software debouncing for the push button to ensure reliable override triggering.

# System Architecture
The system is divided into three main tasks:
1.  **Temperature Task (Priority 2):** Periodic sampling of the LM35 sensor. Triggers `MOTOR_ON` if Temp > 25°C.
2.  **Button Task (Priority 3 - Highest):** Monitors the override button. When toggled, it sends a high-priority stop command and flags the system to ignore temperature logic.
3.  **Motor Control Task (Priority 2):** Listens to the Queue and executes physical motor movements (Forward/Stop) via an **L293D** Driver.

# Hardware Setup
| Component | Connection Pin |
| :--- | :--- |
| **Microcontroller** | ATmega169PA |
| **LM35 Temperature Sensor** | ADC0 (PF0) |
| **Push Button** | PD2 (Internal Pull-up) |
| **L293D Motor Driver (IN1/IN2)** | PB0 / PB1 |
| **UART Interface** | 9600 Baud (PE0/PE1) |

# Software Stack
- **IDE:** Atmel Studio / Microchip Studio
- **OS:** FreeRTOS Kernel
- **Language:** Embedded C
- **Simulation:** Proteus 8 Professional

## 📥 Installation & Build
1.  Clone the repository:
    ```bash
    git clone https://github.com/yourusername/FreeRTOS-Motor-Control.git
    ```
2.  Open the project in **Atmel Studio**.
3.  Ensure `F_CPU` is defined as `8000000UL` in Project Symbols.
4.  Verify FreeRTOS Source files (`tasks.c`, `queue.c`, `list.c`, `port.c`, `heap_1.c`) are included in the solution.
5.  Build the solution to generate the `.hex` file.
6.  Load the `.hex` file into the ATmega169PA in your Proteus schematic.

## 📝 Author
**Software & Computer Engineer**
*Graduate of the Digital Egypt Pioneers Initiative (DEPI)*
*Specialist in Embedded Systems and Vibe Engineering.*

---
*Note: This project was developed as part of advanced lab training in digital control systems.*
