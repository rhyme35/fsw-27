#include <Wire.h>
#include "sensor.h"


//BME280 class

void BME_sensor::initBME280() {
  if (!bme.begin()) Serial.println("Sensor A connect failed");
  Serial.println("Initialized BME _/");
}

float BME_sensor::get_altitude(float pressure) {
  return 44330 * (1.0 - pow(pressure / seaLevelPressure, 0.1903));
}

void BME_sensor::getData(float BMEdata[]) {
  BME280::TempUnit tempUnit(BME280::TempUnit_Celsius);
  BME280::PresUnit presUnit(BME280::PresUnit_Pa);

  bme.read(BMEdata[1], BMEdata[0], BMEdata[2], tempUnit, presUnit);
}

float BME_sensor::getDescentRate(float persAltitude, float presTime) {
  float descentRate = (persAltitude - prevAltitude) / ((presTime - prevTime) / 1000);
  prevAltitude = persAltitude;
  prevTime = presTime;
  return descentRate;
}

void BME_sensor::setSeaLevelPressure(float p) {
  seaLevelPressure = p;
}

float BME_sensor::getSeaLevelPressure() {
  return seaLevelPressure;
}

//MPU9250 class

void MPU::init() {
  delay(2000);
  if (!mpu.setup(mpuAddress)) {
    Serial.println("Gyro sensor connect failed");
  }
  Serial.println("Initialized MPU _/");
//  mpu.setAccBias(94.58, 39.28, 10.00);
//  mpu.setGyroBias(-0.12, -0.15, -0.20);
//  mpu.setMagBias(-147.78, 37.68, 390.88);
}

float mapping(float a) {
  if (a >= 270 && a <= 360) {
    a = map(a, 270, 360, -90, 0);
  } else if (a >= 90 && a <= 270) {
    a = map(a, 90, 270, 90, -90);
  } else {
    a = a;
  }
  return a;
}

void MPU::get_gyro_data(float data[]) {
  if (mpu.update()) {
    data[0] = mpu.getAccX();
    data[1] = mpu.getAccY();
    data[2] = mpu.getAccZ();
    data[3] = mpu.getGyroX();
    data[4] = mpu.getGyroY();
    data[5] = mpu.getGyroZ();
  }
}


void MPU::get_mag_data(float data[]) {
  if (mpu.update()) {
    data[0] = mpu.getYaw();
    data[1] = mpu.getPitch();
    data[2] = mpu.getRoll();
    data[3] = mpu.getMagX();
    data[4] = mpu.getMagY();
    data[5] = mpu.getMagZ();
  }
}

void MPU::calibrateGYRO() {
  //  Serial.println("Accel Gyro calibration will start in 5sec.");
  mpu.verbose(false);
  delay(2000);
  mpu.calibrateAccelGyro();
  //  Serial.println("Mag calibration will start in 2sec.");
  delay(2000);
  //  mpu.calibrateMag();

  int count = 1;
  float prev = 0;
  while (1) {
    if ((millis() - prev) > 25) {
      mpu.update();
      float a, b, c;
      a = mpu.getYaw();
      b = mpu.getPitch();
      c = mpu.getRoll();
      if (count > 300) {
        ERROR[0] += a;
        ERROR[1] += b;
        ERROR[2] += c;
      }
      count++;
      prev = millis();
    }
    if (count == 305) {
      ERROR[0] = ERROR[0] / 5;
      ERROR[1] = ERROR[1] / 5;
      ERROR[2] = ERROR[2] / 5;
      break;
    }
  }
  //  Serial.println("Calibration complete.");
}

//GPS class

void GPS::GPS_init() {
  gpsSerial->begin(9600, SERIAL_8N1, RXPin, TXPin);  // Start communication with GPS module
  Serial.println("Initialized GPS _/");
}

void GPS::getGPSData(float data[], int time_data[]) {
  while (gpsSerial->available() > 0) {
    if (gpsData.encode(gpsSerial->read())) {
      if (gpsData.location.isValid()) {
        latitude = gpsData.location.lat();
        longitude = gpsData.location.lng();
        alt = gpsData.altitude.meters();
        stationID = gpsData.course.deg();
        SATS = gpsData.satellites.value();
      }
      if (gpsData.time.isValid()) {
        hh = gpsData.time.hour();
        mm = gpsData.time.minute();
        ss = gpsData.time.second();
      }
    }
  }
  data[0] = latitude;
  data[1] = longitude;
  data[2] = alt;
  data[3] = stationID;
  data[4] = SATS;
  time_data[0] = hh;
  time_data[1] = mm;
  time_data[2] = ss;
}

//Gimbal class
void GIMBAL::gimbal_init(int pins[]) {
  for (int i = 0; i < 3; i++) {
    servo_pins[i] = pins[i];
  }
  servoYaw.attach(servo_pins[0]);
  servoPitch.attach(servo_pins[1]);
  servoRoll.attach(servo_pins[2]);
}

