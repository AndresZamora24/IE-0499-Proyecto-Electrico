# Proyecto Eléctrico: Sistema de medición inspirado en el proceso ATP para verificar el funcionamiento de los circuitos integrados usados en las Prácticas de Laboratorio 1 y 2


## Integrantes

- Andrés Víquez Zamora   C28548
- Walther  Barrantes Yan C31037

## Resumen

A measurement system inspired by the semiconductor industry's ATP (Assembly, Test, and Packaging) process, designed to help students verify the operation of the integrated circuits used in the electronics laboratory. The system has a modular architecture: a fixed Base Control Unit, built around an STM32F103 microcontroller and an OLED display, and interchangeable analog cartridges connected through spring-loaded connectors. Each cartridge measures a key parameter of the LM741 and LF353 op-amps (CMRR, offset voltage, gain, and input bias current), and an additional cartridge tests the LM555 timer. The base unit automatically identifies the connected cartridge, and INA114 instrumentation amplifiers condition the signals so the microcontroller can digitize them and display the results. The project involved analog design, LTspice simulation, embedded firmware, and PCB design in KiCad.




## Diseño del circuito



## Simulación

Las simulaciones fueron realizadas utilizando LTspice.

Los archivos correspondientes pueden encontrarse en la carpeta
`Simulation/`.

## Firmware



## Resultados



## Documentación





