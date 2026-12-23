# Autonomous Real-Time Trash Detection and Waste Collecting Robot Using Computer Vision

## 1. Project Overview

### 1.1 Introduction

The **Autonomous Real-Time Trash Detection and Waste Collecting Robot Using Computer Vision** is an academic thesis project designed to automate the identification and collection of waste through computer vision and autonomous robotic navigation.

I led and independently developed this thesis project as its sole developer. I was responsible for the project's design, implementation, programming, hardware and software integration, and overall development. The project documentation describes the technical work and system components developed for the thesis.

The project combines computer vision, embedded systems, robotics, sensors, and wireless communication technologies. It uses a camera-based detection system to identify waste objects and a LiDAR-based sensing system to perceive the robot's surroundings and support obstacle avoidance.

The system integrates a Raspberry Pi, ESP32-based microcontrollers, a YDLIDAR sensor, motor control hardware, geared DC motors, and various sensors. Computer vision algorithms are used to recognize waste objects, while the robotics subsystem handles environmental sensing and movement.

### 1.2 Project Development and Individual Contribution

This was a thesis project that I led and developed independently. I was the sole developer responsible for carrying out the project's technical development, including its system design, programming, implementation, and integration. The project is presented as my individual development work.

### 1.3 Purpose of the Project

The primary purpose of the project is to develop a robot capable of detecting waste in real time and performing waste collection tasks.

The project explores how computer vision and robotics can be combined to reduce the need for continuous human operation during waste identification and collection.

### 1.4 Project Objectives

The main objectives are:

- Develop a camera-based waste detection system using computer vision.
- Apply YOLO object detection models to recognize waste objects.
- Integrate embedded controllers and computing hardware.
- Use LiDAR technology to detect surrounding obstacles.
- Implement robotic sensing and movement using ROS 2.
- Explore autonomous navigation and environmental mapping.
- Integrate waste detection, obstacle avoidance, and collection functionality into one robotic platform.

### 1.5 Project Scope

The project covers the development and integration of the following subsystems:

1. Computer vision and waste object detection.
2. Camera-based image acquisition.
3. Embedded hardware communication.
4. LiDAR-based environmental sensing.
5. Robotic movement and motor control.
6. Ultrasonic proximity detection and distance measurement.
7. Mapping and localization using robotics software.
8. Wireless communication between the robot and laptop.
9. Waste collection functionality.

---

## 2. System Architecture

### 2.1 General Architecture

The robot is composed of several interconnected hardware and software subsystems. Each subsystem performs a specific responsibility within the overall robotic platform.

The computer vision subsystem processes camera images to identify waste objects. The sensing subsystem gathers environmental information through LiDAR and ultrasonic sensors. The control subsystem manages the robot's movement and coordinates its operations.

A Wi-Fi modem/router provides a shared wireless network for the robot's connected devices and the laptop. This allows the laptop to communicate with the robot through one network connection instead of connecting to multiple separate Wi-Fi networks.

### 2.2 Hardware Architecture

The main hardware components include:

| Component | Purpose |
|---|---|
| Raspberry Pi 4 Model B, 4 GB | Embedded Linux computing platform and robotics processing |
| Standard ESP32 development board, 32-pin | Microcontroller for embedded hardware operations |
| ESP32-CAM with OV2640 | Image acquisition and camera streaming |
| YDLIDAR X3 | Environmental scanning and distance measurement |
| L298N motor driver | DC motor control |
| 12V geared DC motors | Robot movement |
| PCA9685 servo driver | PWM control for servo hardware |
| MG996R servo motor | Servo-actuated mechanical movement |
| MPU-9250 | Motion and orientation sensing |
| HC-SR04 ultrasonic sensor | Proximity detection and distance measurement |
| Wi-Fi modem/router | Shared wireless network for robot devices and laptop |
| 12V lithium-ion battery | Main power source for robot components |
| Separate 5V battery/power source | Dedicated power supply for the Raspberry Pi |

**Microcontroller replacement:** The ESP32-S3 WROOM CAM board was initially used during development but burned out. It was replaced with a standard 32-pin ESP32 development board.

### 2.3 Software Architecture

The software environment combines computer vision libraries, machine learning frameworks, and robotics middleware.

The main technologies associated with the project are:

