#include "cardinal.h"

String extractField(String line, int fieldIndex) {
  int commaCount = 0;
  int fieldStart = 0;
  int fieldEnd = 0;

  for (int i = 0; i < line.length(); i++) {
    if (line[i] == ',') {
      if (commaCount == fieldIndex) {
        fieldEnd = i;
        return line.substring(fieldStart, fieldEnd);
      }
      commaCount++;
      fieldStart = i + 1;
    }
  }

  // Handle the last field
  if (commaCount == fieldIndex) {
    return line.substring(fieldStart);
  }

  return ""; // Return empty string if field not found
}


void Cardinal::init(Telemetry* telData) {
  telemetry = telData;
  pinMode(cameraPin, OUTPUT);
  pinMode(canRelease, OUTPUT);
  digitalWrite(cameraPin, LOW);
  digitalWrite(canRelease, LOW);
  Serial.println("Cardinal program online _/");
}

void Cardinal::updateCardinal(String CommandVector[]) {
  COMMAND = CommandVector;
  
  if (COMMAND[0] == "CMD" and COMMAND[1] == "3196") {
    //Verify command
    Serial.println("Command Received");
  } else {
    Serial.println("CMD not found");
    return;
  }
  

  if (COMMAND[2] == "CX") {
    //Telemetry turn on and off
    if (COMMAND[3] == "ON") {
      CMD_INT = CMD_INT | B10000100;
      Serial.println("CX ON");
    } else if (COMMAND[3] == "OFF") {
      CMD_INT = CMD_INT & B01111111;
      Serial.println("CX OFF");
    }else{
          Serial.println("CMD not found");
    return;
    }
  } else if (COMMAND[2] == "ST") {
    if (COMMAND[3] == "GPS") {
      CMD_INT = CMD_INT | B00000010;
    } else {
      splitString(COMMAND[3], ':', timeVector);
      CMD_INT = CMD_INT & B11111101;
      CMD_INT = CMD_INT | B00000001;
    }
  } else if (COMMAND[2] == "SIM") {
    //Simulation mode control
    if (COMMAND[3] == "ENABLE") {
      CMD_INT = CMD_INT | B01000000;
    } else if (COMMAND[3] == "ACTIVE" && CMD_INT&B01000000) {
      CMD_INT = (CMD_INT | B00100000)&B01100000;
      telemetry->MODE='222S';
      Serial.println("Simulation mode activated");
    } else if (COMMAND[3] == "DISABLE") {
      CMD_INT = CMD_INT & B10001111;
      telemetry->MODE='F';
    }else{
          Serial.println("CMD not found");
    return;
    }
  } else if (COMMAND[2] == "SIMP") {
    //Simulation mode command
    CMD_INT = CMD_INT | B10010100;
  } else if (COMMAND[2] == "CAL") {
    //Calibration command
    CMD_INT = CMD_INT | B00001000;
  } else {
    //Invalid command
    Serial.println("Invalid command");
    return;
  }
  telemetry->CMD_ECHO = CommandVector[2] + CommandVector[3];
}


bool Cardinal::sendPermission(float presTime) {
  if ((CMD_INT & B10000000) && ((presTime - prevTime) >= 1000)) {
    prevTime = presTime;
    if((CMD_INT&B00100000)&&(CMD_INT&B01000000)){
      CMD_INT=CMD_INT&B01111011;
    }
    telemetry->PACKET_COUNT+=1;
    return true;
  } else {
    return false;
  }
}

bool Cardinal::startSampling(float presSampleTime) {
  if((CMD_INT & B00000100)&&((presSampleTime-prevSampleTime)>=500)){
    prevSampleTime=presSampleTime;
    return true;
  }else{
    return false;
  }
}

