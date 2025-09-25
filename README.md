<!-- Please do not change this html logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Getting Started With the tinyAVR® Microcontroller Using the MCU Sample Kit 1

This repository contains an MPLAB® X project that demonstrates the basic feature of the LED Toggling and the Switch Press on the ATTINY1614 microcontoller (MCU) using the MCU Sample Kit 1. The LED toggles at regular intervals, and the toggling rate is displayed on the serial terminal through the USB-to-UART bridge.

## Related Documentation

This example is also available for the PIC18F Q71 microcontroller included in the MCU Sample Kit 1 at the following link:
- [Getting Started With the PIC18F Q71 Microcontroller Using the MCU Sample Kit 1](https://github.com/microchip-pic-avr-examples/pic18f26q71-mcu-sample-kit1-get-start-mplab-mcc)

More details and code examples on the PIC18F26Q71 can be found at the following links:

-   [ATTINY1614 Product Page](https://www.microchip.com/en-us/product/attiny1614?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08)
-   [ATTINY1614 Resources on Discover](https://mplab-discover.microchip.com/v2?dsl=ATTINY1614)

## Software Used
- [MPLAB X IDE v6.25](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08) or newer
- [MPLAB Code Configurator (MCC) Plugin v5.6.2](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08) or newer
- [MPLAB XC8 Compiler v3.10](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08) or newer
- [ATtiny_DFP 3.3.272](https://packs.download.microchip.com/) or newer


## Hardware Used
- [MCU Sample Kit 1](https://www.microchip.com/en-us/development-tool/BB37Z60A?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08) - tinyAVR_14P Breakout Board
<br><img src="images/mcu-sample-kit.png" width="500">
- [MPLAB PICkit™ 4 In-Circuit Debugger](https://www.microchip.com/en-us/development-tool/PG164140?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08) or any Programmers/Debuggers
<br><img src="images/pickit.png" width="300">
- USB-to-UART bridge
<br><img src="images/usb_to_uart.png" width="300">
- Resistor - 1 kΩ (LED current limiting)
<br><img src="images/1k_resistor.png" width="200">
- LED
<br><img src="images/LED.png" width="170">
- Switch
<br><img src="images/switch.png" width="250">
- Breadboard
<br><img src="images/breadboard.png" width="350">

## Concept
The system toggles the LED based on a time-out mechanism and displays the toggling frequency to the serial terminal through the USB-to-UART interface. The periodicity of the time-out will change from 500 ms to 1s, 2s, 4s, and back to 500 ms every time the user presses the switch on breadboard.

The LED toggling period is controlled by Real-Time Counter (RTC) peripheral. With every switch press, the period of RTC is updated to correspond to the selected time-out interval. 

To ensure reliable detection of switch presses, a debouncing mechanism is implemented to eliminate the unwanted inputs that can cause false triggers. An interrupt is generated on the negative edge of the switch input. After the interrupt occurs, a 20 ms delay is generated using the Timer/Counter Type A
 0 (TCA0). Once the TCA0 intterupt is triggered, the state of the switch is verified to determine if the pressed state is maintained.

## Setup
The following peripheral configurations are set up using MPLAB Code Configurator (MCC) Melody for the ATTINY1614:
1. TCA0:
    - Clock Select: System Clock/1024
    - Requested Period: 0.02s
    - Overflow Interrupt Enable: Enable

    <br><img src="images/tca0.png" width="500">
2. RTC:
    - Enable RTC: Enable
    - RTC Clock Source Selection: Internal 1kHz OSC
    - Period: 0.5s
    - Overflow Interrupt Enable: Enable

    <br><img src="images/rtc.png" width="500">
3. UART:
    - Requested Baudrate: 115200
    - Redirect Printf to UART: Enable

    <br><img src="images/uart.png" width="500">
4. Interrupt Manager:
    - Global Interrupt Enable: Enable

    <br><img src="images/interrupt_manager.png" width="500">
5. Prin Grid View:

    <br><img src="images/pin_grid_view.png" width="500">
6. Pins:

    <br><img src="images/pins.png" width="500">

## Hardware Setup 
- Place the MCU Sample Kit 1 (ATTINY1614 MCU) on the breadboard
- MPLAB PICkit 4 allows the In-Circuit Debugger/Programmer to be used for debugging and programming the application

<b>Note:</b> The MCU Sample Kit 1 (ATTINY1614 MCU) does not have a built-in debugger, so the MPLAB PICkit 4 is used for programming the application.
- Connect the MPLAB PICkit 4 to the programming header (J42) on the MCU Sample Kit 1 (ATTINY1614 MCU)
- Connect the MPLAB PICkit to the host PC
- Connect the user LED to pin PA4 and the switch to pin PA7 on the breadboard
- Establish the connection between the USB-to-UART bridge and the MCU Sample Kit 1 (ATTINY1614 MCU) on the breadboard using the following connections:

    - TX to PB3
    - RX to PB2
    - GND to GND
<br><img src="images/connection-diagram-background.png" width="800">

The figure below shows the assembly used for this project.

<br><img src="images/connection.png" width="500">



## Demo
- Open the [MPLAB Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_attiny1614&utm_content=attiny1614-mcu-sample-kit1-get-start-mplab-mcc-github&utm_bu=MCU08) terminal
- Identify the USB-to-UART bridge COM port and set the baud rate to 115200
- The LED toggles continuously on every time-out
- The default periodicity of the time-out is 500 ms
<br><img src="images/toggle-500ms.png" width="600">
- Press the switch to change the default periodicity of the time-out to 1s. Also, the LED toggling rate is displayed on the serial terminal
<br><img src="images/toggling.png" width="600">
- Every subsequent pressing of the switch changes the periodicity of the time-out to 1s, 2s, 4s, and back to 500 ms in cyclic order

<br><img src="images/demo.gif" width='600'>

## How to Program the Microcontroller
This section demonstrates how to use the MPLAB X IDE to program an AVR® device with an `Example_Project.X`. This is applicable to other projects, too.
1.  Connect the board to the PC.

2.  Open the `Example_Project.X` project in MPLAB X IDE.

3.  Set the `Example_Project.X` project as main project.
    <br>Right click the project in the **Projects** tab and click Set as Main Project.
    <br><img src="images/Program_Set_as_Main_Project.png" width="600">

4.  Clean and build the `Example_Project.X` project.
    <br>Right click the `Example_Project.X` project and select Clean and Build.
    <br><img src="images/Program_Clean_and_Build.png" width="600">

5.  Select PICkit in the Connected Hardware Tool section of the project settings:
    <br>Right click the project and click Properties.
    <br>Click the arrow under the Connected Hardware Tool.
    <br>Select PICkit (click SN), click **Apply** and then click **OK**.
    <br><b>Note:</b> Other PICkit versions can be used as well.
    <br><img src="images/Program_Tool_Selection.png" width="600">
    <br><b>Note</b>: Make sure to enable power from PICkit.
    <br><img src="images/Power_PICkit.png" width="600">
6.  Program the project to the board.
    <br>Right click the project and click Make and Program Device.
    <br><img src="images/Program_Make_and_Program_Device.png" width="600">

## Menu
- [Back to Top](#getting-started-with-the-tinyavr-microcontroller-using-the-mcu-sample-kit-1)
- [Back to Related Documentation](#related-documentation)
- [Back to Software Used](#software-used)
- [Back to Hardware Used](#hardware-used)
- [Back to Concept](#concept)
- [Back to Setup](#setup)
- [Back to Hardware Setup](#hardware-setup)
- [Back to Demo](#demo)
- [Back to How to Program the Microcontroller](#how-to-program-the-microcontroller)