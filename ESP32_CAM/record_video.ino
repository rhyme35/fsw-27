#include "esp_camera.h"
#include "esp_timer.h"
#include "img_converters.h"
#include "Arduino.h"
#include "SD_MMC.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "driver/rtc_io.h"

// Pin definition for CAMERA_MODEL_AI_THINKER
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// Video settings
#define VIDEO_WIDTH 640
#define VIDEO_HEIGHT 480
#define FRAMES_PER_SECOND 15
#define BITRATE 500000 // bits per second (adjust as needed)

// SD card settings
#define SD_CS 15 // Chip select pin for SD card

// GPIO pin to trigger recording
#define RECORD_PIN 4 // Change this to your desired GPIO pin

// Global variables
camera_fb_t *fb = NULL;
File videoFile;
int frameCount = 0;
unsigned long lastFrameTime = 0;
bool recording = false;

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  pinMode(RECORD_PIN, INPUT_PULLDOWN); // Configure record pin as input with pull-down resistor

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.ledc_duty_resolution = LEDC_DUTY_RES_8_BIT;
  config.pin_d0 = Y9_GPIO_NUM;
  config.pin_d1 = Y8_GPIO_NUM;
  config.pin_d2 = Y7_GPIO_NUM;
  config.pin_d3 = Y6_GPIO_NUM;
  config.pin_d4 = Y5_GPIO_NUM;
  config.pin_d5 = Y4_GPIO_NUM;
  config.pin_d6 = Y3_GPIO_NUM;
  config.pin_d7 = Y2_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_HVGA; //320x240, FRAMESIZE_QVGA, FRAMESIZE_CIF, FRAMESIZE_VGA, FRAMESIZE_SVGA, FRAMESIZE_XGA, FRAMESIZE_SXGA, FRAMESIZE_UXGA
  config.jpeg_quality = 10; //0-63 lower number means higher quality
  config.fb_count = 1;

  // Init Camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  // Init SD card
  if (!SD_MMC.begin("/sdcard", true)) {
    Serial.println("SD Card Mount Failed");
    return;
  }

  uint8_t cardType = SD_MMC.cardType();

  if (cardType == CARD_NONE) {
    Serial.println("No SD Card attached");
    return;
  }

  Serial.print("SD Card Type: ");
  if (cardType == CARD_MMC) {
    Serial.println("MMC");
  } else if (cardType == CARD_SD) {
    Serial.println("SDSC");
  } else if (cardType == CARD_SDHC) {
    Serial.println("SDHC");
  } else {
    Serial.println("UNKNOWN");
  }

  uint64_t cardSize = SD_MMC.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %lluMB\n", cardSize);
}

void loop() {
  int recordState = digitalRead(RECORD_PIN);

  if (recordState == HIGH && !recording) {
    // Start recording
    char filename[32] = "/sdcard/Flight_3196.avi"; // Fixed filename
    videoFile = SD_MMC.open(filename, FILE_WRITE);
    if (!videoFile) {
      Serial.println("Failed to create file");
      return;
    }
    Serial.print("Recording to: ");
    Serial.println(filename);
    recording = true;
    frameCount = 0;
    lastFrameTime = millis();
  } else if (recordState == LOW && recording) {
    // Stop recording
    videoFile.close();
    Serial.println("Recording stopped.");
    recording = false;
  }

  if (recording) {
    fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera capture failed");
      return;
    }

    unsigned long currentTime = millis();
    if (currentTime - lastFrameTime >= 1000 / FRAMES_PER_SECOND) {
      lastFrameTime = currentTime;

      videoFile.write(fb->buf, fb->len); // Write frame data to file

      frameCount++;
      Serial.printf("Frame %d written, size: %d\n", frameCount, fb->len);

    }

    esp_camera_fb_return(fb); // Return the frame buffer to the camera
  }
  delay(1); //small delay to prevent watchdog issues.
}
