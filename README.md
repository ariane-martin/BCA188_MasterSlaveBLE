# BCA188 – Laboratory Activity 7
## Master-Slave Communication Using Bluetooth Low Energy (BLE)

## 1. Project Overview

This laboratory activity focuses on implementing a **Master-Slave communication system using Bluetooth Low Energy (BLE) with ESP32 microcontrollers**.

The system consists of one ESP32 configured as the BLE Master and two ESP32 boards configured as BLE Slaves. The Master scans for the Slave devices, establishes BLE connections, and sends commands. The Slaves receive and process these commands to control their respective LEDs.

The project demonstrates how multiple ESP32 devices can communicate and coordinate wirelessly through BLE without requiring a direct wired connection between the boards.

**Implementation Note:** This laboratory activity was completed independently by **Ariane L. Martin**. I personally handled the setup, programming, configuration, wiring, and testing of all three ESP32 boards. Although the laboratory instructions specify group formation, I implemented the required Master-Slave architecture on my own using the available hardware.

## 2. Objectives

- Configure one ESP32 as a BLE Master and two ESP32 boards as BLE Slaves.
- Apply Arduino programming concepts to send commands from a Master device and respond on Slave devices.
- Demonstrate how a Master-Slave system coordinates devices over Bluetooth Low Energy in real time.

## 3. Discussion: What Is This Laboratory All About?

A Master-Slave system is a communication arrangement in which one device controls or initiates communication with other devices.

In this laboratory, the **Master acts as the central controller**, while the **Slaves act as peripheral devices** that receive and respond to the Master's commands.

The Master scans for available BLE devices, identifies the target Slaves, establishes connections, and sends commands through BLE Characteristics. Each Slave runs a BLE Server containing a Service and Characteristic that allow it to receive data from the Master.

When a Slave receives a command such as `ON` or `OFF`, it processes the received value and changes the state of its connected LED.

The activity introduces the following BLE concepts:

- **BLE Master / Client:** Scans for available devices, connects to Slaves, and sends commands.
- **BLE Slave / Server:** Advertises its availability, accepts connections, and responds to received commands.
- **BLE Service:** Organizes related communication functions.
- **BLE Characteristic:** Provides the channel through which data and commands are exchanged.
- **BLE Address:** Identifies each ESP32 Bluetooth device.
- **UUID:** Uniquely identifies the BLE Service and Characteristic used by the system.

The laboratory also demonstrates how wireless communication can be used to coordinate multiple devices in real time.

## 4. Project Architecture

The system uses three ESP32 boards:

| Device | Role | Function |
|---|---|---|
| ESP32 Master | BLE Master / Client | Scans for Slaves, connects, and sends commands |
| ESP32 Slave 1 | BLE Slave / Server | Receives commands and controls LED 1 |
| ESP32 Slave 2 | BLE Slave / Server | Receives commands and controls LED 2 |

### Communication Flow

1. The Master initializes its BLE Client.
2. The Slave devices initialize their BLE Servers and advertise their availability.
3. The Master scans for the Slave devices.
4. The Master establishes a connection with the target Slave.
5. The Master sends a command through the BLE Characteristic.
6. The receiving Slave processes the command.
7. The corresponding LED changes its state.
8. The Master and Slaves display communication messages in their respective Serial Monitors.

## 5. Group / Individual Members and Assigned Roles

**Implementation Type:** Individual Implementation

| Student | Assigned Role | Responsibilities |
|---|---|---|
| Ariane L. Martin | Master | Configured the BLE Client, scanned for Slave devices, established connections, and sent commands. |
| Ariane L. Martin | Slave 1 | Configured the BLE Server, received commands, and controlled the first LED. |
| Ariane L. Martin | Slave 2 | Configured the BLE Server, received commands, and controlled the second LED. |

**Individual Work Statement:** All project tasks were performed independently by me. I handled the hardware setup, Arduino programming, BLE configuration, circuit connections, debugging, and documentation.

## 6. Materials and Tools Used

### Hardware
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

## 7. Hardware Configuration and Pin Assignments

The following GPIO pins were used for the planned circuit configuration:

| Device | Component | ESP32 GPIO |
|---|---|---|
| Master | Push Button | GPIO 18 |
| Slave 1 | LED | GPIO 23 |
| Slave 2 | LED | GPIO 23 |

