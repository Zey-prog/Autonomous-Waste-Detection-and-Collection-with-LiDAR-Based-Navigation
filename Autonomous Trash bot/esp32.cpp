/*
 * ESP32 Motor & Servo Server with Continuous Ultrasonic Streaming
 * ESP32-WROOM-32 (38-pin)
 * 
 * Features:
 * - 2x DC Motors (PWM control)
 * - 4x Servos via PCA9685
 * - 3x Ultrasonic Sensors with separate triggers
 * - Continuous ultrasonic data streaming to Python client
 * - Buzzer output
 * - TCP command server
 * 
 * Ultrasonic Streaming Format: "U:gripper_cm,trash_cm,bin_cm\n"
 * Stream Interval: 50ms
 */

#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// ================ WiFi Configuration ================
const char* WIFI_SSID     = "AUTOBOT";
const char* WIFI_PASSWORD = "H3soyam123";
const uint16_t SERVER_PORT = 5050;

// ================ Servo Configuration ================
#define SERVO_BASE_ID      0
#define SERVO_SHOULDER_ID  1
#define SERVO_GRIP_ID      2
#define SERVO_WRIST_ID     3

// Servo angles for different poses
#define SEARCH_BASE_ANGLE      140
#define SEARCH_SHOULDER_ANGLE  180
#define SEARCH_WRIST_ANGLE     90
#define GRIP_OPEN_ANGLE        40
#define GRIP_CLOSED_ANGLE      110

// ================ Motor Pins ================
// Motor A (Left)
const int A_IN1 = 18;
const int A_IN2 = 19;
const int A_PWM = 27;

// Motor B (Right)
const int B_IN1 = 16;
const int B_IN2 = 17;
const int B_PWM = 26;

// ================ Ultrasonic Sensors - Separate Trigger Pins ================
// Trigger pins (OUTPUT)
const int US_TRIG_GRIPPER = 23;   // Gripper sensor trigger
const int US_TRIG_TRASH   = 25;   // Trash sensor trigger
const int US_TRIG_BIN     = 32;   // Bin sensor trigger

// Echo pins (INPUT with interrupt)
const int US_ECHO_GRIPPER = 36;   // Gripper sensor echo
const int US_ECHO_TRASH   = 39;   // Trash sensor echo
const int US_ECHO_BIN     = 34;   // Bin sensor echo

// ================ Ultrasonic Measurement Variables ================
// Current distances (volatile for ISR access)
volatile float gripperDistanceCm = 999.0;
volatile float trashDistanceCm   = 999.0;
volatile float binDistanceCm     = 999.0;

// Non-blocking trigger timing
unsigned long lastGripperTrigger = 0;
unsigned long lastTrashTrigger   = 0;
unsigned long lastBinTrigger     = 0;

// Update intervals (ms)
const unsigned long GRIPPER_INTERVAL = 50;   // 50ms - fastest for collection
const unsigned long TRASH_INTERVAL   = 60;   // 60ms - for approach
const unsigned long BIN_INTERVAL     = 100;  // 100ms - constant monitoring

// Echo timing for interrupt handlers
volatile unsigned long gripperEchoStart = 0;
volatile unsigned long trashEchoStart   = 0;
volatile unsigned long binEchoStart     = 0;

// Flags for new readings
volatile bool gripperReadingReady = false;
volatile bool trashReadingReady   = false;
volatile bool binReadingReady     = false;

// ================ Buzzer ================
const int BUZZER_PIN = 13;

// ================ PCA9685 Servo Driver ================
const int I2C_SDA = 21;
const int I2C_SCL = 22;
Adafruit_PWMServoDriver pwm(0x40);

// Servo pulse width range (for 50Hz)
const int SERVO_MIN_PULSE = 150;   // 0.5ms - 0 degrees
const int SERVO_MAX_PULSE = 600;   // 2.5ms - 180 degrees

// Current servo positions
int currentAngles[16];

// ================ Safety Watchdog ================
unsigned long lastCmdMs = 0;
const unsigned long COMMAND_WATCHDOG_MS = 500;

