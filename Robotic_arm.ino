import pigpio
import time
import RPi.GPIO as GPIO

# GPIO pin setup
BASE_PIN = 18
SHOULDER_PIN = 12
ELBOW_PIN = 13
GRIPPER_PIN = 19

TRIG_PIN = 23
ECHO_PIN = 24

# Arm segment lengths in cm (adjust these to your actual measurements)
L1 = 10 # shoulder to elbow
L2 = 10 # elbow to gripper

# Initialize pigpio and GPIO
pi = pigpio.pi()
GPIO.setmode(GPIO.BCM)
GPIO.setup(TRIG_PIN, GPIO.OUT)
GPIO.setup(ECHO_PIN, GPIO.IN)

def angle_to_pulse(angle):
    return int(500 + (angle / 180.0) * 2000)

def move_servo(pin, angle):
    angle = max(0, min(angle, 180)) # Clamp angle
    pi.set_servo_pulsewidth(pin, angle_to_pulse(angle))
    time.sleep(0.1)

def move_arm(x, y):
    try:
        base_angle = math.degrees(math.atan2(y, x)) # Base rotation in XY plane
        r = math.hypot(x, y)
        if r > (L1 + L2):
            print("Target out of reach.")
            return

        cos_angle2 = (r*2 - L12 - L2*2) / (2 * L1 * L2)
        angle2 = math.acos(cos_angle2)
        angle1 = math.atan2(y, x) - math.acos((r*2 + L12 - L2*2) / (2 * L1 * r))

        shoulder_angle = math.degrees(angle1)
        elbow_angle = math.degrees(angle2)

        # Convert to servo-compatible angles
        shoulder_servo_angle = 90 - shoulder_angle # adjust offset as needed
        elbow_servo_angle = 180 - elbow_angle # elbow bends inward

        print(f"Base: {base_angle:.2f}, Shoulder: {shoulder_servo_angle:.2f}, Elbow: {elbow_servo_angle:.2f}")

        move_servo(BASE_PIN, base_angle)
        move_servo(SHOULDER_PIN, shoulder_servo_angle)
        move_servo(ELBOW_PIN, elbow_servo_angle)

    except Exception as e:
        print("IK Error:", e)

def move_gripper(opened=True):
    angle = 60 if opened else 120
    move_servo(GRIPPER_PIN, angle)

def measure_distance():
    GPIO.output(TRIG_PIN, False)
    time.sleep(0.05)
    GPIO.output(TRIG_PIN, True)
    time.sleep(0.00001)
    GPIO.output(TRIG_PIN, False)

    timeout = time.time() + 0.05
    while GPIO.input(ECHO_PIN) == 0:
        pulse_start = time.time()
        if pulse_start > timeout:
            return None

    while GPIO.input(ECHO_PIN) == 1:
        pulse_end = time.time()
        if pulse_end > timeout:
            return None

    pulse_duration = pulse_end - pulse_start
    distance = round(pulse_duration * 17150, 2)
    return distance

try:
    while True:
        dist = measure_distance()
        if dist and dist < 10:
            print(f"Object at {dist} cm")

            # Example coordinates where object is assumed (customize for actual scene)
            x_target = 10
            y_target = 10

            move_arm(x_target, y_target)
            move_gripper(opened=False)
            time.sleep(1)
            move_gripper(opened=True)

            # Optionally return to default position
            move_arm(10, 5)

        else:
            print("Scanning...")
        time.sleep(0.5)

except KeyboardInterrupt:
    print("Exiting...")
    pi.stop()
    GPIO.cleanup()