### Master Circuit

The push button is connected between GPIO 18 and GND. The program uses the internal pull-up resistor (`INPUT_PULLUP`) to detect button presses.

### Slave 1 Circuit

The LED is connected to GPIO 23 through a current-limiting resistor. The LED responds to commands received through BLE.

### Slave 2 Circuit

The second Slave uses the same LED connection arrangement, with its own GPIO 23 and LED.

**Note:** Each ESP32 board is powered independently through USB. The Master and Slaves communicate wirelessly through BLE.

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

Each board has its own Bluetooth MAC address, allowing the devices to be identified individually.

## 9. Repository Structure

The project source code is organized into separate folders for each device.

```text
BCA188_MasterSlaveBLE/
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
├── images/
│   ├── master_circuit.jpg
│   ├── slave1_circuit.jpg
│   ├── slave2_circuit.jpg
│   ├── master_serial_monitor.png
│   ├── slave1_serial_monitor.png
│   └── slave2_serial_monitor.png
│
└── README.md
```

The `images/` folder is intended for the circuit documentation and Serial Monitor screenshots.

## 10. Program Implementation

### Master Program

The Master program is responsible for:

- Initializing the BLE Client.
- Scanning for available Slave devices.
- Identifying and connecting to the target Slaves.
- Sending commands through the BLE Characteristic.
- Monitoring button input.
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

The following evidence should be included to document the implementation.

### Circuit Documentation

**Master Circuit**

Add a photo or wiring diagram showing the ESP32 Master and its push button.

**Slave 1 Circuit**

Add a photo or wiring diagram showing Slave 1 and its LED connection.

**Slave 2 Circuit**

Add a photo or wiring diagram showing Slave 2 and its LED connection.

### Serial Monitor Documentation

Include screenshots showing:

- The Master initializing and scanning for Slave devices.
- The Master establishing BLE connections.
- The Master sending commands.
- Slave 1 receiving and processing commands.
- Slave 2 receiving and processing commands.
- The LED responses corresponding to the received commands.

### Video Documentation

The video documentation of the laboratory activity is available through the following Google Drive folder:

**[View Laboratory 7 Video Documentation](https://drive.google.com/drive/folders/1Q4-Jye4X3AW1piZuGvTHAlWnKkvxEFPj?usp=drive_link)**

The video folder serves as the documentation reference for the system demonstration.

## 12. Challenges and Troubleshooting

During implementation, the following areas required attention:

- Identifying the correct Bluetooth MAC address of each ESP32.
- Configuring the same Service UUID and Characteristic UUID across the devices.
- Establishing reliable BLE connections between the Master and Slave boards.
- Ensuring that each Slave receives and processes the correct command.
- Addressing BLE library compatibility and compilation issues.
- Verifying the correct board and COM port when uploading sketches.

These challenges required checking the device configuration, reviewing the program, and testing the communication process.

## 13. Results and Observations

The purpose of the testing process was to verify that the Master could discover and communicate with the two Slave devices and that the Slaves could respond to commands by controlling their LEDs.

The actual results should be documented using the Serial Monitor screenshots, circuit photos, and video demonstration included in this repository or linked above.

**Testing Status:** Update this section with the final verified results after confirming the behavior of all three ESP32 boards.

## 14. Conclusion

This laboratory activity provided practical experience in implementing wireless communication using Bluetooth Low Energy and ESP32 microcontrollers.

Through the Master-Slave architecture, I learned how a BLE Client scans for and connects to BLE Servers, how Services and Characteristics are used to exchange data, and how commands can be transmitted to control external components such as LEDs.

Completing the laboratory independently also provided an opportunity to handle the entire development process, including hardware configuration, programming, debugging, testing, and documentation.

Overall, the activity demonstrated how BLE can be used to coordinate multiple microcontroller devices wirelessly and provided a foundation for developing more advanced IoT applications.

---

**Repository:** [BCA188_MasterSlaveBLE](https://github.com/ariane-martin/BCA188_MasterSlaveBLE)

**Video Documentation:** [Google Drive – Laboratory 7 Videos](https://drive.google.com/drive/folders/1Q4-Jye4X3AW1piZuGvTHAlWnKkvxEFPj?usp=drive_link)

**Submitted by:** Ariane L. Martin

**Course:** BCA188