// ================ TCP Server ================
WiFiServer server(SERVER_PORT);
WiFiClient client;

// ================ Data Streaming ================
unsigned long lastStreamTime = 0;
const unsigned long STREAM_INTERVAL = 50;   // Stream data every 50ms
bool streamEnabled = false;

// ================ Servo Utilities ================

/**
 * Convert angle (0-180) to PWM pulse width
 */
uint16_t angleToPulse(int angle) {
  angle = constrain(angle, 0, 180);
  return SERVO_MIN_PULSE + 
         (angle / 180.0) * (SERVO_MAX_PULSE - SERVO_MIN_PULSE);
}

/**
 * Move servo smoothly to target angle
 */
void servoMoveSmooth(int id, int target, int speed) {
  if (id < 0 || id >= 16) return;
  
  int cur = currentAngles[id];
  if (cur == target) return;
  
  int step = (target > cur) ? 1 : -1;
  speed = constrain(speed, 5, 100);

  while (cur != target) {
    cur += step;
    pwm.setPWM(id, 0, angleToPulse(cur));
    delay(speed);
  }
  currentAngles[id] = target;
}

// ================ Motor Control ================

/**
 * Set motor speed and direction
 * speed: -255 to 255 (negative = reverse)
 */
void setMotor(int in1, int in2, int pwmPin, int speed) {
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    ledcWrite(pwmPin, speed);
  }
  else if (speed < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    ledcWrite(pwmPin, -speed);
  }
  else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    ledcWrite(pwmPin, 0);
  }
}

void setMotorA(int s) { setMotor(A_IN1, A_IN2, A_PWM, s); }
void setMotorB(int s) { setMotor(B_IN1, B_IN2, B_PWM, s); }

void stopAllMotors() {
  setMotorA(0);
  setMotorB(0);
}

// ================ Buzzer Control ================

void buzzerBeep(bool on) {
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}

// ================ Ultrasonic Sensor - Interrupt Handlers ================

/**
 * Gripper ultrasonic echo interrupt handler
 */
void IRAM_ATTR handleGripperEcho() {
  if (digitalRead(US_ECHO_GRIPPER) == HIGH) {
    gripperEchoStart = micros();
  } else {
    if (gripperEchoStart > 0) {
      unsigned long duration = micros() - gripperEchoStart;
      gripperDistanceCm = (duration * 0.0343) / 2.0;
      gripperReadingReady = true;
      gripperEchoStart = 0;
    }
  }
}

/**
 * Trash ultrasonic echo interrupt handler
 */
void IRAM_ATTR handleTrashEcho() {
  if (digitalRead(US_ECHO_TRASH) == HIGH) {
    trashEchoStart = micros();
  } else {
    if (trashEchoStart > 0) {
      unsigned long duration = micros() - trashEchoStart;
      trashDistanceCm = (duration * 0.0343) / 2.0;
      trashReadingReady = true;
      trashEchoStart = 0;
    }
  }
}

/**
 * Bin ultrasonic echo interrupt handler
 */
void IRAM_ATTR handleBinEcho() {
  if (digitalRead(US_ECHO_BIN) == HIGH) {
    binEchoStart = micros();
  } else {
    if (binEchoStart > 0) {
      unsigned long duration = micros() - binEchoStart;
      binDistanceCm = (duration * 0.0343) / 2.0;
      binReadingReady = true;
      binEchoStart = 0;
    }
  }
}

// ================ Ultrasonic Sensor - Trigger Functions ================

/**
 * Send trigger pulse to ultrasonic sensor
 */
void triggerUltrasonic(int triggerPin) {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
}

/**
 * Update all ultrasonic readings non-blocking
 * Called every loop iteration
 */
void updateUltrasonicReadings() {
  unsigned long now = millis();
  
  // Gripper sensor (50ms interval)
  if (now - lastGripperTrigger >= GRIPPER_INTERVAL) {
    triggerUltrasonic(US_TRIG_GRIPPER);
    lastGripperTrigger = now;
  }
  
  // Trash sensor (60ms interval)
  if (now - lastTrashTrigger >= TRASH_INTERVAL) {
    triggerUltrasonic(US_TRIG_TRASH);
    lastTrashTrigger = now;
  }
  
  // Bin sensor (100ms interval)
  if (now - lastBinTrigger >= BIN_INTERVAL) {
    triggerUltrasonic(US_TRIG_BIN);
    lastBinTrigger = now;
  }
}

