# Description

**Updated: 21/09/2025**

**Version: 1.0**

This repository is dedicated to the **STM32** development for the D-Race project, which is primarily responsible for controlling the vehicle’s actuators based on commands received from the ESP32.  

The setup used for this project was:  
- **Board:** *STM32 Nucleo L476RG*  
- **IDE:** *STM32CubeIDE v1.19*  

In addition to controlling the actuators, the STM32 also captures data from an accelerometer (ADXL345), controls a buzzer, and communicates with the ESP32 via I²C and SPI. All components run together in a **FreeRTOS**-based solution.

# Authors

This project exists thanks to the dedication of the team members listed below. All that was accomplished is without a doubt the result of their talent and commitment.

![Team Photo](./doc/Group.png)

# Requirements

- **Git**
- **STMicroelectronics Account** (sign up at [my.st.com](https://www.st.com/content/st_com/en/user-registration.html?referrer=https%3a%2f%2fwww.st.com%2fcontent%2fst_com%2fen.html))  
- **STM32CubeIDE** (preferably version 1.19)  
- **Knowledge of C and RTOS**

# Setup and Git

1. After installing **STM32CubeIDE** and logging into your account, clone this repository into your STM32CubeIDE workspace:

```bash
git clone git@gitlab.ecole.ensicaen.fr:lima-de-medeiros/d-race-stm32.git
```

2. Open the **STM32CubeIDE**

2. Import the project via:  
   `File > Import > General > Existing Projects into Workspace`

3. Rename the project folder. By default, GitLab clones the repository as `d-race-stm32`. However, with this name the `.ioc` file cannot be opened correctly. Rename the folder to `D_Race_STM32`.

4. After modifying the project, verify that you are in the correct directory by running `git status` and checking the list of changed files.

# General Architecture

![General Architecture](./doc/General_STM32.png)

# Hardware Architecture

This project uses the **STM32 Nucleo-L476RG** board. The pins used in this project are shown in the figure below:

![STM32 pinout](doc/stm32_pinout.svg)

# Software Architecture

The FreeRTOS-based solution uses separate tasks to execute different parts of the D-Race system. To avoid relying on shared variables protected by mutexes, message queues were implemented to distribute data from the communication task to the other tasks.

![task scheme](doc/Tasks_scheme.svg)

## Start Tasks

Before the kernel starts, all resources—such as message queues, semaphores, mutexes, and defined tasks—**must** be initialized. To centralize and simplify this process, the `start_task()` function was created. It is implemented in the `start_tasks.c` file under `./Core/Src/Tasks/`.

> **Note 1:** In `main()`, this function **must** be called before `osKernelStart()`, otherwise the tasks will not run.  

> **Note 2:** It is recommended to verify the return values of all functions to ensure that resources and tasks are initialized correctly.

## Timer configuration and PWM Generation

The car propulsion and steering systems require an RC signal, which is based on a **50 Hz PWM (Pulse Width Modulation)** signal. The pulse width ranges from **1 ms to 2 ms** to control the motor.  

To generate this frequency, a clock divider is implemented using a timer. The STM32L476RG operates with an oscillator frequency of $f_{osc} = 80\,\text{MHz}$, while the target PWM frequency is $f_{PWM} = 50\,\text{Hz}$.  

Thus, the timer must count up to:  

$$
\frac{f_{osc}}{f_{PWM}} = \frac{80 \times 10^{6}}{50} = 1.6 \times 10^{6}
$$

Since the timer is **16-bit** (maximum count = 65,535), a **prescaler is required** to extend the counting range. The prescaler divides the input clock $f_{osc}$, and the timer increments by 1 at each prescaler tick. To maximize resolution, a **larger period value** is preferred, providing finer control over the duty cycle.  

For this project, the configuration is:  
- **Prescaler (PSC)**: 40 → i.e., $PSC = 39$ (since counting starts at 0)  
- **Timer period (ARR)**: 40,000 → i.e., $ARR = 39,999$  

With this setup, the timer counts **40,000 cycles** after every **40 prescaler ticks**,  
resulting in the desired PWM frequency of **50 Hz**.

## Task Speed Control

The **backward/brake and forward trigger values** are received from a message queue. This task then **sets the PWM pulse width** to control both **motor speed and rotation direction**.  

To ensure **smooth acceleration and deceleration**, an **acceleration ramp** is implemented as follows:  

1. **Gradual speed adjustments**  
   - The difference between the **target duty cycle** and the **current duty cycle** is evaluated.  
   - If the difference **exceeds** `MAX_SPEED_STEP`, the duty cycle is adjusted by `MAX_SPEED_STEP` toward the target.  
   - If the difference is **smaller**, the duty cycle is directly updated to the target (for controlled deceleration).  

2. **Fixed update interval**  
   - A **16 ms delay** is applied between adjustments to maintain consistent ramp behavior.  

This approach prevents abrupt speed changes while maintaining responsive control.

## Task Direction Control

The mechanical steering system uses a **servo motor controlled by an RC signal**, where the **neutral position corresponds to a 1.5 ms pulse**.  
By adjusting the pulse width:  
- **Shorter pulses** turn the car left  
- **Longer pulses** turn the car right  

The system receives a **normalized steering command** (ranging from **-1.0 to 1.0**) from the message queue (sent by the decode task). This value is then **linearly mapped** to the servo’s pulse width, and **clamped between `SERVO_MIN_VALUE` and `SERVO_MAX_VALUE`** (determined empirically).  

> **Note 1:** This task runs with **higher priority** to ensure **low-latency steering response**.  
> Otherwise, left/right turn commands may suffer from **noticeable delay**.

## Task Robotic Arm Control

The system receives the **right stick X/Y axis values** and **button state** from a message queue.  
When the button is pressed, the arm **immediately resets to its rest position**.  

When the button is **not pressed**:  
- The **X and Y axis inputs** are processed  
- Each servo moves to a position **proportionally scaled to its axis value**  
- A **10 ms delay** between adjustments creates a **smooth movement ramp**, preventing abrupt servo transitions  

> **Note 1:** Similar to steering control, all arm servo movements are **constrained by empirically determined limits** (`ARM_SERVO_MIN/MAX`) to prevent mechanical stress.

 
## Task Telemetry

For future development, some control system techniques can be implemented. As a first step, the group decided to add telemetry: an **ADXL345 accelerometer** was integrated to capture acceleration values along the **X, Y, and Z axes**. With these values, it becomes possible to estimate other quantities such as **velocity** and **displacement**.

### I²C Communication

I²C communication is used both to configure and read data from the accelerometer, as well as to send telemetry data to the ESP32. The STM32 is configured as the **I²C master** and is responsible for managing the entire I²C bus.  

Data read from the **ADXL345** (device address `0x53`) is stored in a `telemetryFrame_t` structure, which is then sent to the **ESP32** (device address `0x54`).

```c
typedef struct telemetryFrame{
    uint16_t accel_x;
    uint16_t accel_y;
    uint16_t accel_z;
}telemetryFrame_t;
```

### ADXL345 Sensor

The **ADXL345** is a 3-axis accelerometer module. After connecting it, some configurations must be set, such as data resolution and output range.  

To simplify this process, helper functions were developed to send addresses and data to the configuration registers.  

Calling `ADXL345_Init()` before starting the task loop configures the module. This function internally calls specialized read and write functions.

---

```c
static HAL_StatusTypeDef ADXL345_ReadRegister(uint8_t reg, uint8_t *value);
```

**Parameters:** 

- **`reg`**(`uint8_t`): Register address
- **`value`**(`uint8_t *`): Register output data

---

```c
static HAL_StatusTypeDef ADXL345_WriteRegister(uint8_t reg, uint8_t value);
```

**Parameters:**

- **`reg`**(`uint8_t`): Register address
- **`value`**(`uint8_t`): Register input value

For this project, the module was configured with a range of $\pm 2g$ and full resolution. For more details about register configuration, refer to the [ADXL345 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/adxl345.pdf).

### Task loop

The task loop reads the accelerometer data and sends it to the ESP32 every **10 ms**.  

```c
HAL_StatusTypeDef ADXL345_ReadAcceleration(uint16_t *x, uint16_t *y, uint16_t *z)
```

In this function, the three parameters correspond to the acceleration values along the X, Y, and Z axes.

## Task SPI Communication 

This task handles **SPI communication with the ESP32**, following the process below:  

1. **Buffer initialization**: Random values are sent to the ESP32 to fill the SPI buffer.
2. **Data reception**: All received data is forwarded to the decode task via a message queue.

> **Note 1:** The STM32 operates in **SPI slave mode**.  

> **Note 2:** **DMA (Direct Memory Access)** is enabled to:  
> - **Offload the CPU** from peripheral-to-memory transfers  
> - **Prevent interrupt-related issues** during high-speed data transfers  
> - **Improve system responsiveness** by eliminating manual data copying

## Decode Task

The **decode task** acts as a **command router** that:  

1. Receives **raw joystick commands** via SPI communication.  
2. **Forwards only the relevant parameters** to each subsystem through dedicated message queues.

## Buzzer Task

This task makes the buzzer play a simple melody when the *Y* button is pressed.  

> **Note 1:** Depending on the controller, the button mapping may vary.  

For this purpose, Pulse-Width Modulation (PWM) is used to generate a waveform at a given frequency, which the external buzzer converts into a single note.

To generate a given frequency $f_{PWM}$, the following formula is used:

$$
f_{PWM} = \frac{f_{SYSCLK}}{(Prescaler + 1)(ARR + 1)}
$$

where:  
- **$f_{SYSCLK}$** → System clock frequency  
- **Prescaler** → Value used to divide the system clock  
- **ARR** (Auto-Reload Register) → Determines the PWM period

It follows that, for a given prescaler (in our case, **Prescaler = 5**), a series of ARR values can be mapped to different frequencies, generating the musical notes. This mapping is implemented in the `enum buzzer_notes_t` defined in the `buzzer.h` file.  

The capture/compare register associated with the selected PWM channel is then set to **ARR/2**, ensuring a duty cycle of 50%.

After this, playing music simply involves assigning values to the ARR to produce specific frequency waveforms corresponding to musical notes, along with their time intervals.

On [this link](https://github.com/robsoncouto/arduino-songs) you will find a repository that already contains many songs written for Arduino, as well as the code used to play them, which served as the basis for our implementation.

We chose to play a famous Brazilian song by *Os Barões da Pisadinha*: *Já que me ensinou a beber*, available on [YouTube](https://www.youtube.com/watch?v=FhNvvJ41wN8).

## Horn Task

This task plays a horn sound when the **X** button is pressed.  
(It uses the same buzzer, driving it at a fixed frequency for a short duration.)

> **Note 1:** Button mapping may vary depending on the controller.

This task is very similar to the previous one [1](#orgbb48f4b) in how the buzzer is activated. The difference is that, instead of playing a sequence of notes and intervals, a single note is played twice to mimic a horn sound 😉.

## Stack and Heap Overflow

To enable detection of stack and heap overflows, the macros `configCHECK_FOR_STACK_OVERFLOW` and `configUSE_MALLOC_FAILED_HOOK` were set to `1` in the `FreeRTOSConfig.h` file located at `./Core/Inc/`.

These flags enable the use of callback functions that are triggered in such cases. For this purpose, two functions were added to the `start_tasks.c` file (`./Core/Src/Tasks/`):

```c
void vApplicationStackOverflowHook(TaskHandle_t xTask, signed char *pcTaskName);

void vApplicationMallocFailedHook(void);
```

These functions print "Stack Overflow!" and "Heap Overflow!" via UART, respectively. Therefore, it is important to monitor the serial console output during debugging. In any case, if the system reaches one of these situations, it becomes blocked in an infinite loop.

> **Note 1:** A **stack overflow** can occur when a function stores too many variables or **contexts**, for example through **deep recursion**.  

> **Note 2:** A **heap overflow** can occur as the project grows in the **number of tasks** and dynamic memory allocations.

## Bugs & Improvements
- On the STM32, both the music and horn are triggered twice because the same button press is read twice.  

> **Note 1:** Although this issue could be handled directly on the STM32, it is considered better practice to address it at the application level.