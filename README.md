# 🤖 Raspberry Pi Based Robotic Arm with Ultrasonic Object Detection

A low-cost robotic arm prototype developed using a **Raspberry Pi 4 Model B**, servo motors, and an **HC-SR04 ultrasonic sensor** for basic autonomous object detection and pick-and-place operations.

The system combines **GPIO-based servo control, PWM, ultrasonic distance measurement, and inverse-kinematics-based positioning** in Python. The mechanical structure uses lightweight 3D-printed components and a two-finger gripper.

> **Project:** Design and Development of a Robotic Arm Using Raspberry Pi and Ultrasonic Sensor  
> **Author:** Kumar Harshit  
> **Degree:** 5-DOF robotic-arm prototype  
> **Platform:** Raspberry Pi 4 Model B

---

## 📸 Project Gallery

### Complete Robotic Arm
![Robotic Arm Prototype](images/03_robotic_arm_prototype.jpg)

### Raspberry Pi Controller and Hardware
![Raspberry Pi 4 Model B](images/05_raspberry_pi_4_model_b.jpg)

### Servo Joint Assembly
![Servo Joint](images/04_servo_joint_detail.jpg)

### Power Supply
![5V 5A Power Supply](images/02_5v_5a_power_supply.jpg)

### Raspberry Pi / Camera Hardware Setup
![Raspberry Pi Camera Setup](images/01_raspberry_pi_camera_setup.jpg)

---

## 📌 Overview

The objective of this project was to build an affordable robotic manipulation system capable of:

- Detecting an object using an **HC-SR04 ultrasonic sensor**
- Measuring the object's distance in real time
- Determining target joint angles using geometric/inverse-kinematics calculations
- Controlling robotic-arm joints using **PWM signals**
- Opening and closing a two-finger gripper
- Performing a basic **pick-and-place sequence**
- Returning the arm toward a predefined position after the operation

The prototype was designed and tested under controlled laboratory conditions.

---

## 🧠 System Architecture

```text
                 ┌──────────────────────┐
                 │    HC-SR04 Sensor    │
                 │  Distance Detection  │
                 └──────────┬───────────┘
                            │
                            ▼
                 ┌──────────────────────┐
                 │   Raspberry Pi 4 B   │
                 │                      │
                 │  • GPIO Interface    │
                 │  • Python Control     │
                 │  • Distance Reading   │
                 │  • IK Calculations    │
                 │  • PWM Generation     │
                 └──────────┬───────────┘
                            │
                            ▼
                 ┌──────────────────────┐
                 │   Servo Actuation    │
                 │                      │
                 │ • Base               │
                 │ • Shoulder           │
                 │ • Elbow              │
                 │ • Wrist / Gripper    │
                 └──────────┬───────────┘
                            │
                            ▼
                 ┌──────────────────────┐
                 │   Two-Finger Gripper │
                 │    Pick / Place      │
                 └──────────────────────┘
```

---

## ⚙️ Hardware Components

| Component | Purpose |
|---|---|
| **Raspberry Pi 4 Model B** | Main controller and GPIO/PWM processing |
| **HC-SR04 Ultrasonic Sensor** | Object detection and distance measurement |
| **Servo Motors** | Joint and gripper actuation |
| **Two-Finger Gripper** | Grasping and releasing objects |
| **Motor Driver / Interface** | Servo/motor control interface as described in the project design |
| **5V DC Power Supply** | Raspberry Pi power |
| **Separate Servo Power Supply** | Provides current required by the motors |
| **Voltage Divider** | Protects Raspberry Pi GPIO from the HC-SR04 Echo signal |
| **Jumper Wires / Breadboard / Connections** | Electrical interconnection |
| **3D-Printed PLA Structure** | Mechanical arm frame and joint components |

### Servo Configuration

The mechanical design described in the project uses a **5-DOF arm**, with movement associated with:

1. Base rotation
2. Shoulder
3. Elbow
4. Wrist pitch
5. Wrist yaw

The end effector is a two-finger gripper driven by a servo.

> **Note:** The supplied control code currently exposes GPIO channels for the base, shoulder, elbow, and gripper. The report and implementation therefore describe the mechanical system and software control at slightly different levels of completeness.

---

## 🔌 Electrical Design

The Raspberry Pi operates using **3.3V GPIO logic**, while the servo motors require a separate power source because of their higher current demand.

### Power Architecture

```text
                AC Input
                   │
                   ▼
          ┌─────────────────┐
          │  5V DC Supply   │
          │    / Adapter    │
          └───────┬─────────┘
                  │
          ┌───────┴─────────┐
          ▼                 ▼
   Raspberry Pi        Servo Power
      5V Supply           Supply
          │                 │
          ▼                 ▼
       GPIO ───────────► Servos
          │
          └──────────► HC-SR04
```

A separate motor/servo supply was used to reduce the possibility of Raspberry Pi power instability during simultaneous motor movement.

### HC-SR04 Interface

The sensor uses:

