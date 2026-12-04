#include <Wire.h>


// incorporates average throttle

const int MPU_addr = 0x68;
float targetAngle = 0;
const float driftGain = -0.13;
const float proportional = -5.3;
const float derivative = 2.25;
int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;
unsigned long lastTime = 0;
float angle = 0;
float gyroOffset = 0;
bool cutoff = false;

bool balancing = false;

unsigned long ticker = 0;
unsigned long resumeTicks = 0;

const float biasSpeed = 44;
const float MAX_PERCENT = 75.0; 
const float MIN_PERCENT = 26.0;

float throttle = biasSpeed;
float aveThrottle = biasSpeed;

void setThrottle(float percent) {
  if (percent == 0) {
    float pulseUs = 1500.0 + percent * 5.0;
    OCR1A = (uint16_t)(pulseUs * 2);     
  } else {
    percent = constrain(percent, MIN_PERCENT, MAX_PERCENT); 
    float pulseUs = 1500.0 + percent * 5.0;
    OCR1A = (uint16_t)(pulseUs * 2);       
  } 
}

void escBegin() {
  pinMode(9, OUTPUT);
  TCCR1A = _BV(COM1A1) | _BV(WGM11);             // fast PWM, output on pin 9
  TCCR1B = _BV(WGM13) | _BV(WGM12) | _BV(CS11);  // 2 ticks per microsecond
  ICR1 = 4999;                                   // 5000 ticks = 2500 µs = 400 Hz
  setThrottle(0);                                // 1500 µs = stop / arming signal
}

void readMPU() {
  Wire.beginTransmission(MPU_addr);
  Wire.write(0x3B);
  Wire.endTransmission(true);
  Wire.requestFrom(MPU_addr, 14, true);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();
  Tmp = Wire.read() << 8 | Wire.read();
  GyX = Wire.read() << 8 | Wire.read();
  GyY = Wire.read() << 8 | Wire.read();
  GyZ = Wire.read() << 8 | Wire.read();
}

void setup() {
  pinMode(A4, INPUT_PULLUP);
  pinMode(A5, INPUT_PULLUP);
  pinMode(13, OUTPUT);

  Serial.begin(115200);

  escBegin();
  Serial.println("Plug in lipo and wait for motor to ramp up. ");
  for (int i = 0; i < 4; i++) {
   digitalWrite(13, HIGH);
   delay(500);
   digitalWrite(13, LOW);
   delay(500);
  }

  Wire.begin();
  Wire.setWireTimeout(3000, true);

  Wire.beginTransmission(MPU_addr);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  delay(100);

  // Calibrate gyro offset
  Serial.println("Starting Calibration...");
  long sum = 0;
  for (int i = 0; i < 500; i++) {
   readMPU();
   sum += GyX;
   digitalWrite(13, (i / 25) % 2);
   delay(2);
  }
  gyroOffset = (float)sum / 500.0;
  digitalWrite(13, LOW);
  Serial.print("Calibration Complete. Offset: ");
  Serial.println(gyroOffset, 2);

  // Find initial angle
  float pi = 3.14159;
  float ay = (float)AcY / 16384;
  float az = (float)AcZ / 16384;
  float radAngle = atan2(ay, az);
  angle = radAngle * 180 / pi;
  Serial.print("Initial angle: ");
  Serial.println(angle, 2);

  // Motor Ramp Up
  Serial.print("Starting motor in 3...");
  digitalWrite(13, HIGH);
  delay(300);
  digitalWrite(13, LOW);
  delay(300);
  Serial.print("2...");
  digitalWrite(13, HIGH);
  delay(300);
  digitalWrite(13, LOW);
  delay(300);
  Serial.println("1...");
  digitalWrite(13, HIGH);
  delay(300);
  digitalWrite(13, LOW);
  delay(300);

  setThrottle(28);
  delay(300);
  setThrottle(34);
  delay(300);
  setThrottle(40);
  delay(300);
  setThrottle(43);
  delay(300);
  setThrottle(biasSpeed);
  delay(300);
  Serial.println("Bias Speed achieved. Hold robot level to initial balancing. ");

  lastTime = micros();
}

void loop() {
  unsigned long currentTime = micros();
  if (currentTime - lastTime < 5000) return;

  ticker = ticker + 1;

  if (cutoff) {
    setThrottle(biasSpeed);
    delay(500);
    setThrottle(MIN_PERCENT);
    delay(500);
    while (true) {
      setThrottle(0);
      delay(500);
    }
  }

  readMPU();

  float gx = ((float)GyX - gyroOffset) / 131.0;
  float gy = (float)GyY / 131.0;
  float gz = (float)GyZ / 131.0;

  float pi = 3.14159;
  float dt = (currentTime - lastTime) / 1000000.0;

  lastTime = currentTime;

  float gyroAngle = angle + gx * dt;

  float ax = (float)AcX / 16384;
  float ay = (float)AcY / 16384;
  float az = (float)AcZ / 16384;

  float accelAngle = atan2(ay, az) * 180 / pi;

  angle = 0.98 * gyroAngle + 0.02 * accelAngle;

  if (balancing) {
    float error = targetAngle - angle;

    throttle += ((proportional * error) + (derivative * gx)) * dt;
    throttle = constrain(throttle, MIN_PERCENT, MAX_PERCENT);

    aveThrottle += (throttle - aveThrottle) * 0.08;

    if (ticker - resumeTicks > 100) {
      targetAngle = driftGain * (aveThrottle - biasSpeed);
      targetAngle = constrain(targetAngle, -1.7, 1.7);
    }

    if (!cutoff) {
     setThrottle(throttle);
     if (ticker == 1) {
       Serial.print("Initial response: ");
       Serial.println(throttle);
      }
    }

    if (abs(error) > 27.5) {
      balancing = false;
    }
  } else {
    setThrottle(biasSpeed);
    throttle = biasSpeed;

    if (abs(angle) < 3 && abs(gx) < 3) {
      balancing = true;
      resumeTicks = ticker;
    }
  }


  if (ticker > 9600) {
    cutoff = true;
  }

  if (ticker % 10 == 0) {
    // Serial.print("ANGLE: ");

    Serial.print(angle, 2);

    // Serial.print(" Response: ");

    Serial.print(" ");
    Serial.print(accelAngle, 2);

    Serial.print(" ");
    Serial.print(throttle);

    Serial.print(" ");
    Serial.print(-35);
    Serial.print(" ");
    Serial.println(100);


    // Serial.print(", ");
    // Serial.print("X Angular Accel");
    // Serial.println(gx, 2);
  };
}