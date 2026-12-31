// // #include "MPU9250.h"

// // MPU9250 mpu;

// // void setup() {
// //     Serial.begin(115200);
// //     Wire.begin();
// //     delay(2000);

// //     if (!mpu.setup(0x69)) {  // change to your own address
// //         while (1) {
// //             Serial.println("MPU connection failed. Please check your connection with `connection_check` example.");
// //             delay(5000);
// //         }
// //     }

// //     // calibrate anytime you want to
// //     Serial.println("Accel Gyro calibration will start in 5sec.");
// //     Serial.println("Please leave the device still on the flat plane.");
// //     mpu.verbose(true);
// //     delay(5000);
// //     mpu.calibrateAccelGyro();

// //     Serial.println("Mag calibration will start in 5sec.");
// //     Serial.println("Please Wave device in a figure eight until done.");
// //     delay(5000);
// //     mpu.calibrateMag();

// //     print_calibration();
// //     mpu.verbose(false);
// // }

// // void loop() {
// // }

// // void print_calibration() {
// //     Serial.println("< calibration parameters >");
// //     Serial.println("accel bias [g]: ");
// //     Serial.print(mpu.getAccBiasX() * 1000.f / (float)MPU9250::CALIB_ACCEL_SENSITIVITY);
// //     Serial.print(", ");
// //     Serial.print(mpu.getAccBiasY() * 1000.f / (float)MPU9250::CALIB_ACCEL_SENSITIVITY);
// //     Serial.print(", ");
// //     Serial.print(mpu.getAccBiasZ() * 1000.f / (float)MPU9250::CALIB_ACCEL_SENSITIVITY);
// //     Serial.println();
// //     Serial.println("gyro bias [deg/s]: ");
// //     Serial.print(mpu.getGyroBiasX() / (float)MPU9250::CALIB_GYRO_SENSITIVITY);
// //     Serial.print(", ");
// //     Serial.print(mpu.getGyroBiasY() / (float)MPU9250::CALIB_GYRO_SENSITIVITY);
// //     Serial.print(", ");
// //     Serial.print(mpu.getGyroBiasZ() / (float)MPU9250::CALIB_GYRO_SENSITIVITY);
// //     Serial.println();
// //     Serial.println("mag bias [mG]: ");
// //     Serial.print(mpu.getMagBiasX());
// //     Serial.print(", ");
// //     Serial.print(mpu.getMagBiasY());
// //     Serial.print(", ");
// //     Serial.print(mpu.getMagBiasZ());
// //     Serial.println();
// //     Serial.println("mag scale []: ");
// //     Serial.print(mpu.getMagScaleX());
// //     Serial.print(", ");
// //     Serial.print(mpu.getMagScaleY());
// //     Serial.print(", ");
// //     Serial.print(mpu.getMagScaleZ());
// //     Serial.println();
// // }

// //#include "sensor.h" 
// //#include <Wire.h>
// //
// //MPU mpu;
// //
// //void setup(){
// //    Serial.begin(115200);
// //    Wire.begin();
// //    mpu.init();
// //}
// //
// //void loop(){
// //    float mpudata[6];
// //    mpu.get_mag_data(mpudata);
// //    Serial.print("Yaw: ");
// //    Serial.print(mpudata[0]);
// //    Serial.print(" Pitch: ");
// //    Serial.print(mpudata[1]);
// //    Serial.print(" Roll: ");
// //    Serial.print(mpudata[2]);
// //    Serial.print(" MagX: ");
// //    Serial.print(mpudata[3]);
// //    Serial.print(" MagY: ");
// //    Serial.print(mpudata[4]);
// //    Serial.print(" MagZ: ");
// //    Serial.println(mpudata[5]);
// //    mpu.get_gyro_data(mpudata);
// //    Serial.print("AccX: ");
// //    Serial.print(mpudata[0]);
// //    Serial.print(" AccY: ");
// //    Serial.print(mpudata[1]);
// //    Serial.print(" AccZ: ");
// //    Serial.print(mpudata[2]);
// //    Serial.print(" GyroX: ");
// //    Serial.print(mpudata[3]);
// //    Serial.print(" GyroY: ");
// //    Serial.print(mpudata[4]);
// //    Serial.print(" GyroZ: ");
// //    Serial.println(mpudata[5]);
// //    delay(1000);
// //}