- **VCC**
- **GND**
- **TRIG**
- **ECHO**

Because the HC-SR04 Echo output can reach **5V** while Raspberry Pi GPIO uses **3.3V logic**, the project report specifies a voltage divider to reduce the Echo signal to approximately 3.3V.

Typical resistor values documented in the project:

- **1 kΩ**
- **2 kΩ**

---

## 📡 Object Detection

The HC-SR04 determines distance by measuring the time required for an ultrasonic pulse to travel to an object and return.

The distance is calculated from the measured echo pulse duration:

```text
Distance = Echo Time × Speed of Sound / 2
```

In the implementation, the distance calculation is represented by:

```python
distance = round(pulse_duration * 17150, 2)
```

The tested/calibrated detection range reported for the prototype was approximately:

**5 cm – 30 cm**

The HC-SR04 itself has a broader nominal measurement range, but the practical operating range was restricted during testing for more reliable object detection.

---

## 🦾 Robotic Arm Movement

The arm uses servo motors controlled through PWM signals.

The software converts an angular command into a servo pulse width using:

```python
def angle_to_pulse(angle):
    return int(500 + (angle / 180.0) * 2000)
```

Servo commands are constrained between:

```text
0° to 180°
```

This prevents commands outside the intended servo operating range.

---

## 📐 Inverse Kinematics

For planar arm positioning, the software uses geometric calculations based on two arm segments:

```text
L1 = 10 cm
L2 = 10 cm
```

For a target point `(x, y)`:

```text
r = √(x² + y²)
```

The program then calculates:

- Base rotation
- Shoulder angle
- Elbow angle

The resulting joint angles are converted into servo-compatible angles before PWM commands are sent to the motors.

### Reachability Check

The software first checks whether the target is outside the maximum reach:

```python
if r > (L1 + L2):
    print("Target out of reach.")
    return
```

This prevents the system from attempting to solve an unreachable target position.

---

## 🔄 Pick-and-Place Workflow

The implemented control sequence follows this logic:

```text
START
  │
  ▼
Initialize GPIO and Servos
  │
  ▼
Measure HC-SR04 Distance
  │
  ├── Object not detected ──► Continue Scanning
  │
  ▼
Object detected
  │
  ▼
Set target coordinates
  │
  ▼
Calculate joint angles
  │
  ▼
Move Base / Shoulder / Elbow
  │
  ▼
Close Gripper
  │
  ▼
Wait
  │
  ▼
Open Gripper
  │
  ▼
Return toward default position
  │
  ▼
Continue scanning
```

In the supplied implementation, the object-detection trigger is:

```python
if dist and dist < 10:
```

The example target coordinates are:

```python
x_target = 10
y_target = 10
```

After gripping and releasing, the example return position is:

```python
move_arm(10, 5)
```

---

## 💻 Software Stack

| Technology | Role |
|---|---|
| **Python 3** | Main control software |
| **Raspberry Pi OS / Raspbian** | Operating system |
| **RPi.GPIO** | GPIO configuration and sensor interface |
| **pigpio** | Servo pulse-width control |
| **time** | Timing, delays, and ultrasonic pulse measurement |
| **math** | Geometric and inverse-kinematics calculations |

---

## 🧩 Main Software Functions

The control program is organized into modular functions.

### `angle_to_pulse(angle)`

Converts a servo angle into a pulse width.

### `move_servo(pin, angle)`

Clamps the requested angle and sends the corresponding servo pulse.

### `move_arm(x, y)`

Calculates the required base, shoulder, and elbow angles for a target position.

### `move_gripper(opened=True)`

Controls the gripper state.

- Open → approximately **60°**
- Closed → approximately **120°**

### `measure_distance()`

Triggers the HC-SR04, measures the Echo pulse duration, and returns the calculated distance.

---

## 🧪 Testing and Calibration

The system was tested under controlled laboratory conditions.

### Object Detection

- Reliable detection was obtained within approximately **5–30 cm**.
- Typical deviation was reported as approximately **±1 cm** for objects directly in front of the sensor.
- Angled or reflective surfaces sometimes produced inconsistent measurements.
- Detection-to-motion response was approximately **0.5–1 second**, depending on computation and motor delays.

### Pick-and-Place Performance

The project report reports approximately:

**80–90% successful pick-and-place cycles**

without manual adjustment under the tested conditions.

The final project summary reports performance of **up to approximately 85% accuracy** in object manipulation trials.

---

## 📊 Results

| Parameter | Observed Result |
|---|---|
| Practical detection range | ~5–30 cm |
| Typical distance deviation | ~±1 cm |
| Detection-to-motion response | ~0.5–1 s |
| Pick-and-place success | ~80–90% |
| Reported peak manipulation accuracy | ~85% |
| Gripper capability | Small to medium lightweight objects |

---

## ⚠️ Challenges Faced

### 1. Servo Power Instability

Multiple servos drawing current simultaneously could cause inconsistent movement or servo jitter.

**Mitigation:** A separate power source was used for the servo motors.

