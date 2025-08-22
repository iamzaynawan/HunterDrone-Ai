"""
HunterDrone AI - Python Controller

This script uses YOLOv8 for drone detection and communicates with Arduino
to control a pan-tilt system, buzzer, and firing mechanism.
"""

from ultralytics import YOLO
import cv2
import serial
import time

# === Serial Setup ===
try:
    arduino = serial.Serial('COM3', 9600, timeout=1)  # Update COM port if needed
    time.sleep(2)  # Allow Arduino to reset
    print("[INFO] Connected to Arduino on COM3")
except Exception as e:
    print(f"[ERROR] Could not connect to Arduino: {e}")
    exit()

# === Load YOLO Model ===
model = YOLO('drone_detect_nano.pt')  # Trained model file
print("[INFO] YOLO model loaded")

# === Camera Setup ===
cap = cv2.VideoCapture(0)  # Default webcam
frame_width, frame_height = 640, 480
center_x, center_y = frame_width // 2, frame_height // 2
CENTER_TOLERANCE = 60
CONFIDENCE_THRESHOLD = 0.6

# === Servo Angles ===
pan_angle, tilt_angle = 90, 90
last_detect_time = time.time()

print("[INFO] Starting Drone Detection... Press 'q' to quit.")

while True:
    ret, frame = cap.read()
    if not ret:
        print("[ERROR] Camera not accessible")
        break

    # Run YOLO detection
    results = model(frame, verbose=False)[0]
    fire = 0
    drone_found = False

    for box in results.boxes:
        cls_id = int(box.cls[0])
        class_name = model.names[cls_id]
        conf = float(box.conf[0])

        # Only detect drones above confidence threshold
        if class_name.lower() != "drone" or conf < CONFIDENCE_THRESHOLD:
            continue

        x1, y1, x2, y2 = map(int, box.xyxy[0])
        cx, cy = (x1 + x2) // 2, (y1 + y2) // 2

        # === Draw Bounding Box & Label ===
        label = f"{class_name} {int(conf * 100)}%"
        cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
        cv2.putText(frame, label, (x1, y1 - 10),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)
        cv2.circle(frame, (cx, cy), 5, (0, 0, 255), -1)

        # === Adjust Servo Angles to Track Drone ===
        if cx < center_x - CENTER_TOLERANCE:
            pan_angle += 2
        elif cx > center_x + CENTER_TOLERANCE:
            pan_angle -= 2

        if cy < center_y - CENTER_TOLERANCE:
            tilt_angle += 2
        elif cy > center_y + CENTER_TOLERANCE:
            tilt_angle -= 2

        # Clamp angles to valid range
        pan_angle = max(0, min(180, pan_angle))
        tilt_angle = max(0, min(180, tilt_angle))

        # === Fire if Drone is Centered ===
        if abs(cx - center_x) < CENTER_TOLERANCE and abs(cy - center_y) < CENTER_TOLERANCE:
            fire = 1

        drone_found = True
        last_detect_time = time.time()
        break  # Use only the first detected drone

    # === Command Format: "pan,tilt,fire" ===
    if not drone_found and time.time() - last_detect_time > 2:
        cmd = "-1,-1,0\n"  # Patrol mode
    else:
        cmd = f"{pan_angle},{tilt_angle},{fire}\n"

    arduino.write(cmd.encode())

    # Show camera feed
    cv2.imshow("HunterDrone AI - Drone Tracker", frame)
    if cv2.waitKey(1) & 0xFF == ord('q'):
        print("[INFO] Exiting...")
        break

cap.release()
cv2.destroyAllWindows()
arduino.close()
