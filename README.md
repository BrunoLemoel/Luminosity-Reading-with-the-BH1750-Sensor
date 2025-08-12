# Luminosity-Reading-with-the-BH1750-Sensor
Connected to the Pico W via I2C. It automatically detects the sensor, reads lux values, and classifies light intensity. Ideal for automation, environmental monitoring, and educational projects.  Features:  I2C Communication  Automatic Sensor Detection  Classification of Light Levels  Serial Output or Data Logging.


![20250731_214606](https://github.com/user-attachments/assets/ab2f1ca3-04bf-40c5-9cb3-9d1789b9229e)


## Applications

- Didactics (teaching sensors and microcontrollers)
- Home automation
- Environmental monitoring
- Any context requiring accurate ambient light measurement

## Project Features

- **Automatic detection** of the sensor's I2C address (LOW: 0x23, HIGH: 0x5C)
- **Sensor initialization** and configuration for high-resolution continuous mode
- **Periodic reading** of luminosity values (lux)
- **Light level classification**: interprets the read value and categorizes it into ranges such as "Total Darkness", "Indoor Environment", "Direct Sun", etc.
- **Error handling**: detects communication failures and guides the user on possible causes and solutions, in addition to automatically attempting reconnection

## Basic Code Structure

1. **Library Inclusion**
Uses standard C libraries, Pico SDK, and I2C hardware to support communication and peripheral control.

2. **Defining Constants**
Defines SDA (GPIO 0) and SCL (GPIO 1) pins, bus frequency (400kHz), BH1750 commands, and their possible addresses.

3. **I2C Bus Initialization**
`init_i2c()` function: configures the hardware, defines pins, enables pull-up resistors, and initializes the peripheral.

4. **Sensor Detection and Initialization**
`detect_bh1750()` function: attempts to communicate at two possible addresses; if successful, records the address.
`init_bh1750()` function: sends commands to turn on, reset, and configure the sensor.

5. **Luminosity Reading**
`read_luminosity()` function: reads data from the sensor and converts it to lux using the default conversion factor.

6. **Light Level Classification**
`classify_light_level()` function: interprets and categorizes the lux value into different light intensity ranges.

7. **Main Loop**
After initialization, it runs in a continuous loop, reading and printing the luminosity value every second. If the sensor is not detected, it continuously attempts to reconnect.


<img width="1010" height="334" alt="Luminosidade" src="https://github.com/user-attachments/assets/5b9a4fa4-9eb7-427d-b95e-af0b455826be" />


## Error Handling and Expected Results

- The system prints luminosity values in lux in real time.
- In case of a communication error, it instructs the user to check connections, power supply, and pull-up resistors.
- Automatically attempts to reconnect if the sensor is not detected.

### Possible Problems

- Missing pull-up resistors
- Improper connections
- Insufficient power supply
- Damaged sensor

## Conclusion

The project presents a robust and educational solution for measuring luminosity using the BH1750 on the Raspberry Pi Pico W. It can be expanded to applications such as automatic lighting systems, IoT integration, or environmental control. The code is modular, with clear documentation of the steps, technical justifications, and care taken to ensure reliability and scalability.
