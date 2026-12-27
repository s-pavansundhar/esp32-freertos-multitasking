# ESP32 FreeRTOS Multitasking Visualisation System

**Name:** S Pavan Sundhar
**Class/Batch:** 1 OCT 2026

## Simulation
[Open the Wokwi project](https://wokwi.com/projects/481480796367038465)

## Objective
To demonstrate how FreeRTOS runs multiple tasks on an ESP32, each with its own delay and priority.

## What is an RTOS?
A Real-Time Operating System (RTOS) is a small operating system for microcontrollers. Its scheduler decides which task runs and when, so several jobs can share one processor and still meet their timing.

## What is a Task?
A task is an independent function that runs in an endless loop under the scheduler. When it calls vTaskDelay(), it waits without blocking the other tasks.

## Task Design
| Task | Activity | Interval | Priority |
|------|----------|----------|----------|
| Task 1 - LED Task | Toggle LED 1 (pin 2) | 500 ms | 2 |
| Task 2 - Status Task | Toggle LED 2 (pin 4) | 1000 ms | 2 |
| Task 3 - Monitor Task | Print status over serial | 2000 ms | 1 |

## Circuit Connections
- ESP32 pin 2 to resistor, resistor to red LED anode, LED cathode to GND
- ESP32 pin 4 to resistor, resistor to green LED anode, LED cathode to GND

## Expected Output
LED 1 blinks every 500 ms, LED 2 blinks every 1 second, and the Serial Monitor prints "Task 3: System is running" with a count every 2 seconds.

## Result
The simulation ran as expected. Both LEDs blinked at their own rates, and the Serial Monitor printed the status message every 2 seconds with an increasing count (Count: 1, 2, 3, 4). See the screenshot in this repository.

## Observation
All three tasks made progress at the same time. While one task was waiting in vTaskDelay(), the other tasks kept running, so the LEDs and the serial output never blocked each other. This shows that the FreeRTOS scheduler runs independent tasks concurrently, each on its own delay.
I also changed the delay of Task 1 (LED 1) from 500 ms to 250 ms using vTaskDelay(pdMS_TO_TICKS(250)) and ran the simulation again. LED 1 then toggled four times as often as LED 2, which still toggled every 1 second. The Serial Monitor still printed every 2 seconds. Changing one task's delay did not affect the other tasks.

## Files
- main.ino - source code
- Simulation screenshot showing both LEDs and the Serial Monitor output