// //#include <Wire.h>
// //
// //// MPU9250 Register Addresses
// //const uint8_t MPU9250_ADDRESS = 0x68; // AD0 pin LOW
// //const uint8_t AK8963_ADDRESS = 0x0C;  // Magnetometer address
// //
// //// MPU9250 Registers
// //const uint8_t PWR_MGMT_1 = 0x6B;
// //const uint8_t ACCEL_XOUT_H = 0x3B;
// //const uint8_t GYRO_XOUT_H = 0x43;
// //const uint8_t TEMP_OUT_H = 0x41;
// //
// //// AK8963 Registers
// //const uint8_t AK8963_CNTL = 0x0A;
// //const uint8_t AK8963_ST1 = 0x02;
// //const uint8_t AK8963_XOUT_L = 0x03;
// //const uint8_t AK8963_YOUT_L = 0x05;
// //const uint8_t AK8963_ZOUT_L = 0x07;
// //const uint8_t AK8963_WIA = 0x00; // Who Am I register
// //
// //void setup() {
// //  Serial.begin(115200);
// //  Wire.begin();
// //
// //  // Wake up MPU9250
// //  writeMPU9250Register(PWR_MGMT_1, 0x00);
// //  delay(100);
// //
// //  // Check AK8963 WHO_AM_I register (optional, but good for verification)
// //  Serial.print("AK8963 WHO_AM_I: 0x");
// //  Serial.println(readAK8963Register(AK8963_WIA), HEX);
// //}
// //
// //void loop() {
// //  // Read Accelerometer and Gyroscope raw data
// //  int16_t accelX = readMPU9250Data(ACCEL_XOUT_H);
// //  int16_t accelY = readMPU9250Data(ACCEL_XOUT_H + 2);
// //  int16_t accelZ = readMPU9250Data(ACCEL_XOUT_H + 4);
// //
// //  int16_t gyroX = readMPU9250Data(GYRO_XOUT_H);
// //  int16_t gyroY = readMPU9250Data(GYRO_XOUT_H + 2);
// //  int16_t gyroZ = readMPU9250Data(GYRO_XOUT_H + 4);
// //
// //  // Read Temperature raw data
// //  int16_t tempRaw = readMPU9250Data(TEMP_OUT_H);
// //  float temperature = (float)tempRaw / 333.87 + 21.0; // Temperature in Celsius
// //
// //  // Read Magnetometer raw data (single measurement mode)
// //  writeAK8963Register(AK8963_CNTL, 0x01); // Request single measurement
// //  delay(10); // Wait for measurement
// //  uint8_t status = readAK8963Register(AK8963_ST1);
// //  if (status & 0x01) { // Check if data is ready
// //    int16_t magX = readAK8963Register(AK8963_XOUT_L) | (readAK8963Register(AK8963_XOUT_L + 1) << 8);
// //    int16_t magY = readAK8963Register(AK8963_YOUT_L) | (readAK8963Register(AK8963_YOUT_L + 1) << 8);
// //    int16_t magZ = readAK8963Register(AK8963_ZOUT_L) | (readAK8963Register(AK8963_ZOUT_L + 1) << 8);
// //
// //    Serial.print("Mag Raw: X = ");
// //    Serial.print(magX);
// //    Serial.print(", Y = ");
// //    Serial.print(magY);
// //    Serial.print(", Z = ");
// //    Serial.println(magZ);
// //  } else {
// //    Serial.println("Magnetometer data not ready.");
// //  }
// //
// //  // Print raw data
// //  Serial.print("Accel Raw: X = ");
// //  Serial.print(accelX);
// //  Serial.print(", Y = ");
// //  Serial.print(accelY);
// //  Serial.print(", Z = ");
// //  Serial.println(accelZ);
// //
// //  Serial.print("Gyro Raw: X = ");
// //  Serial.print(gyroX);
// //  Serial.print(", Y = ");
// //  Serial.print(gyroY);
// //  Serial.print(", Z = ");
// //  Serial.println(gyroZ);
// //
// //  Serial.print("Temperature (C): ");
// //  Serial.println(temperature);
// //
// //  Serial.println("--------------------");
// //  delay(100);
// //}
// //
// //// Function to write a single byte to an MPU9250 register
// //void writeMPU9250Register(uint8_t reg, uint8_t data) {
// //  Wire.beginTransmission(MPU9250_ADDRESS);
// //  Wire.write(reg);
// //  Wire.write(data);
// //  Wire.endTransmission();
// //}
// //
// //// Function to read a single byte from an MPU9250 register
// //uint8_t readMPU9250Register(uint8_t reg) {
// //  Wire.beginTransmission(MPU9250_ADDRESS);
// //  Wire.write(reg);
// //  Wire.endTransmission(false); // Repeated start
// //  Wire.requestFrom(MPU9250_ADDRESS, 1);
// //  if (Wire.available()) {
// //    return Wire.read();
// //  }
// //  return 0; // Error reading
// //}
// //
// //// Function to read a signed 16-bit value (2 bytes) from MPU9250 registers
// //int16_t readMPU9250Data(uint8_t startReg) {
// //  Wire.beginTransmission(MPU9250_ADDRESS);
// //  Wire.write(startReg);
// //  Wire.endTransmission(false); // Repeated start
// //  Wire.requestFrom(MPU9250_ADDRESS, 2);
// //  if (Wire.available() >= 2) {
// //    int16_t high = Wire.read();
// //    int16_t low = Wire.read();
// //    return (high << 8) | low;
// //  }
// //  return 0; // Error reading
// //}
// //
// //// Function to write a single byte to an AK8963 register
// //void writeAK8963Register(uint8_t reg, uint8_t data) {
// //  Wire.beginTransmission(AK8963_ADDRESS);
// //  Wire.write(reg);
// //  Wire.write(data);
// //  Wire.endTransmission();
// //}
// //
// //// Function to read a single byte from an AK8963 register
// //uint8_t readAK8963Register(uint8_t reg) {
// //  Wire.beginTransmission(AK8963_ADDRESS);
// //  Wire.write(reg);
// //  Wire.endTransmission(false); // Repeated start
// //  Wire.requestFrom(AK8963_ADDRESS, 1);
// //  if (Wire.available()) {
// //    return Wire.read();
// //  }
// //  return 0; // Error reading
// //}