- **Ubuntu 22.04.5 LTS** – Linux operating system used in the Raspberry Pi environment.
- **ROS 2 Humble** – Robotics middleware for communication between robotic software components.
- **Python** – Programming language used for computer vision and application logic.
- **OpenCV** – Image processing and camera-related operations.
- **Ultralytics YOLO** – Object detection framework associated with the waste detection system.
- **PyTorch** – Machine learning framework used in the YOLO ecosystem.
- **RViz2** – Visualization tool for robot sensor data and spatial information.
- **SLAM Toolbox** – ROS 2 package used for simultaneous localization and mapping.
- **YDLidar SDK** – Software interface for communicating with the YDLIDAR sensor.

### 2.4 Overall Data Flow

The general computer vision data flow is:

Camera Input → Image Processing → Waste Detection → Detection Information → Robot Control

The robotics and navigation data flow is:

LiDAR Scanning → Environmental Information → Mapping and Obstacle Awareness → Navigation and Movement

The wireless communication flow is:

Robot Devices → Wi-Fi Modem/Router → Laptop

The Wi-Fi modem/router provides a common wireless network so the laptop can communicate with the robot's connected devices through one network connection.

---

## 3. Hardware Components

### 3.1 Raspberry Pi 4 Model B

The Raspberry Pi 4 Model B with 4 GB of RAM serves as an embedded computing platform for the robotics subsystem.

It provides a Linux-based environment for running ROS 2, communicating with sensors, processing robotic data, and supporting navigation-related software.

The Raspberry Pi was initially found to have insufficient processing capability for the project's computer vision workload. A laptop was therefore used as the main processing unit for the more demanding computer vision operations.

The Raspberry Pi uses a separate 5V power source rather than being powered directly by the robot's main 12V battery.

### 3.2 Standard ESP32 Development Board (32-Pin)

A standard 32-pin ESP32 development board was used as the replacement for the ESP32-S3 board.

The ESP32-S3 WROOM CAM was initially part of the hardware development but burned out during the project. It was subsequently replaced with a standard ESP32 development board.

The standard ESP32 provides GPIO interfaces and embedded processing capabilities for microcontroller-level hardware operations.

### 3.3 ESP32-CAM with OV2640

The ESP32-CAM equipped with an OV2640 camera module provides image acquisition capabilities.

It is associated with the camera streaming functionality of the project, allowing visual information to be obtained for computer vision processing.

### 3.4 YDLIDAR X3

The YDLIDAR X3 is a LiDAR sensor used to scan the robot's surroundings.

It measures distances to objects in its scanning range and produces laser scan information. This information can be processed by ROS 2 packages for environmental perception, mapping, and obstacle awareness.

The sensor was connected through a USB serial interface. The project environment identified its serial device as `/dev/ttyUSB0`, with a baud rate of `153600`.

### 3.5 L298N Motor Driver

The L298N is a dual H-bridge motor driver used to control the geared DC motors.

It provides an interface between low-power control signals and the electrical power required by the motors.

### 3.6 12V Geared DC Motors

The robot uses 12V geared DC motors for movement.

These motors provide the mechanical movement of the robotic platform. Their geared construction provides rotational speed reduction and increased output torque compared with an ungeared motor.

These are the motors used in the project, replacing the previously listed N20 motors.

### 3.7 PCA9685 Servo Driver

The PCA9685 is a PWM controller used to generate control signals for servo motors and other compatible devices.

It provides multiple PWM output channels for controlling connected actuators.

### 3.8 MG996R Servo Motor

The MG996R is a high-torque servo motor used for mechanical actuation.

It is part of the robot's actuator hardware and is associated with the movement of mechanical components.

### 3.9 Motion and Distance Sensors

The project includes the following sensors:

- **MPU-9250:** An inertial measurement unit capable of measuring acceleration, angular velocity, and magnetic field.
- **HC-SR04:** An ultrasonic sensor used for proximity detection and distance measurement.

The HC-SR04 was used for proximity and distance sensing. An infrared GP2Y sensor was not used in the project and is therefore excluded from the hardware list.

### 3.10 Power Supply System

The robot uses two separate power sources to support its electrical requirements.

**Main 12V lithium-ion battery**

The 12V lithium-ion battery supplies the robot's main electrical system, including the microcontrollers and other connected components through their respective power requirements.

**Separate 5V power source**

The Raspberry Pi 4 uses a separate 5V power source instead of being powered directly from the main 12V battery.

This arrangement separates the Raspberry Pi's power supply from the robot's main 12V power system.

