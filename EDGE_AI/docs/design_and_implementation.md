[Click here](../README.md) to view the README.

## Design and implementation

The design of this application is minimalistic to get started with code examples on PSOC&trade; Edge MCU devices. All PSOC&trade; Edge E84 and E846 MCU applications have a dual-CPU three-project structure to develop code for the CM33 and CM55 cores. The CM33 core has two separate projects for the secure processing environment (SPE) and non-secure processing environment (NSPE). A project folder consists of various subfolders, each denoting a specific aspect of the project. The three project folders are as follows:

**Table 1. Application projects**

Project | Description
--------|------------------------
*proj_cm33_s* | Project for CM33 secure processing environment (SPE)
*proj_cm33_ns* | Project for CM33 non-secure processing environment (NSPE)
*proj_cm55* | CM55 project

<br>

In this code example, at device reset, the secure boot process starts from the ROM boot with the secure enclave (SE) as the root of trust (RoT). From the secure enclave, the boot flow is passed on to the system CPU subsystem where the secure CM33 application starts. After all necessary secure configurations, the flow is passed on to the non-secure CM33 application. Resource initialization for this example is performed by this CM33 non-secure project. It configures the system clocks, pins, clock to peripheral connections, and other platform resources. It then enables the CM55 core using the `Cy_SysEnableCM55()` function and the CM55 core is subsequently put to DeepSleep mode.

In the CM33 non-secure application, the clocks and system resources are initialized by the BSP initialization function. The retarget-io middleware is configured to use the debug UART, and the GPIO interrupt for User Button 1 is initialized and then the interrupt callback is registered. 

A GPIO interrupt is used to wake the CPU from deepsleep mode. The USER LED1 is connected to an output pin and it is used for indicating the current state of the CPU. A blinking USER LED1 indicates that the CPU is active. After four successive blinks, the CPU is instructed to enter into deepsleep mode. The USER LED1 stops blinking and stays OFF to indicate that the CPU is in deepsleep mode.

It is configured to generate an interrupt when the switch/user button is pressed. The interrupt triggers the following two actions:

- Generates a signal that wakes the CPU from deepsleep mode

- Executes an ISR

When the ISR is executed, a flag is updated, which is used to change the rate at which the USER LED1 blinks. Every press of the USER BTN1 switches between these two blinking intervals for USER LED1.

As CM33, CM55, and System SRAM (SoCMEM) enters into deepsleep mode, the device enters into system deepsleep mode. So the GPIO interrupt also wakes the device from system deepsleep.

<br>