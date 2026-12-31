#include "cardinal.h"
#include "XBee.h"
#include "sensor.h"
#include <Wire.h>

// ---- Hardware bypass switches ----
// Set to false while the hardware is not connected. Set back to true for flight.
const bool ENABLE_SD_CARD     = false;  // no SD card in module -> no logging, no state recovery
const bool ENABLE_HALL_SENSOR = false;  // no hall sensor -> AUTO_GYRO_ROTATION_RATE = 0

Cardinal master;
XBee radio;
BME_sensor myBME;
Telemetry telData;
MPU myMPU;
GPS myGPS;
SD_CARD mySD;
RTC myRTC;
A3144 myHall;

void setup() {
Serial.begin(115200);
Wire.begin();
Serial.println("Welcome to CANSAT FSW");
master.init(&telData);
bool ifReset = false;
if (ENABLE_SD_CARD) {
  mySD.initSD();
  ifReset = master.StateRecovery(&mySD, &myBME, true);
} else {
  Serial.println("SD card bypassed: no logging, no state recovery");
}
myRTC.initRTC();
radio.initXBee();
int StartTime[3] = {0, 0, 0};
myRTC.adjustTime(StartTime, !ifReset);
Serial.println("Initializing sensors.....");
myBME.initBME280();
myMPU.init();
myMPU.calibrateGYRO();
myGPS.GPS_init();
if (ENABLE_HALL_SENSOR) {
  myHall.initHall();
} else {
  Serial.println("Hall sensor bypassed: rotation rate will read 0");
}
Serial.println("Initialization complete.\nStarting main loop");
}

void loop() {
float bmeData[3];
float gyroData[6];
String command;
String commandVector[5];
float gpsData[5];
int timeData[3];
if (radio.receive()) {
 radio.getCommandString(command);
 Serial.println("Received: " + command);
 splitString(command, ',', commandVector);
 master.updateCardinal(commandVector);
}
if (master.startSampling(millis())) {
 Serial.println(master.getCMDint(), BIN);
 master.startCamera();
 myBME.getData(bmeData);
 telData.TEMPERATURE = bmeData[0];
 master.SetPressure(bmeData[1]);
 master.setBME(&myBME);
 telData.ALTITUDE = myBME.get_altitude(telData.PRESSURE * 1000);
 myMPU.get_mag_data(gyroData);
 telData.YPR[0] = gyroData[0];
 telData.YPR[1] = gyroData[1];
 telData.YPR[2] = gyroData[2];
 telData.MAG[0] = gyroData[3];
 telData.MAG[1] = gyroData[4];
 telData.MAG[2] = gyroData[5];
 myMPU.get_gyro_data(gyroData);
 telData.ACCEL[0] = gyroData[0];
 telData.ACCEL[1] = gyroData[1];
 telData.ACCEL[2] = gyroData[2];
 telData.GYRO[0] = gyroData[3];
 telData.GYRO[1] = gyroData[4];
 telData.GYRO[2] = gyroData[5];
 myGPS.getGPSData(gpsData, timeData);
 telData.GPS_LATITUDE = gpsData[0];
 telData.GPS_LONGITUDE = gpsData[1];
 telData.GPS_ALTITUDE = gpsData[2];
 telData.GPS_SATS = gpsData[4];
 telData.AUTO_GYRO_ROTATION_RATE = ENABLE_HALL_SENSOR ? myHall.getDPS() : 0;
 telData.GPS_TIME = String(timeData[0]) + ":" + String(timeData[1]) + ":" + String(timeData[2]);
 telData.STATE = master.flightState(telData.ALTITUDE);
 master.setTime(timeData, &myRTC);
 if (master.sendPermission(millis())) {
   String telMessage[3];
   telData.getTel(telMessage);
   telMessage[2] = String((int)master.getCMDint())+","+master.getDescentRate();
   mySD.CSVwrite(telMessage);
   radio.sendTel(telMessage[0] + telMessage[1]);
   Serial.println(telMessage[0] + telMessage[1]);
   Serial.println("Data sent");
 }

}
}