/**
 * Stream ultrasonic data to connected client
 * Format: U:gripper_cm,trash_cm,bin_cm\n
 */
void streamUltrasonicData() {
  if (client && client.connected() && streamEnabled) {
    unsigned long now = millis();
    
    if (now - lastStreamTime >= STREAM_INTERVAL) {
      client.printf("U:%.1f,%.1f,%.1f\n", 
                    gripperDistanceCm, 
                    trashDistanceCm, 
                    binDistanceCm);
      lastStreamTime = now;
    }
  }
}

/**
 * Force immediate reading (blocking) - fallback method
 */
float readUltrasonicDirect(int triggerPin, int echoPin) {
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  
  if (duration == 0) {
    return 999.0;
  }
  
  return (duration * 0.0343) / 2.0;
}

// ================ Command Handler ================

/**
 * Process incoming commands from client
 */
void handleCommandLine(String line) {
  line.trim();
  if (!line.length()) return;

  lastCmdMs = millis();

  int sp = line.indexOf(' ');
  String cmd = (sp < 0) ? line : line.substring(0, sp);
  cmd.toUpperCase();

  // -------------------- Motor Commands --------------------
  if (cmd == "F" || cmd == "B" || cmd == "L" || cmd == "R" || cmd == "S") {
    int spd = (sp >= 0) ? line.substring(sp + 1).toInt() : 160;
    
    if (cmd == "F")      { setMotorA(spd);  setMotorB(spd); }
    else if (cmd == "B") { setMotorA(-spd); setMotorB(-spd); }
    else if (cmd == "L") { setMotorA(-spd); setMotorB(spd); }
    else if (cmd == "R") { setMotorA(spd);  setMotorB(-spd); }
    else                 { stopAllMotors(); }
    
    Serial.print("Motor: ");
    Serial.println(line);
  }
  
  // -------------------- Streaming Control --------------------
  else if (cmd == "STREAM_ON") {
    streamEnabled = true;
    client.print("STREAM_ON:OK\n");
    Serial.println("Streaming: ON");
  }
  else if (cmd == "STREAM_OFF") {
    streamEnabled = false;
    client.print("STREAM_OFF:OK\n");
    Serial.println("Streaming: OFF");
  }
  
  // -------------------- Single Ultrasonic Read --------------------
  else if (cmd == "GET") {
    client.printf("U:%.1f,%.1f,%.1f\n", 
                  gripperDistanceCm, 
                  trashDistanceCm, 
                  binDistanceCm);
  }
  else if (cmd == "GRIPPER") {
    client.printf("GRIPPER:%.1f\n", gripperDistanceCm);
  }
  else if (cmd == "TRASH") {
    client.printf("TRASH:%.1f\n", trashDistanceCm);
  }
  else if (cmd == "BIN") {
    client.printf("BIN:%.1f\n", binDistanceCm);
  }
  else if (cmd == "ALL") {
    client.printf("GRIPPER:%.1f TRASH:%.1f BIN:%.1f\n", 
                  gripperDistanceCm, trashDistanceCm, binDistanceCm);
  }
  
  // -------------------- Direct (Blocking) Ultrasonic Read --------------------
  else if (cmd == "GRIPPER_DIRECT") {
    float distance = readUltrasonicDirect(US_TRIG_GRIPPER, US_ECHO_GRIPPER);
    client.printf("GRIPPER_DIRECT:%.1f\n", distance);
  }
  else if (cmd == "TRASH_DIRECT") {
    float distance = readUltrasonicDirect(US_TRIG_TRASH, US_ECHO_TRASH);
    client.printf("TRASH_DIRECT:%.1f\n", distance);
  }
  else if (cmd == "BIN_DIRECT") {
    float distance = readUltrasonicDirect(US_TRIG_BIN, US_ECHO_BIN);
    client.printf("BIN_DIRECT:%.1f\n", distance);
  }
  else if (cmd == "ALL_DIRECT") {
    float gripper = readUltrasonicDirect(US_TRIG_GRIPPER, US_ECHO_GRIPPER);
    float trash = readUltrasonicDirect(US_TRIG_TRASH, US_ECHO_TRASH);
    float bin = readUltrasonicDirect(US_TRIG_BIN, US_ECHO_BIN);
    client.printf("GRIPPER:%.1f TRASH:%.1f BIN:%.1f\n", gripper, trash, bin);
  }
  
  // -------------------- Servo Commands --------------------
  else if (cmd == "SV") {
    int id, ang, spd;
    if (sscanf(line.substring(sp + 1).c_str(), "%d %d %d", &id, &ang, &spd) == 3) {
      Serial.printf("Servo %d -> %d° (speed %d)\n", id, ang, spd);
      servoMoveSmooth(id, ang, spd);
    }
  }
  
  // -------------------- Buzzer Commands --------------------
  else if (cmd == "BUZZER") {
    bool state = line.endsWith("ON");
    buzzerBeep(state);
    Serial.printf("Buzzer: %s\n", state ? "ON" : "OFF");
  }
  
  // -------------------- System Commands --------------------
  else if (cmd == "PING") {
    client.print("PONG\n");
    Serial.println("Ping");
  }
  else if (cmd == "STATUS") {
    client.print("STATUS: ESP32 Ready | 3x Ultrasonics (Streaming) | Servos Ready\n");
    client.print("Commands: STREAM_ON, STREAM_OFF, GET, GRIPPER, TRASH, BIN, ALL, SV, BUZZER, PING\n");
    client.print("Stream format: U:gripper,trash,bin (50ms interval)\n");
    Serial.println("Status sent");
  }
  else if (cmd == "ULTRASONIC_STATS") {
    client.printf("ULTRASONIC_STATS: Gripper=%lums Trash=%lums Bin=%lums Stream=%lums\n",
                  GRIPPER_INTERVAL, TRASH_INTERVAL, BIN_INTERVAL, STREAM_INTERVAL);
  }
  
  // -------------------- Unknown Command --------------------
  else {
    client.print("ERROR: Unknown command\n");
    Serial.print("Unknown: ");
    Serial.println(line);
  }
}

