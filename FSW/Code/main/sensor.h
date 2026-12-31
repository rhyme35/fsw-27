#ifndef SENSOR_H
#define SENSOR_H
#include <Arduino.h>
#include <Wire.h>
#include "I2Cdev.h"
#include <ESP32Servo.h>
#include <TinyGPS++.h>
#include <SD.h>
#include <HardwareSerial.h>
#include <MPU9250.h>
#include <SPI.h>
#include "BME280I2C.h"
#include <RTClib.h>
#include <Adafruit_INA219.h>

#ifdef defined(SAMD)
 #define SerialPort SerialUSB
#else
  #define SerialPort Serial
#endif


class BME_sensor {
  public:
    void initBME280();
    void getData(float BMEdata[]);
    float get_altitude(float pressure);
    float getDescentRate(float persAltitude, float presTime);
    void setSeaLevelPressure(float p);
    float getSeaLevelPressure();
  private:
    BME280I2C bme;
    float seaLevelPressure = 101325;  // Pa
    float prevTime=0;
    float prevAltitude=0;
};

class MPU {
  public:
    void init();
    void get_gyro_data(float data[]);
    void calibrateGYRO();
    void get_mag_data(float data[]);
  private:
    MPU9250 mpu;
    uint8_t mpuAddress = 0x69;
    float ERROR[3]={0,0,0};
};


class INA219 {
  public:
    void initINA();
    void getData(float inaData[]);
  private:
    Adafruit_INA219 ina219;
};

class MS4525DO {

};

class RTC {
  public:
    void initRTC();
    void getTime(int time[]);
    void adjustTime(int time[], bool val);
  private:
    RTC_DS3231 rtc;
    DateTime now;
    int hh;
    int mm;
    int ss;
};

#define RXPin 18
#define TXPin 19
class GPS {
  public:
    void getGPSData(float data[], int time_data[]);
    void GPS_init();
  private:

    HardwareSerial *gpsSerial=&Serial1;  // Declare as a pointer
    TinyGPSPlus gpsData;
    float latitude;
    float longitude;
    float alt;
    float stationID;
    int SATS;
    int hh;
    int mm;
    int ss;
    
};

class GIMBAL {
  public:
    void gimbal_init(int pins[]);
    void gimbal_write(float rpy[]);
  private:
    int servo_pins[3];
    float prev_ypr[3];
    float mapped_ypr[3]={90,0,0};
    Servo servoYaw;
    Servo servoPitch;
    Servo servoRoll;
};


class SD_CARD {
  public:
    bool initSD();
    void CSVwrite(String data[]);
    void CSVread(String* lastLine);
    bool isAvailable() const { return available; }
  private:
    bool available = false;  // true only if SD.begin() succeeded
    const int SD_CS  = 5;
    File dataFile;
    const char* filename = "/Flight_3196.csv";

};

class A3144{
  public:
    void initHall();
    float getDPS();
    int getPulse();
  private:
    const int HALL_SENSOR_PIN = 34;
    unsigned long lastTime = 0;
    float DPS = 0;
};

#endif // SENSOR_H