String Cardinal::flightState(float presentAltitude) {
  float errorMargin=2.0;
  if (presentAltitude <= 5) {
    flight_state = "LAUNCH_PAD";
  } else if (presentAltitude > 5 && presentAltitude+errorMargin>last_alt) {
    flight_state = "ASCENT";
    peak_alt=presentAltitude;
  } else if (presentAltitude == peak_alt && presentAltitude>(peak_alt-5)) {
    flight_state = "APOGEE";
  } else if (presentAltitude < peak_alt && presentAltitude > 0.75*peak_alt && presentAltitude<last_alt) {
    flight_state = "DESCENT";
  } else if (presentAltitude <= 0.75*peak_alt && presentAltitude > 0 && presentAltitude<last_alt) {
    flight_state = "PROBE_RELEASE";
  } else if (presentAltitude == 0 && presentAltitude<last_alt) {
    flight_state = "LANDED";
  } else {
    flight_state = "ERROR";
  }
  descentRate=((presentAltitude-last_alt)/0.5);
  last_alt=presentAltitude;
  return flight_state;
}

byte Cardinal::getCMDint() {
  return CMD_INT;
}

void Cardinal::setBME(BME_sensor* mainBME) {
  if (CMD_INT & B00001000) {
    mainBME->setSeaLevelPressure(telemetry->PRESSURE*1000);
    CMD_INT = CMD_INT & B11110111;
  } 
}

void Cardinal::SetPressure(float pressure){
  if((CMD_INT&B01000000)&&(CMD_INT&B00100000)&&(CMD_INT&B00010000)){
    telemetry->PRESSURE=COMMAND[3].toFloat();
    CMD_INT=CMD_INT&B11101111;
  }else{
    telemetry->PRESSURE=pressure/1000;
  }
}

void Cardinal::setTime(int gpsTime[], RTC* RTC_obj) {
  if (CMD_INT & B00000010) {
    RTC_obj->adjustTime(gpsTime,true);
    telemetry->MISSION_TIME = String(gpsTime[0]) + ":" + String(gpsTime[1]) + ":" + String(gpsTime[2]);
  } else if(CMD_INT & B00000001){
    int hms[3] = {timeVector[0].toInt(),timeVector[1].toInt(),timeVector[2].toInt()};
    RTC_obj->adjustTime(hms, true);
    CMD_INT = CMD_INT & B11111110;
  }else{
    int TIME[3];
    RTC_obj->getTime(TIME);
    telemetry->MISSION_TIME = String(TIME[0]) + ":" + String(TIME[1]) + ":" + String(TIME[2]);
  }
}

void Cardinal::setpeakAlt(float peak){
  peak_alt=peak;
}

bool Cardinal::StateRecovery(SD_CARD* SDmodule, BME_sensor* BMEsensor, bool verbose){ 
  if (!SDmodule->isAvailable()) {
    Serial.println("No SD card: skipping state recovery (fresh start)");
    return 0;
  }
  String lastLine;
  SDmodule->CSVread(&lastLine);
  if(verbose){
    Serial.println("Last log: ");
    Serial.println(lastLine);
  }
  if(lastLine.length()>0){
    Serial.println("State recovery in progress...");
    telemetry->PACKET_COUNT=extractField(lastLine,2).toInt();
    BMEsensor->setSeaLevelPressure(1000*(extractField(lastLine,7).toFloat()) / pow(1.0 - (extractField(lastLine,5).toFloat() / 44330.0), 5.25486));
    CMD_INT=(byte)(extractField(lastLine,28).toInt());
   if(verbose){
      Serial.print("Last state:");
      Serial.print(CMD_INT,BIN);
      Serial.print("  ");
      Serial.print("Last packet count: ");
      Serial.print(telemetry->PACKET_COUNT);
      Serial.print("  ");
      Serial.print("Sea level pressure: ");
      Serial.print(BMEsensor->getSeaLevelPressure());
      Serial.println(" ");
   }
    Serial.println("State recovery complete");
    return 1;
  }else{
    return 0;
  }
}

void Cardinal::releaseCAN() {

  if (telemetry->ALTITUDE <= 0.75 * peak_alt + 10 && telemetry->STATE != "ASCENT" && !canReleased) {
    if((millis()-burnTime)<=5000){
      Serial.println("Burning wire...");
      digitalWrite(canRelease, HIGH);
    }else{
      digitalWrite(canRelease, LOW);
      canReleased = true;
    }
  } else {
    digitalWrite(canRelease, LOW);
    burnTime = millis();
  }
}

void Cardinal::startCamera() {
  digitalWrite(cameraPin, HIGH);
}

String Cardinal::getDescentRate(){
  return String(descentRate);
}