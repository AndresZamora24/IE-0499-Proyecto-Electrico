# Measurement system inspired by the ATP process to verify the operation of integrated circuits used in Electronics Laboratory 

## Members

- Andrés Víquez Zamora  C28548
- Walther Barrantes Yan C31037

## Abstract

A measurement system inspired by the semiconductor industry's ATP (Assembly, Test, and Packaging) process, designed to help students verify the operation of the integrated circuits used in the electronics laboratory. The system has a modular architecture: a fixed Base Control Unit, built around an STM32F103 microcontroller and an OLED display, and interchangeable analog cartridges connected through spring-loaded connectors. Each cartridge measures a key parameter of the LM741 and LF353 op-amps (CMRR, offset voltage, gain, and input bias current), and an additional cartridge tests the LM555 timer. The base unit automatically identifies the connected cartridge, and INA114 instrumentation amplifiers condition the signals so the microcontroller can digitize them and display the results. The project involved analog design, LTspice simulation, embedded firmware, and PCB design in KiCad.




## Circuits design
The design of each circuit consists of two stages: parameter acquisition (as a voltage signal) and signal conditioning. The acquisition stage is based on Texas Instruments measurement methods as well as original designs. The most critical part is the amplification and conditioning stage, since it must make full use of the ADC's dynamic range while keeping the signal below the maximum voltage allowed on the STM32F103 analog input pins (3.3 V).

To size the gain of each stage, experimental tests were carried out in the laboratory on up to 20 units of each integrated circuit. The measured data were then fitted to a Gaussian (normal) distribution to estimate the realistic minimum and maximum values of each parameter. A 15% safety margin was added to these limits, so the gain could be designed to match real device behavior rather than worst-case datasheet values. For low-magnitude signals (in the millivolt range), the INA114BP precision instrumentation amplifier was used.
## Simulation
Circuit simulations were performed in LTspice, using the relevant manufacturer SPICE models and a custom component created for the INA114BP. To verify the conditioning stages, the input voltage range obtained from the Gaussian analysis was modeled as a sine wave whose minimum and maximum values matched the estimated parameter limits, so that the full expected range was swept in a single simulation.


## Firmware



## Results


## Documentation