void GIMBAL::gimbal_write(float ypr[]) {
  servoPitch.write(map(mapping(ypr[1]), -90, 90, 180, 0));
  servoRoll.write(map(mapping(ypr[2]), -90, 90, 180, 0));
  //  servoYaw.write(map(ypr[0], -90, 90, 180, 0));
  mapped_ypr[0] = mapped_ypr[0] - (prev_ypr[0] - ypr[0]);
  servoYaw.write(mapped_ypr[0]);

  prev_ypr[0] = ypr[0];
}

//SD_CARD class

#define HSPI_MOSI 13
#define HSPI_MISO 12
#define HSPI_SCK 14
SPIClass hspi(HSPI);


bool SD_CARD::initSD() {
  hspi.begin(HSPI_SCK, HSPI_MISO, HSPI_MOSI, SD_CS);
  if (!SD.begin(SD_CS, hspi)) { // Use the HSPI instance
    Serial.println("SD card initialization failed! SD logging disabled.");
    available = false;
  } else {
    Serial.println("SD card initialized.");
    available = true;
  }
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  hspi.end();
  return available;
}

void SD_CARD::CSVwrite(String data[]) {
  if (!available) return;  // no card -> skip logging
  hspi.begin(HSPI_SCK, HSPI_MISO, HSPI_MOSI, SD_CS);
  if (!SD.exists(filename)) {
    dataFile = SD.open(filename, FILE_WRITE);
    if (dataFile) {
      dataFile.println("TEAM_ID, MISSION_TIME, PACKET_COUNT, MODE, STATE, ALTITUDE, TEMPERATURE, PRESSURE, VOLTAGE, GYRO_R, GYRO_P, GYRO_Y, ACCEL_R, ACCEL_P, ACCEL_Y, MAG_R, MAG_P, MAG_Y, AUTO_GYRO_ROTATION_RATE, GPS_TIME, GPS_ALTITUDE, GPS_LATITUDE, GPS_LONGITUDE, GPS_SATS, CMD_ECHO, YAW, PITCH, ROLL, CMD_INT, DESCENT_RATE");
      dataFile.flush();
      dataFile.close();
    } else {
      Serial.println(F("Error creating the file."));
    }
  }

  dataFile = SD.open(filename, FILE_WRITE);
  if (dataFile) {
    dataFile.seek(dataFile.size());
    dataFile.println(data[0] + data[1] + "," + data[2]);
    dataFile.flush();
    dataFile.close();
  } else {
    Serial.println(F("Error opening file."));
  }
  hspi.end();
}

void SD_CARD::CSVread(String* lastLine) {
  if (!available) return;  // no card -> nothing to read
  hspi.begin(HSPI_SCK, HSPI_MISO, HSPI_MOSI, SD_CS);
  String currentLine = "";
  dataFile = SD.open(filename, FILE_READ);
  if (!dataFile) {
    Serial.println("Error opening file");
    hspi.end();
    return;
  }
  while (dataFile.available()) {
    currentLine = dataFile.readStringUntil('\n');
  }
  if (currentLine.length() > 0) {
    *lastLine = currentLine;
  }
  dataFile.close();
  hspi.end();
}


//RTC class

void RTC::initRTC() {
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, let's set the time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  Serial.println("Initialized RTC _/");
}

void RTC::getTime(int time[]) {
  now = rtc.now();
  time[0] = now.hour();
  time[1] = now.minute();
  time[2] = now.second();
}

void RTC::adjustTime(int time[], bool val) {
  if (val) {
    rtc.adjust(DateTime(2025, 2, 12, time[0], time[1], time[2]));
  }
}


//INA219 class

void INA219::initINA() {
  Wire.begin();
  if (!ina219.begin()) {
    Serial.println("Failed to find INA219 chip");
  } else {
    Serial.println("INA219 initialized!");
  }
}

void INA219::getData(float data[]) {
  data[0] = ina219.getBusVoltage_V();
  data[1] = ina219.getCurrent_mA();
}


//A3144 class

volatile unsigned long pulseCount = 0; // Make it volatile

// Global function for the interrupt service routine (ISR)
void IRAM_ATTR countPulse() {
  pulseCount++;
}

void A3144::initHall() {
  pinMode(HALL_SENSOR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(HALL_SENSOR_PIN), countPulse, FALLING);
}

float A3144::getDPS() {
  unsigned long currentTime = millis();
  unsigned long elapsedTime = currentTime - lastTime;
  if (elapsedTime >= 500) {
    DPS = (1000*pulseCount / elapsedTime) * 360.0;
    pulseCount = 0;
    lastTime = currentTime;
  }
  return DPS;  // always return a value (missing return here was undefined behaviour)
}

int A3144::getPulse() {
  return pulseCount;
}
