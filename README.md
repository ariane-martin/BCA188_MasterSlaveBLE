# BCA188 – Laboratory Activity 7
## Master-Slave Communication Using Bluetooth Low Energy (BLE)

## 1. Project Overview

This laboratory activity focuses on implementing a **Master-Slave communication system using Bluetooth Low Energy (BLE) with ESP32 microcontrollers**.

The system consists of one ESP32 configured as the BLE Master and two ESP32 boards configured as BLE Slaves. The Master scans for available Slave devices, establishes connections, and sends commands. The Slaves receive and process these commands to control their respective LEDs.

The project demonstrates how multiple ESP32 devices can communicate and coordinate wirelessly through Bluetooth Low Energy without requiring direct wired communication between the boards.

**Implementation Note:** This laboratory activity was completed independently by **Ariane L. Martin**. I personally handled the setup, programming, configuration, wiring, debugging, and documentation of all three ESP32 boards.

## 2. Objectives

- Configure one ESP32 as a BLE Master and two ESP32 boards as BLE Slaves.
- Apply Arduino programming concepts to send commands from a Master device and respond on Slave devices.
- Demonstrate how a Master-Slave system coordinates devices over Bluetooth Low Energy in real time.

## 3. Discussion: What Is This Laboratory All About?

A Master-Slave system is a communication arrangement in which one device initiates and controls communication with other devices.

In this laboratory, the **Master acts as the central controller**, while the **Slaves act as devices that receive and respond to the Master's commands**.

The Master scans for available BLE devices, identifies the target Slaves, establishes connections, and sends commands through BLE Characteristics. Each Slave runs a BLE Server containing a Service and Characteristic that allow it to receive data from the Master.

When a Slave receives a command, such as `ON` or `OFF`, it processes the received value and changes the state of its connected LED.

The following concepts are demonstrated in this activity:

- **BLE Master / Client:** Scans for available Slave devices, connects to them, and sends commands.
- **BLE Slave / Server:** Advertises its availability, accepts connections, and responds to received commands.
- **BLE Service:** Organizes related communication functions.
- **BLE Characteristic:** Provides the channel through which data and commands are exchanged.
- **BLE Address:** Identifies each ESP32 Bluetooth device.
- **UUID:** Uniquely identifies the BLE Service and Characteristic used by the system.

The activity also introduces wireless device coordination and the use of event-driven programming concepts for handling communication and input.

## 4. Project Architecture

The system consists of three ESP32 development boards.

| Device | Assigned Role | Main Function |
|---|---|---|
| ESP32 Master | BLE Master / Client | Scans for Slaves, establishes connections, and sends commands |
| ESP32 Slave 1 | BLE Slave / Server | Receives commands and controls its LED |
| ESP32 Slave 2 | BLE Slave / Server | Receives commands and controls its LED |

### Communication Process

1. The Master initializes its BLE Client.
2. The Slave devices initialize their BLE Servers and advertise their availability.
3. The Master scans for the Slave devices.
4. The Master identifies and connects to the target Slaves.
5. The Master sends commands through the BLE Characteristic.
6. The receiving Slave processes the command.
7. The corresponding LED responds to the received command.
8. Communication messages and device status are displayed through the Serial Monitor.

## 5. Group / Individual Members and Assigned Roles

**Implementation Type:** Individual Implementation

Although the laboratory instructions specify group formation, I completed the implementation independently using three ESP32 boards to satisfy the required Master-Slave architecture.

| Student Name | Assigned Role | Responsibilities |
|---|---|---|
| Ariane L. Martin | Master | Configured the BLE Client, scanned for Slave devices, established connections, and sent commands. |
| Ariane L. Martin | Slave 1 | Configured the BLE Server, received commands, and controlled the first LED. |
| Ariane L. Martin | Slave 2 | Configured the BLE Server, received commands, and controlled the second LED. |

**Individual Work Statement:** All project tasks were performed independently by me, including hardware setup, Arduino programming, BLE configuration, circuit connections, debugging, testing, and documentation.

## 6. Materials and Tools Used

### Hardware Components

- 3 ESP32 development boards
- USB cables
- 1 push button for the Master
- 2 LEDs for the Slave devices
- Current-limiting resistors for the LEDs
- Breadboards
- Jumper wires

### Software and Online Tools

- Arduino IDE
- ESP32 Board Support Package by Espressif Systems
- Git and GitHub
- Serial Monitor
- UUID Generator

## 7. Hardware Configuration and Circuit Documentation

The project uses three ESP32 boards. The Master has a push button for user input, while each Slave has an LED that responds to commands received through BLE.

### Complete Master-Slave Hardware Setup

The following image shows the overall hardware configuration of the system, including the Master, Slave 1, and Slave 2.

![Complete ESP32 Master-Slave Hardware Setup](image/master_slave_setup.webp.png)

**Figure 1.** Complete hardware setup showing the ESP32 Master, Slave 1, and Slave 2.

### Pin Assignments

| Device | Component | ESP32 GPIO |
|---|---|---|
| Master | Push Button | GPIO 18 |
| Slave 1 | LED | GPIO 23 |
| Slave 2 | LED | GPIO 23 |

### Master Circuit

