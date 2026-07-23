# Adaptive Delta Modulation using Arduino Nano

An implementation of **Adaptive Delta Modulation (ADM)** using an **Arduino Nano**. The input signal is encoded using an adaptive step-size algorithm, and the reconstructed output is amplified and played through an **8 Ω speaker**.

## Components Used

- Arduino Nano
- Audio Amplifier IC
- 8 Ω Speaker
- Analog Input Source
- Breadboard
- Jumper Wires
- USB Power Supply

## Working

- The Arduino samples the analog input signal.
- Each sample is compared with the reconstructed signal.
- A 1-bit output is generated based on the comparison.
- The step size is adjusted automatically according to the input signal.
- The reconstructed output is sent to the amplifier.
- The amplified signal is played through the 8 Ω speaker.

## Features

- Adaptive step-size control
- Arduino Nano implementation
- Real-time audio output
- Reduced slope overload distortion compared to basic Delta Modulation

## Applications

- Digital Communication
- Audio Signal Processing
- Embedded Systems
- Communication Systems Laboratory

## Author

Bhavay Grover
