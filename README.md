# D-Race-STM32

## 1. Setup and GIT

## 2. Team Presentation

## 3. General Architecture

## 4. Hardware Architecture

This project uses `STM32 NUCLEO 476RG`. The pins used in this project are shown in the figure below: 
![STM32 pinout](doc/stm32_pinout.svg)

## 5. Software Architecture

The FreeRTOS-based solution uses different tasks to execute multiple parts of D-Race system. To avoid using shared variables protected by mutexes, we implemented message queues to distribute data from communication task to the others. 

![task scheme](doc/Tasks_scheme.svg)

### 5.1. Start Tasks

Before kernel starts, all resources such as message queues, semaphores and mutexes as well as defined tasks **must** be initialized.

The `start_task()` function was created to **centralize and simplify** this operation. It is located in the `start_tasks.c` file under `./Core/Src/Tasks/`.

> **Note 1:** In `main()`, this function **must** be called before `osKernelStart()`, otherwise the tasks will not be executed.

> **Note 2:** It is recommended to verify all function's return values to ensure all resources and tasks initialized correctely.

### 5.2. Timer configuration and PWM Generation

The car propulsion and steering systems require an RC signal, which is based on a **50Hz PWM (Pulse Width Modulation)** signal with pulse ranging from 1ms to 2ms to control the motor. To achieve at this frequency, we implement a clock divider using the timer. The STM32L476RG operates in an oscillator frequency of $f_{osc} = 80MHz$, while the target PWM frequency is $f_{PWM}=50Hz$. The timer must therefore count up to : $$\frac{f_{osc}}{f_{PWM}} = \frac{80MHz}{50Hz} = 1.6M$$

Since the timer is **16-bit** (max count = 65,535), a **prescaler is mandatory** to extend the counting range. The prescaler operates at $f_{osc}$ and increments the timer by 1 each time it overflows. To maximize timer resolution, we prioritize a **larger period value** for finer control.

For this project, we configured:
- **Prescaler (PSC)**: 40 (i.e., **$PSC = 39$**, since counting starts at 0).
- **Timer period**: 40,000 (i.e., **$Period = 39,999$**).
This setup ensures the timer counts **40,000 cycles** after every **40 prescaler overflows**, achieving the desired 50 Hz frequency.

### 5.3. Task Speed Control

The **backward/brake and forward trigger values** are received from a message queue. This task **sets the PWM pulse width** to control both **motor speed and direction**.

To **ensure smooth acceleration/deceleration**, an **acceleration ramp** is implemented with:
1. **Gradual speed adjustments**:
   - The difference between the **target duty cycle** and **current duty cycle** is checked.
   - If the difference **exceeds** `MAX_SPEED_STEP`, the duty cycle is **incremented** by `MAX_SPEED_STEP`.
   - If the difference is **smaller**, the duty cycle is **decremented** by `MAX_SPEED_STEP` (for controlled deceleration).
2. **Fixed update interval**: A **16 ms delay** between adjustments to maintain consistent ramp behavior.

This approach **eliminates abrupt speed changes** while ensuring responsive control.

### 5.4. Task Direction Control

The mechanical steering system consists of a **servo motor controlled by an RC signal**, where the **neutral position corresponds to a 1.5 ms pulse**. Adjusting the pulse width—**shortening it turns the car left**, while **lengthening it turns the car right**.

The system receives a normalized steering command (ranging from **-1.0 to 1.0**) from the message queue (sent by the decode task). This value is then **linearly mapped** to the servo’s pulse width, **clamped between `SERVO_MIN_VALUE` and `SERVO_MAX_VALUE`** (determined empirically).

> **Note 1:** This task uses a **higher priority** to ensure **low-latency steering response**. Without it, left/right turn commands experience **noticeable delay**.

### 5.5. Task Robotic Arm Control

The system receives **right stick X/Y axis values and button state** from a message queue. When the button is pressed, the arm **immediately resets to its rest position**.

When the button is **not pressed**:
- The **X and Y axis inputs** are processed
- Each servo moves to a position **proportionally scaled by its axis value**
- A **10ms delay** between adjustments creates a **smooth movement ramp**, preventing abrupt servo transitions

> **Note:** Similar to direction control, all arm servo movements are **constrained by empirically determined limits** (stored as `ARM_SERVO_MIN/MAX` constants) to prevent mechanical stress.

 
### 5.6. Task Telemetry

For the future, some control systems technics can be implmented. So the group decided to implement some telemetry, in fact, we added a ADXL345 sensor to capture acceleration value in x,y and z axis. With these values, it is possible to recover other data such as velocity and displacement.

#### 5.6.1. I²C Communication

I²C communication is used to configure and read data from accelerometer as well as send data to ESP32. STM32 is set as master and is responsible to administrate all the I²C network. Data read from the ADXL345 (in address 0x53) is stored into a `elemetryFrame_t` and the it is send to the ESP32 (address 0x54). 

```c
typedef struct telemetryFrame{
    uint16_t accel_x;
    uint16_t accel_y;
    uint16_t accel_z;
}telemetryFrame_t;
```

#### 5.6.2. ADXL345 Sensor

The ADXL345 is a 3-axis accelerometer module. After its connetion, it is necessary to set some configurations such as data resolution and output range. 

For this, some functions were developed to easily send the address and data to the configuration registers. 

Calling `ADXL345_Init()` before task loop will configure the module. This function calls some specialized read and write functions. 

```c
static HAL_StatusTypeDef ADXL345_ReadRegister(uint8_t reg, uint8_t *value);
```

**Parameters:** 

- `reg` Register address
- `value` Register output data

```c
static HAL_StatusTypeDef ADXL345_WriteRegister(uint8_t reg, uint8_t value);
```

**Parameters:**

- `reg` Register address
- `value` Register input value

For this project the module was configured with $\pm2g$ of range and full resolution. For more information about register configuration, you should visit [ADXL345 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/adxl345.pdf).

#### 5.6.3. Task loop

Task loop reads the accelerometer data and then send it to the ESP32 module each 10ms.

```c
HAL_StatusTypeDef ADXL345_ReadAcceleration(uint16_t *x, uint16_t *y, uint16_t *z)
```

in this function, these three parameters corresponds to the acceleration in `x`, `y` and `z` axis.


### 5.7. Task SPI Communication 

This task handles **SPI communication with the ESP32**, implementing the following process:
1. **Buffer initialization**: Random values are sent to the ESP32 to fill the SPI buffer
2. **Data reception**: All received data is forwarded to the decode task via a message queue

> **Note 1:** The STM32 is in slave mode to the SPI communication

> **Note 2:** DMA (Direct Memory Access) is enabled to:
> - **Offload CPU** from peripheral-to-memory transfers
> - **Prevent interrupt-related issues** during high-speed data transfer
> - **Improve system responsiveness** by eliminating manual data copying 
### 5.8. Decode Task

The **decode task** acts as a **command router** that:
1. Receives **raw joystick commands** via SPI communication
2. **Selectively forwards** only the required parameters to each subsystem through dedicated message queues.

### 5.9. Stack and heap overflow

## 6. Debug

## 7. Improvements

## 8. Bugs