The push button is connected between GPIO 18 and GND. The program uses the internal pull-up resistor (`INPUT_PULLUP`) to detect button presses.

### Slave 1 Circuit

The LED is connected to GPIO 23 through a current-limiting resistor. It responds to commands received through BLE.

### Slave 2 Circuit

The second Slave uses the same LED connection arrangement, with its own GPIO 23 and LED.

**Power Configuration:** Each ESP32 board is powered independently through USB. The devices communicate wirelessly through Bluetooth Low Energy.

## 8. BLE Configuration

The following UUIDs are used consistently across the Master and Slave programs.

| BLE Component | UUID |
|---|---|
| Service UUID | `f64eb388-230b-4b56-8882-aaadee8c9714` |
| Characteristic UUID | `75e30884-d4e2-4354-8f63-0dd187996abc` |

### ESP32 Bluetooth MAC Addresses

| Device | Bluetooth MAC Address |
|---|---|
| Master | `68:09:47:59:87:96` |
| Slave 1 | `68:09:47:58:9C:12` |
| Slave 2 | `68:09:47:1E:A2:E6` |

Each ESP32 board has its own Bluetooth MAC address, allowing the devices to be identified individually during BLE communication.

## 9. Repository Structure

The source code and hardware documentation are organized into separate folders.

```text
BCA188_Laboratory7_Martin/
│
├── master/
│   └── master.ino
│
├── slave1/
│   └── slave1.ino
│
├── slave2/
│   └── slave2.ino
│
├── image/
│   └── master_slave_setup.webp.png
│
└── README.md
```

## 10. Program Implementation

### Master Program

The Master program is responsible for:

- Initializing the BLE Client.
- Scanning for available Slave devices.
- Identifying and connecting to the target Slaves.
- Sending commands through the BLE Characteristic.
- Monitoring push-button input.
- Displaying connection and command messages in the Serial Monitor.

### Slave 1 and Slave 2 Programs

Each Slave program is responsible for:

- Initializing a BLE Server.
- Creating the required BLE Service and Characteristic.
- Advertising its unique device name.
- Accepting a connection from the Master.
- Receiving commands through the Characteristic.
- Controlling its LED based on the received command.
- Displaying received commands and device status in the Serial Monitor.

## 11. Testing and Documentation

The testing process is intended to verify that the Master can discover and communicate with both Slave devices and that the Slaves can respond to commands by controlling their LEDs.

The following evidence is relevant to the laboratory requirements:

### Hardware Documentation

The complete hardware configuration is documented in the image under the `image/` folder.

### Serial Monitor Documentation

Serial Monitor screenshots should document the following:

- Master initialization and BLE scanning.
- Master establishing connections with the Slave devices.
- Master sending commands.
- Slave 1 receiving and processing commands.
- Slave 2 receiving and processing commands.
- LED responses corresponding to the received commands.

### Video Documentation

The video documentation of the laboratory activity is available through the following Google Drive folder:

**[View Laboratory 7 Video Documentation](https://drive.google.com/drive/folders/1Q4-Jye4X3AW1piZuGvTHAlWnKkvxEFPj?usp=drive_link)**

The folder contains the video documentation demonstrating the Master-Slave system.

## 12. Challenges and Troubleshooting

During the implementation, several areas required attention:

- Identifying the correct Bluetooth MAC address of each ESP32.
- Configuring the same Service UUID and Characteristic UUID across the devices.
- Establishing BLE connections between the Master and Slave boards.
- Ensuring that each Slave receives and processes the correct command.
- Addressing BLE library compatibility and compilation issues.
- Verifying the correct board and COM port when uploading the sketches.

These challenges required reviewing the device configuration, checking the program code, and troubleshooting the communication process.

## 13. Results and Observations

The laboratory demonstrates the use of BLE communication between one Master and two Slave ESP32 devices.

The expected system behavior is for the Master to discover and connect to the Slave devices, send commands, and allow the receiving Slaves to respond by controlling their respective LEDs.

The Serial Monitor outputs and video documentation serve as evidence of the communication process and device responses.

## 14. Conclusion

This laboratory activity provided practical experience in implementing wireless communication using Bluetooth Low Energy and ESP32 microcontrollers.

Through the Master-Slave architecture, I learned how a BLE Client scans for and connects to BLE Servers, how Services and Characteristics are used to exchange data, and how commands can be transmitted to control external components such as LEDs.

Completing the laboratory independently also allowed me to handle the entire development process, from hardware configuration and programming to debugging, testing, and documentation.

Overall, this activity demonstrated how Bluetooth Low Energy can be used to coordinate multiple microcontroller devices wirelessly and provided a foundation for developing more advanced Internet of Things (IoT) applications.

---

## Project Links

- **GitHub Repository:** [BCA188_MasterSlaveBLE](https://github.com/ariane-martin/BCA188_MasterSlaveBLE)
- **Video Documentation:** [Laboratory 7 – Google Drive](https://drive.google.com/drive/folders/1Q4-Jye4X3AW1piZuGvTHAlWnKkvxEFPj?usp=drive_link)

**Submitted by:** Ariane L. Martin  
**Course:** BCA188  
**Laboratory Activity:** 7 – Master-Slave Communication Using BLE