// //
// //#include "MPU9250.h"
// //
// //uint8_t addrs[7] = {0};
// //uint8_t device_count = 0;
// //
// //template <typename WireType = TwoWire>
// //void scan_mpu(WireType& wire = Wire) {
// //    Serial.println("Searching for i2c devices...");
// //    device_count = 0;
// //    for (uint8_t i = 0x68; i < 0x70; ++i) {
// //        wire.beginTransmission(i);
// //        if (wire.endTransmission() == 0) {
// //            addrs[device_count++] = i;
// //            delay(10);
// //        }
// //    }
// //    Serial.print("Found ");
// //    Serial.print(device_count, DEC);
// //    Serial.println(" I2C devices");
// //
// //    Serial.print("I2C addresses are: ");
// //    for (uint8_t i = 0; i < device_count; ++i) {
// //        Serial.print("0x");
// //        Serial.print(addrs[i], HEX);
// //        Serial.print(" ");
// //    }
// //    Serial.println();
// //}
// //
// //template <typename WireType = TwoWire>
// //uint8_t readByte(uint8_t address, uint8_t subAddress, WireType& wire = Wire) {
// //    uint8_t data = 0;
// //    wire.beginTransmission(address);
// //    wire.write(subAddress);
// //    wire.endTransmission(false);
// //    wire.requestFrom(address, (size_t)1);
// //    if (wire.available()) data = wire.read();
// //    return data;
// //}
// //
// //void setup() {
// //    Serial.begin(115200);
// //    Serial.flush();
// //    Wire.begin();
// //    delay(2000);
// //
// //    scan_mpu();
// //
// //    if (device_count == 0) {
// //        Serial.println("No device found on I2C bus. Please check your hardware connection");
// //        while (1)
// //            ;
// //    }
// //
// //    // check WHO_AM_I address of MPU
// //    for (uint8_t i = 0; i < device_count; ++i) {
// //        Serial.print("I2C address 0x");
// //        Serial.print(addrs[i], HEX);
// //        byte ca = readByte(addrs[i], WHO_AM_I_MPU9250);
// //        if (ca == MPU9250_WHOAMI_DEFAULT_VALUE) {
// //            Serial.println(" is MPU9250 and ready to use");
// //        } else if (ca == MPU9255_WHOAMI_DEFAULT_VALUE) {
// //            Serial.println(" is MPU9255 and ready to use");
// //        } else if (ca == MPU6500_WHOAMI_DEFAULT_VALUE) {
// //            Serial.println(" is MPU6500 and ready to use");
// //        } else {
// //            Serial.println(" is not MPU series");
// //            Serial.print("WHO_AM_I is ");
// //            Serial.println(ca, HEX);
// //            Serial.println("Please use correct device");
// //        }
// //        static constexpr uint8_t AK8963_ADDRESS {0x0C};  //  Address of magnetometer
// //        static constexpr uint8_t AK8963_WHOAMI_DEFAULT_VALUE {0x48};
// //        byte cb = readByte(AK8963_ADDRESS, AK8963_WHO_AM_I);
// //        if (cb == AK8963_WHOAMI_DEFAULT_VALUE) {
// //            Serial.print("AK8963 (Magnetometer) is ready to use");
// //        } else {
// //            Serial.print("AK8963 (Magnetometer) was not found");
// //        }
// //    }
// //}
// //
// //void loop() {
// //}

// #include "sensor.h" 

// A3144 myHall;

// void setup(){
//     Serial.begin(115200);
//     myHall.initHall();
// }

// void loop(){
//     Serial.print("RPM: ");
//     Serial.println(myHall.getDPS()/6);
//     delay(1000);
// }


//#include "sensor.h"
//
//RTC rtc;
//
// void setup(){
//    Serial.begin(115200);
//    pinMode(03, OUTPUT); 
//    digitalWrite(03, LOW);
// }

// bool record = true;

// void loop(){
//     if(record){
//     digitalWrite(03, HIGH);
//     delay(5000);
//     digitalWrite(03, LOW);
//     record=false;
// }
// }
