#ifndef XBEE_H
#define XBEE_H
#include <Arduino.h>
#include <HardwareSerial.h>

#define RX_PIN 16
#define TX_PIN 17

void splitString(String str, char delimiter, String result[]) ;

class XBee {
public:
    String CommandVector[6];
    void initXBee();
    int sendTel(String TelemetryData);
    int receive();
    void getCommandString(String &MailBox);
    bool serialInput(String &serialCommand);

private:
    HardwareSerial *xbee = &Serial2;
    String receivedCommand;
};

class Telemetry{
    public:
        int TEAM_ID=3196; 
        String MISSION_TIME="00:00:00";
        int PACKET_COUNT=0;
        char MODE='F';
        String STATE="LAUNCH_PAD";
        float ALTITUDE=0;
        float TEMPERATURE=15;
        float PRESSURE=101.325;
        float VOLTAGE=3.7;
        float GYRO[3]={0,0,0};
        float ACCEL[3]={0,0,0};
        float MAG[3]={0,0,0};
        float AUTO_GYRO_ROTATION_RATE=0;
        String GPS_TIME="00:00:00";
        float GPS_ALTITUDE=0;
        float GPS_LATITUDE=25.992340;
        float GPS_LONGITUDE=89.284721;
        int GPS_SATS=0;
        String CMD_ECHO="inital";
        float YPR[3]={0,0,0};
        void getTel(String DATA[]);
};

#endif