### 3.11 Wi-Fi Modem/Router

A Wi-Fi modem/router is incorporated into the robot's communication architecture.

It provides a common wireless network for the robot's connected devices. Instead of connecting the laptop to several separate Wi-Fi networks, the devices communicate through one shared network.

This allows the laptop to receive or access information from the robot through a single wireless network connection.

---

## 4. Software and Development Environment

### 4.1 Operating System

The robotics environment used Ubuntu 22.04.5 LTS.

Ubuntu provides the Linux environment required for ROS 2 development, sensor communication, robotics software, and hardware integration.

### 4.2 ROS 2 Humble

ROS 2 Humble is the robotics middleware used in the project.

ROS 2 provides a distributed communication framework that allows different software components to exchange sensor information and control data.

Its main communication mechanisms include:

- **Nodes:** Independent processes that perform specific robotic functions.
- **Topics:** Communication channels for publishing and subscribing to data.
- **Messages:** Structured data exchanged between nodes.
- **Transforms:** Coordinate relationships between robot components and reference frames.
- **Launch files:** Mechanisms for starting multiple ROS 2 components.

The project used ROS 2 topics including:

| Topic | General purpose |
|---|---|
| `/scan` | LiDAR scan information |
| `/imu` | Inertial measurement information |
| `/map` | Occupancy grid map |
| `/map_updates` | Map update information |
| `/tf` | Dynamic coordinate transforms |
| `/tf_static` | Static coordinate transforms |

### 4.3 Python

Python is used in the project's software environment, particularly for computer vision and machine learning-related development.

Its ecosystem provides libraries for image processing, model execution, and data handling.

### 4.4 OpenCV

OpenCV is a computer vision library used for image acquisition and processing.

Within the project, it is associated with the handling of camera images before or during object detection.

### 4.5 YOLO Object Detection Framework

The project uses the YOLO object detection family, with YOLOv5 and YOLOv8 explored or used in the computer vision development.

YOLO performs object detection by analyzing an image and predicting object locations and classes.

Its output can include:

- Detected object class.
- Confidence score.
- Bounding box coordinates.

The detected information can be used by the robot's higher-level software to identify potential waste objects.

The exact model version, trained weights, dataset, and class labels should be documented from the final project files.

### 4.6 RViz2

RViz2 is a visualization tool in the ROS 2 ecosystem.

It provides a graphical representation of robotic information, including laser scans, coordinate frames, maps, and other supported sensor data.

It was used to inspect and visualize LiDAR and mapping information.

### 4.7 SLAM Toolbox

SLAM Toolbox is a ROS 2 package used for simultaneous localization and mapping.

SLAM allows a robot to build a representation of its environment while estimating its position within that environment.

The project used SLAM Toolbox in conjunction with LiDAR data for mapping-related development.

---

## 5. Computer Vision System

### 5.1 Overview

The computer vision subsystem is responsible for identifying waste objects through camera input and object detection algorithms.

It uses image data captured by the camera hardware and processes the images using computer vision and machine learning technologies.

### 5.2 Image Acquisition

The camera subsystem uses the ESP32-CAM with the OV2640 camera module for image acquisition and streaming.

The captured visual information serves as input to the computer vision application.

### 5.3 Image Processing

Python and OpenCV are associated with image handling and processing.

The image processing stage prepares visual input for object detection and provides a software interface for working with camera frames.

### 5.4 YOLO Object Detection

The project uses YOLO-based object detection to identify waste objects.

YOLO processes images and predicts bounding boxes and object classes.

The general detection process is:

1. Obtain an image from the camera.
2. Pass the image to the object detection model.
3. Analyze the image for recognizable objects.
4. Generate detection results.
5. Interpret the detected objects for use by the robotic system.

### 5.5 Detection Output

The detection output can contain object labels, confidence values, and bounding box coordinates.

These results provide the information needed by higher-level software to determine whether a potential waste object has been identified.

The exact detection classes, confidence threshold, image resolution, and inference performance must be taken from the actual model configuration and source code.

---

## 6. Robotics and Control System

### 6.1 Overview

The robotics subsystem is responsible for environmental sensing, movement, and coordination between the robot's hardware components.

It uses embedded controllers, motor drivers, sensors, and ROS 2 software to support robotic operations.

### 6.2 Motor Control

The robot uses 12V geared DC motors and an L298N motor driver for movement.

The motor driver receives control signals from the control electronics and manages the direction and operation of the connected motors.

