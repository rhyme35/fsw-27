#include "XBee.h"

void splitString(String str, char delimiter, String result[]) {
  int start = 0;
  int count = 0;

  for (int i = 0; i < str.length(); i++) {
    if (str.charAt(i) == delimiter) {
      result[count++] = str.substring(start, i);
      start = i + 1;
    }
  }
  result[count] = str.substring(start);
}

void XBee::initXBee() {
  xbee->begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
  Serial.println("Radio initialized");
  
}

int XBee::sendTel(String TelemetryData) {
  if (TelemetryData.length() > 0) {  // Check if telemetry data is valid
    xbee->print("ss"+TelemetryData+"ee");  // Send telemetry data
    return 1;  // Return 1 for success
  } else {
    return 0;  // Return 0 for failure
  }
}

int XBee::receive() {
  if (xbee->available() > 0) {  // Check if there is data available
    receivedCommand = xbee->readStringUntil('\n');
    if (receivedCommand.length() > 0) {
      Serial.println("Received: " + receivedCommand);
      // splitString(receivedCommand, ',', CommandVector);
      return 1;
    } else {
      return 0;  // Return an empty string if no command is available
    }
  } else {
    return 0;  // Return 0 for failure
  }

}

void XBee::getCommandString(String &MailBox) {
  if (receivedCommand.length() > 0) {
    MailBox = receivedCommand;
  } else {
    MailBox = "";
  }
}

bool XBee::serialInput(String &serialCommand){
  if(Serial.available()>0){
    serialCommand=Serial.readStringUntil('\n');
    if(serialCommand.length()>1){
      return true;
    }else{
      return false;
    }
  }
}

void Telemetry::getTel(String DATA[]) {
  DATA[0] = String(TEAM_ID) + ", " +
            MISSION_TIME + ", " +
            String(PACKET_COUNT) + ", " +
            String(MODE) + ", " +
            STATE + ", " +
            String(ALTITUDE, 2) + ", " +  // 2 decimal places for float values
            String(TEMPERATURE, 2) + ", " +
            String(PRESSURE, 2) + ", " +
            String(VOLTAGE, 2) + ", " +
            String(GYRO[0], 2) + ", " +  // GYRO_R
            String(GYRO[1], 2) + ", " +  // GYRO_P
            String(GYRO[2], 2) + ", " +  // GYRO_Y
            String(ACCEL[0], 2) + ", " + // ACCEL_R
            String(ACCEL[1], 2) + ", " + // ACCEL_P
            String(ACCEL[2], 2) + ", " + // ACCEL_Y
            String(MAG[0], 2) + ", " +   // MAG_R
            String(MAG[1], 2) + ", " +   // MAG_P
            String(MAG[2], 2) + ", " +   // MAG_Y
            String(AUTO_GYRO_ROTATION_RATE, 2);
  DATA[1] = ", " +
            GPS_TIME + ", " +
            String(GPS_ALTITUDE, 2) + ", " +
            String(GPS_LATITUDE, 6) + ", " +  // GPS Latitude: 6 decimal points
            String(GPS_LONGITUDE, 6) + ", " + // GPS Longitude: 6 decimal points
            String(GPS_SATS) + ", " +
            CMD_ECHO+ ", " +YPR[0]+ ", " +YPR[1]+ ", " +YPR[2];
}