// ================ Setup ================

void setup() {
  Serial.begin(115200);
  Serial.println("\n========================================");
  Serial.println("ESP32 Motor & Servo Server");
  Serial.println("3x Ultrasonic Sensors - CONTINUOUS STREAMING");
  Serial.println("========================================");
  
  // ----- Initialize Motor Pins -----
  pinMode(A_IN1, OUTPUT);
  pinMode(A_IN2, OUTPUT);
  pinMode(B_IN1, OUTPUT);
  pinMode(B_IN2, OUTPUT);
  digitalWrite(A_IN1, LOW);
  digitalWrite(A_IN2, LOW);
  digitalWrite(B_IN1, LOW);
  digitalWrite(B_IN2, LOW);

  // ----- Initialize Ultrasonic Pins -----
  pinMode(US_TRIG_GRIPPER, OUTPUT);
  pinMode(US_TRIG_TRASH, OUTPUT);
  pinMode(US_TRIG_BIN, OUTPUT);
  
  pinMode(US_ECHO_GRIPPER, INPUT);
  pinMode(US_ECHO_TRASH, INPUT);
  pinMode(US_ECHO_BIN, INPUT);
  
  digitalWrite(US_TRIG_GRIPPER, LOW);
  digitalWrite(US_TRIG_TRASH, LOW);
  digitalWrite(US_TRIG_BIN, LOW);

  // ----- Attach Interrupts for Echo Pins -----
  attachInterrupt(digitalPinToInterrupt(US_ECHO_GRIPPER), handleGripperEcho, CHANGE);
  attachInterrupt(digitalPinToInterrupt(US_ECHO_TRASH), handleTrashEcho, CHANGE);
  attachInterrupt(digitalPinToInterrupt(US_ECHO_BIN), handleBinEcho, CHANGE);
  Serial.println("Ultrasonic interrupts attached");

  // ----- Initialize Buzzer -----
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // ----- Initialize PWM for Motors -----
  ledcAttach(A_PWM, 1000, 8);
  ledcAttach(B_PWM, 1000, 8);
  Serial.println("Motor PWM: 1kHz, 8-bit");

  // ----- Initialize I2C and PCA9685 for Servos -----
  Wire.begin(I2C_SDA, I2C_SCL);
  
  if (pwm.begin()) {
    pwm.setPWMFreq(50);
    Serial.println("PCA9685: OK @ 50Hz");
    
    // Initialize all servos to 90 degrees
    for (int i = 0; i < 16; i++) {
      currentAngles[i] = 90;
      pwm.setPWM(i, 0, angleToPulse(90));
    }
    delay(500);
    
    // Set search pose
    Serial.println("Setting search pose...");
    servoMoveSmooth(SERVO_BASE_ID, SEARCH_BASE_ANGLE, 30);
    servoMoveSmooth(SERVO_SHOULDER_ID, SEARCH_SHOULDER_ANGLE, 30);
    servoMoveSmooth(SERVO_GRIP_ID, GRIP_OPEN_ANGLE, 30);
    servoMoveSmooth(SERVO_WRIST_ID, SEARCH_WRIST_ANGLE, 30);
    Serial.println("Servos: Search pose set");
  } else {
    Serial.println("ERROR: PCA9685 initialization failed!");
  }

  // ----- Connect to WiFi -----
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi: CONNECTED");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi: FAILED");
    // Emergency beep pattern
    while(1) {
      buzzerBeep(true);
      delay(200);
      buzzerBeep(false);
      delay(800);
    }
  }

  // ----- Start TCP Server -----
  server.begin();
  Serial.print("TCP Server: port ");
  Serial.println(SERVER_PORT);
  
  // ----- Initialize Timers -----
  lastCmdMs = millis();
  lastGripperTrigger = millis();
  lastTrashTrigger = millis();
  lastBinTrigger = millis();
  lastStreamTime = millis();
  
  // ----- Startup Beep -----
  buzzerBeep(true);
  delay(100);
  buzzerBeep(false);
  
  Serial.println("\n=== SYSTEM READY ===");
  Serial.println("Ultrasonic Streaming Format: U:gripper,trash,bin");
  Serial.println("Stream Interval: 50ms");
  Serial.println("Send 'STREAM_ON' to enable, 'STREAM_OFF' to disable");
  Serial.println("========================================\n");
}

