# AD9833-STM32-HAL

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![STM32](https://img.shields.io/badge/STM32-F103C8-blue)
![HAL](https://img.shields.io/badge/library-HAL-green)

## English Version

This is an example program for AD9833 driver based on STM32 HAL Library.

**Hardware & Environment:**
- MCU: STM32F103C8T6
- IDE: MDK-ARM
- Library: STM32 HAL Library

**Pin Connection:**

| STM32F103C8T6 | AD9833 |
|---------------|--------|
| PA4 | FSYNC |
| PA5 | SCLK |
| PA7 | SDATA |
| 3.3V/+5V | VCC |
| GND | GND |

> **Note:** +5V power supply can generate waveforms more stably in most cases.

This example is written using MDK-ARM (Keil uVision5) to drive the AD9833 waveform generator. The HAL driver library (AD9833.h and AD9833.c) was ported from the standard library to adapt to future trends.

---

## 中文版本

这是基于STM32 HAL库的AD9833驱动示例程序。

**硬件与环境:**
- MCU：STM32F103C8T6
- 开发环境：MDK-ARM
- 库：STM32 HAL库

**接线定义：**

| STM32F103C8T6 | AD9833 |
|---------------|--------|
| PA4 | FSYNC |
| PA5 | SCLK |
| PA7 | SDATA |
| 3.3V/+5V | VCC |
| GND | GND |

> **注：** +5V供电在大部分情况下能更稳定地发生波形

本示例使用MDK-ARM（Keil uVision5）编写，用于驱动AD9833波形发生器。本HAL驱动库AD9833.h和AD9833.c由标准库移植而来，以适应未来趋势。