#include <Arduino.h>
#include "XBee.h"
#include "sensor.h"

#ifndef CARDINAL_H // Use a unique name
#define CARDINAL_H

class Cardinal {
    public:
        void updateCardinal(String CommandVector[]);
        void executeCardinal();
        void init(Telemetry* telData);
        bool sendPermission(float presTime);
        bool startSampling(float presSampleTime);
        String flightState(float presentAltitude);
        byte getCMDint();
        void setBME(BME_sensor* mainBME);
        void SetPressure(float pressure);
        void setTime(int gpsTime[],RTC* RTC_obj);
        bool StateRecovery(SD_CARD* SDmodule, BME_sensor* BMEsensor, bool verbose);
        void releaseCAN();
        void startCamera();
        void setpeakAlt(float peak);
        String getDescentRate();
    private:
        //CX,SIM_ENABLE,SIM_ACTIVE,SIM_PRESSURE,CAL,SAMPLE,GPS,RTC_TIME
        byte CMD_INT=B00000000;
        Telemetry* telemetry = nullptr;
        String* COMMAND=nullptr;
        String flight_state;
        float prevSampleTime=0;
        float prevTime=0;
        float burnTime=0;
        float last_alt=0;
        float peak_alt=0;
        String lastCMD="";
        String timeVector[3]={"0","0","0"};
        int cameraPin=03;
        int canRelease=32;
        bool canReleased=false;
        float descentRate=0;
};
#endif
