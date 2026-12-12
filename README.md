# StudyGlow - Smart Moodlight

## 1. Project Introduction

StudyGlow is an interactive smart moodlight designed to help students monitor their study environment.

It uses an Arduino UNO, a light sensor, an ultrasonic distance sensor, a joystick and an RGB LED.

In automatic mode, the LED changes colour depending on the surrounding light level and the distance of nearby objects. In manual mode, the user can choose the LED colour using the joystick.

A Node-RED dashboard displays real-time measurements, live statistics, the current LED colour and the operating mode. It also allows the user to adjust the light and distance thresholds and reset the statistics.

StudyGlow helps students better understand their study environment through visual feedback and real-time data.

## 2. Tier

Tier 2.

StudyGlow uses three inputs, including a joystick that was not used in class, and supports two-way communication between Arduino and Node-RED.

## 3. Live Statistics

StudyGlow calculates and displays live statistics for both the ambient light level and the distance of nearby objects.

The ambient light level is measured using raw analog readings (ADC values from 0 to 1023), while the distance is measured in centimetres (cm).

- **Minimum:** Shows the lowest recorded value.
- **Maximum:** Shows the highest recorded value.
- **Minimum and maximum timestamps:** Show when the lowest and highest values were recorded.
- **Moving average (10 readings):** Calculates the average of the last 10 readings to reduce the effect of sudden changes.
- **Trend indicator:** Shows whether the measurements are increasing, decreasing or remaining stable.
- **Threshold events:** Counts events related to the configured thresholds.
- **Time above threshold:** Shows the total time, in seconds, during which the measurements are above their respective thresholds.

These statistics help students understand how their study environment changes over time, identify changes in lighting and monitor the distance of nearby objects.

The dashboard also includes a Reset Statistics button, which allows the user to start a new monitoring session without changing the thresholds or operating mode.

## 4. How to Run the Project

### Hardware

- Arduino UNO
- LDR (light sensor)
- Ultrasonic distance sensor
- Joystick
- RGB LED
- Breadboard
- Resistors
- Jumper wires
- USB cable
  
### Wiring Diagram

The wiring diagram and photos of the physical setup are available in the docs folder.

In Tinkercad, the joystick is represented by two potentiometers for the X and Y axes and a pushbutton. The physical project uses a joystick module.

The circuit was tested both physically and in Tinkercad. During simulation, the light threshold was temporarily adjusted to verify the green LED behaviour because of difficulties obtaining intermediate light readings.
### Software

- Arduino IDE
- Node-RED

### Libraries

No additional Arduino libraries are required. The project uses standard Arduino functions provided by the Arduino IDE. 

### COM Port

During development and testing, the Arduino UNO was connected to COM6 with a baud rate of 9600.

The COM port may be different on another computer. The correct port can be found in Arduino IDE under Tools > Port.

The same COM port and baud rate must be configured in Node-RED to establish serial communication.

### Additional Node-RED Nodes

- @flowfuse/node-red-dashboard (1.38.0)
- node-red-node-serialport (2.1.0)
- node-red-dashboard (3.6.6)

The complete list of installed packages is available in [installed-nodes.txt](node-red/installed-nodes.txt).

StudyGlow uses Dashboard 2.0 for its user interface and serial port nodes for communication with Arduino.

### Running Instructions

1. Connect the hardware components according to the wiring diagram available in the docs folder.
2. Connect the Arduino UNO to the computer using a USB cable.
3. Open StudyGlow.ino in Arduino IDE.
4. Select Arduino UNO and the correct COM port.
5. Compile and upload the sketch to Arduino.
6. Close the Arduino Serial Monitor to avoid serial port conflicts.
7. Start Node-RED by typing `node-red` in the command prompt.
8. Open `http://localhost:1880` in a web browser.
9. Install the additional Node-RED packages listed above.
10. Import the flows.json file from the node-red folder.
11. Configure the serial port to match the Arduino COM port and set the baud rate to 9600.
12. Click Deploy and open the StudyGlow dashboard.
13. Use the Live Monitoring page to view sensor readings, operating mode, LED colour and adjust the thresholds.
14. Use the Statistics page to view and reset the live statistics.

## 5. Process & Reflection

### Plan vs. Actual Progress

My initial plan was to test each hardware component individually before combining them into a single system. After completing the hardware tests, I planned to develop the Arduino program, connect it to Node-RED and create the dashboard.

I followed this plan, but the implementation was more time-consuming than I expected. Each component required individual testing before being integrated into the final system. I also used GitHub throughout the development process to keep track of my progress and changes.

### Biggest Problem and Solution

One of my biggest challenges was working with Node-RED, especially implementing the live statistics and establishing two-way communication with Arduino.

Implementing the joystick functions was also challenging because I had to manage its different directions, button state and the switching between automatic and manual modes.

To overcome these difficulties, I divided the project into smaller tasks, tested each function individually and corrected problems before moving to the next step. This helped me better understand how the different parts of the system work together.

### What I Would Do Differently

If I had to do this project again, I would allocate more time to programming, integration and testing.

I would also keep a development journal to record the problems I encountered, their solutions and what I learned during each step. This would make it easier to track my progress and prepare my final documentation and oral defence.

### Sources and AI Tools

- Computer Toolkit course materials: Project requirements and course concepts.
- ChatGPT (OpenAI): Project planning, component explanations, programming guidance, code assistance, debugging, documentation and preparation for the oral defence.
- Tinkercad: Creation and simulation of the wiring diagram.
- Arduino IDE: Programming and testing the Arduino.
- Node-RED: Dashboard development, data processing and serial communication.
- GitHub: Version control and project documentation.