### 6.3 Servo Control

The PCA9685 PWM controller provides control signals for compatible servo hardware.

The MG996R servo is part of the robot's mechanical actuation system.

### 6.4 LiDAR-Based Environmental Sensing

The YDLIDAR X3 generates distance measurements through laser scanning.

The sensor's output is made available to the ROS 2 environment as laser scan information.

The `/scan` topic is associated with this data.

### 6.5 Ultrasonic Proximity Detection

The HC-SR04 ultrasonic sensor is used for proximity detection and distance measurement.

It provides distance information that can support the robot's awareness of nearby objects.

### 6.6 Obstacle Avoidance

LiDAR-based environmental sensing supports the robot's obstacle awareness.

By analyzing distance measurements, the robotics software can obtain information about nearby objects and obstacles.

The ultrasonic sensor provides an additional source of proximity information.

The exact obstacle avoidance algorithm and its control parameters should be documented from the implemented source code rather than assumed.

---

## 7. Algorithms and Methods

### 7.1 YOLO Object Detection

YOLO is a deep-learning-based object detection approach.

It analyzes an input image and predicts the locations and classes of objects within that image.

For this project, YOLO provides the computer vision capability used to identify waste objects.

### 7.2 Image Processing

Image processing is used to handle and prepare camera images for computer vision operations.

OpenCV provides the image processing functionality associated with this subsystem.

### 7.3 LiDAR-Based Obstacle Detection

The YDLIDAR X3 provides distance measurements around the robot.

These measurements can be interpreted to identify nearby obstacles and provide environmental information to the robot's navigation system.

### 7.4 Ultrasonic Distance Measurement

The HC-SR04 uses ultrasonic signals to measure the distance to nearby objects.

Its measurements provide additional proximity information for the robotic system.

### 7.5 Simultaneous Localization and Mapping

The project uses SLAM Toolbox for mapping-related functionality.

SLAM combines sensor observations with localization estimates to build a representation of the surrounding environment.

### 7.6 Coordinate Transformations

ROS 2 uses coordinate frames to represent the position and orientation of different robot components.

The project worked with the following frame relationships:

`map → odom → base_link → laser_frame`

These frames represent the map reference, odometry reference, robot base, and LiDAR sensor respectively.

Correct coordinate relationships are important for interpreting sensor measurements and visualizing the robot within its environment.

---

## 8. System Integration

### 8.1 Integration Overview

The project combines computer vision, embedded hardware, sensor systems, wireless networking, and robotic control into a unified robotic platform.

The computer vision subsystem identifies potential waste objects, while the robotics subsystem provides environmental awareness and movement capabilities.

### 8.2 Hardware and Software Integration

The hardware components provide the physical sensing and actuation capabilities of the robot.

The software components interpret information from these devices and provide the logic needed for computer vision and robotic operations.

The integration involves:

- Camera hardware and computer vision software.
- LiDAR hardware and ROS 2.
- Ultrasonic sensors and embedded controllers.
- Motor drivers and geared DC motors.
- Servo controllers and mechanical actuators.
- Mapping and visualization software.
- Wireless communication through a shared Wi-Fi network.

### 8.3 Processing Architecture

The project initially encountered processing limitations when using the Raspberry Pi for computer vision.

A laptop was therefore used as the main processing unit for the more demanding computer vision operations.

The Raspberry Pi 4 remained part of the robotics environment, where Ubuntu and ROS 2 were used for sensor and mapping-related development.

This division of processing responsibilities reflects the project's use of different computing platforms according to their capabilities.

### 8.4 Wireless Communication Architecture

The Wi-Fi modem/router provides a shared network for the robot's connected devices.

This allows the laptop to communicate with the robot through one wireless network connection rather than switching between multiple individual Wi-Fi networks.

The arrangement supports communication between the computer vision processing environment and the robot's connected hardware.

---

## 9. Testing and Results

### 9.1 Computer Vision Testing

The computer vision subsystem was developed around camera input and YOLO-based object detection.

The actual detection accuracy, inference speed, supported waste classes, and environmental testing results should be reported using the project's original model evaluations and recorded test data.

### 9.2 LiDAR Testing

The YDLIDAR X3 was connected through the USB serial interface identified as `/dev/ttyUSB0`.

The configured baud rate was `153600`.

LiDAR data was made available through the ROS 2 environment using the `/scan` topic.