### 2. Limited Ultrasonic Field of View

The HC-SR04 provides distance information from a relatively narrow sensing direction, so object position could not be localized accurately in two or three dimensions.

### 3. No Servo Position Feedback

The system uses commanded servo angles but does not have encoder-based feedback to verify the actual joint position.

### 4. Static Target Assumptions

The current implementation uses predefined target coordinates rather than dynamically estimating the object's complete position.

### 5. Environmental Sensitivity

Reflective, angled, or poorly oriented surfaces can cause ultrasonic measurement errors.

---

## 🚀 Future Improvements

The project provides a foundation for a more intelligent robotic manipulation system.

### Computer Vision

Integrate the Raspberry Pi Camera to:

- Detect objects visually
- Estimate object location
- Classify objects
- Enable camera-guided grasping

### Closed-Loop Joint Control

Add:

- Position encoders
- Servo feedback
- Closed-loop control
- Better joint calibration

This would improve positioning accuracy compared with open-loop servo commands.

### Dedicated Servo Controller

A dedicated servo driver board can provide more reliable multi-servo PWM generation and isolate motor power demand from the Raspberry Pi.

### Sensor Fusion

Combine ultrasonic measurements with camera/depth information to improve:

- Object localization
- Distance estimation
- Obstacle detection
- Grasp planning

### Machine Learning

Future versions could incorporate machine-learning-based:

- Object detection
- Object classification
- Grasp selection
- Adaptive manipulation

---

## 🎯 Applications

The prototype can serve as a base platform for:

- **Pick-and-place automation**
- **Educational robotics**
- **Robotics and embedded-systems research**
- **Small-scale sorting systems**
- **Warehouse automation prototypes**
- **Computer-vision-based manipulation research**
- **Kinematics and motion-control experiments**

---

## 📁 Suggested Repository Structure

```text
robotic-arm-raspberry-pi/
│
├── README.md
│
├── images/
│   ├── 01_raspberry_pi_camera_setup.jpg
│   ├── 02_5v_5a_power_supply.jpg
│   ├── 03_robotic_arm_prototype.jpg
│   ├── 04_servo_joint_detail.jpg
│   └── 05_raspberry_pi_4_model_b.jpg
│
├── src/
│   └── robotic_arm.py
│
├── docs/
│   └── project_report.pdf
│
└── requirements.txt
```

---

## ▶️ Running the Project

### 1. Prepare Raspberry Pi

Install Raspberry Pi OS/Raspbian and enable the required GPIO access.

### 2. Install Python Dependencies

The software uses:

```text
RPi.GPIO
pigpio
```

and Python standard-library modules:

```text
time
math
```

### 3. Connect Hardware

Connect:

- Servo control signals → Raspberry Pi GPIO
- HC-SR04 TRIG → GPIO output
- HC-SR04 ECHO → GPIO input through a voltage divider
- Servo power → separate suitable supply
- Raspberry Pi → regulated 5V supply
- Common GND → Raspberry Pi, sensor, and servo system

### 4. Check GPIO Configuration

The supplied code defines:

| Function | BCM GPIO |
|---|---:|
| Base servo | 18 |
| Shoulder servo | 12 |
| Elbow servo | 13 |
| Gripper servo | 19 |
| HC-SR04 TRIG | 23 |
| HC-SR04 ECHO | 24 |

> Always verify your physical wiring and servo requirements before powering the circuit.

### 5. Run the Control Program

The program continuously measures distance. When an object is detected below the configured threshold, the arm executes the programmed movement and gripper sequence.

---

## 📝 Important Implementation Note

The project report contains a few inconsistencies between different sections. In particular:

- The mechanical design describes a **5-DOF arm**, while the supplied Python control code explicitly defines GPIO channels for **base, shoulder, elbow, and gripper**.
- One results section refers to the controller as an **Arduino Uno**, while the rest of the report and the supplied code use a **Raspberry Pi**.
- The code shown in the report imports `pigpio`, `time`, and `RPi.GPIO`; the inverse-kinematics functions also use `math`, so `import math` is required when running that code.
- The report describes an L298N as a servo-control interface, although dedicated servo drivers are generally more appropriate for multi-servo PWM control.

These points are worth cleaning up before presenting the repository as a final polished implementation.

---

## 📚 Project Documentation

The detailed project report covers:

- Robotic-arm design
- Mechanical construction
- Electrical architecture
- HC-SR04 sensing
- Servo control
- Inverse kinematics
- Software methodology
- Testing and calibration
- Results and challenges
- Applications and future improvements

---

## 👨‍💻 Author

**Kumar Harshit**

Robotics • Embedded Systems • Computer Vision • Machine Learning

---

## ⭐ Key Takeaway

This project demonstrates how a **Raspberry Pi + ultrasonic sensing + PWM servo control + inverse kinematics** can be combined to create a low-cost robotic manipulation platform.

It establishes a foundation for extending the prototype toward **camera-based object detection, closed-loop control, sensor fusion, and intelligent robotic manipulation**.