// ================ Main Loop ================

void loop() {
  // ----- Update Ultrasonic Readings (Always Running) -----
  updateUltrasonicReadings();
  
  // ----- Handle Client Connection -----
  if (!client || !client.connected()) {
    client = server.available();
    if (client) {
      Serial.println("Client: CONNECTED");
      streamEnabled = true;  // Auto-enable streaming
      
      client.print("ESP32 Ultrasonic Stream Server\n");
      client.print("Format: U:gripper_cm,trash_cm,bin_cm (50ms interval)\n");
      client.print("Commands: STREAM_ON, STREAM_OFF, GET, GRIPPER, TRASH, BIN, ALL, SV, BUZZER, PING, STATUS\n");
      client.print("Streaming: ENABLED\n");
    }
    return;
  }

  // ----- Stream Ultrasonic Data (If Enabled) -----
  streamUltrasonicData();

  // ----- Process Incoming Commands -----
  while (client.available()) {
    static String buf = "";
    char c = client.read();
    
    if (c == '\n' || c == '\r') {
      if (buf.length() > 0) {
        handleCommandLine(buf);
      }
      buf = "";
    } else if (c >= 32 && c <= 126) {
      buf += c;
    }
  }

  // ----- Motor Safety Watchdog -----
  if (millis() - lastCmdMs > COMMAND_WATCHDOG_MS) {
    stopAllMotors();
  }
  
  delay(10);
}