### 9.3 ROS 2 Testing

The ROS 2 environment was used to inspect the availability of sensor and mapping topics.

The following topics were observed during development:

- `/scan`
- `/imu`
- `/map`
- `/map_updates`
- `/tf`
- `/tf_static`

These topics provided information about the sensor, mapping, and coordinate transformation subsystems.

### 9.4 Mapping and Visualization Testing

RViz2 was used to visualize LiDAR and mapping-related information.

SLAM Toolbox was used for mapping development.

A coordinate frame structure involving `map`, `odom`, `base_link`, and `laser_frame` was also configured during development.

### 9.5 Development Challenges

The project encountered several technical challenges:

- The Raspberry Pi 4 initially lacked sufficient processing capability for the computer vision workload.
- The ESP32-S3 development board burned out and had to be replaced with a standard 32-pin ESP32 board.
- ROS 2 coordinate transformation and odometry integration required additional configuration.
- The mapping environment produced a warning related to failure to compute the odometry pose.
- RViz2 encountered graphics and OpenGL-related issues in the Raspberry Pi environment.

These challenges demonstrate the practical difficulties involved in integrating computer vision and autonomous robotics on embedded computing platforms.

---

## 10. Conclusion and Future Improvements

### 10.1 Conclusion

The project demonstrates the integration of computer vision, embedded systems, LiDAR sensing, ultrasonic distance measurement, wireless communication, and robotics software in the development of an autonomous waste detection and collection platform.

By combining YOLO-based object detection with ROS 2 and LiDAR-based environmental sensing, the project explores the use of artificial intelligence and autonomous robotics for waste management applications.

The development also demonstrates the importance of hardware and software integration, processing resource management, sensor communication, power distribution, and robotic coordinate systems.

### 10.2 Future Improvements

Potential improvements include:

- Improving the accuracy and reliability of waste object detection.
- Expanding the waste detection dataset and supported object classes.
- Optimizing computer vision inference for embedded hardware.
- Improving localization and odometry accuracy.
- Refining obstacle avoidance and autonomous navigation.
- Improving coordination between the vision and movement subsystems.
- Improving wireless communication reliability.
- Conducting quantitative tests for detection accuracy, navigation performance, and collection efficiency.
- Improving the mechanical waste collection mechanism.

---

## Appendix A. Main Technology and Hardware Summary

| Category | Technology or component |
|---|---|
| Embedded computing | Raspberry Pi 4 Model B, 4 GB |
| Microcontroller | Standard ESP32 development board, 32-pin |
| Camera hardware | ESP32-CAM with OV2640 |
| Initially used but replaced | ESP32-S3 WROOM CAM (burned out) |
| LiDAR | YDLIDAR X3 |
| Motor driver | L298N |
| DC motors | 12V geared DC motors |
| Servo controller | PCA9685 |
| Servo motor | MG996R |
| Motion sensor | MPU-9250 |
| Distance sensor | HC-SR04 ultrasonic sensor |
| Wireless networking | Wi-Fi modem/router |
| Main battery | 12V lithium-ion battery |
| Raspberry Pi power | Separate 5V battery/power source |
| Operating system | Ubuntu 22.04.5 LTS |
| Robotics middleware | ROS 2 Humble |
| Programming language | Python |
| Computer vision | OpenCV |
| Object detection | YOLOv5 / YOLOv8 |
| Machine learning framework | PyTorch |
| Robotics visualization | RViz2 |
| Mapping | SLAM Toolbox |
| LiDAR software interface | YDLidar SDK |

## Appendix B. Technical Information Requiring Confirmation

The following details should be verified against the original source code, configuration files, and project records before this documentation is treated as a complete technical record:

1. Exact YOLO version used in the final deployed application.
2. Dataset source, number of images, object classes, and training configuration.
3. Exact model weights and model evaluation results.
4. Python and library versions used in the final working environment.
5. Exact ESP32 firmware responsibilities.
6. Exact GPIO assignments and wiring configuration.
7. ROS 2 package and node names developed for the project.
8. Exact obstacle avoidance algorithm and navigation parameters.
9. Exact motor control and servo control implementation.
10. Waste collection mechanism operation and control logic.
11. Exact battery capacities and specifications of the separate 5V power source.
12. Measured detection accuracy, processing speed, navigation performance, and collection success rate.

These details are intentionally not fabricated. They should be filled in using the original implementation so the documentation accurately represents the project.
