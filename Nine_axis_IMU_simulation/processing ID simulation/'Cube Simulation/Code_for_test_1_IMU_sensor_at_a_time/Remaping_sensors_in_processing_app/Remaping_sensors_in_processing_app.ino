#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include "FS.h"
#include "SPI.h"

#define BNO055_SAMPLERATE_DELAY_MS (20)

Adafruit_BNO055 bno = Adafruit_BNO055(-1, 0x2F, &Wire);

float DataQuantX = 0;
float DataQuantY = 0;
float DataQuantZ = 0;
float DataQuantW = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Connected and Uploaded");

  Wire.begin(21, 22); // SDA, SCL pins for ESP32
  delay(100);

  if (!bno.begin()) {
    Serial.println("BNO055 not detected!");
    while (1);
  }

  bno.setExtCrystalUse(true);

/* Wire.beginTransmission(0x2F);  // adjest the sensor cordinates 
Wire.write(0x3D);        // OPR_MODE register
Wire.write(0x00);        // CONFIGMODE
Wire.endTransmission();
delay(25);               // wait for mode switch

// 2️⃣ Change settings (axis remap etc.)
Wire.beginTransmission(0x2F); // adjest the sensor cordinates 
Wire.write(0x41);        // AXIS_MAP_CONFIG
Wire.write(0x24);        // Your remap setting 0x12
Wire.endTransmission();

Wire.beginTransmission(0x2F); // adjest the sensor cordinates 
Wire.write(0x42);        // AXIS_MAP_SIGN
Wire.write(0x05);        // Your sign setting 0x05
Wire.endTransmission();

// 3️⃣ Back to operation mode
Wire.beginTransmission(0x2F);// adjest the sensor cordinates 
Wire.write(0x3D);
Wire.write(0x0C);        // NDOF
Wire.endTransmission();
delay(25);               // wait for sensor to start fusing again           
*/
}

void loop() {
  imu::Quaternion quat = bno.getQuat();

  DataQuantX = quat.x();
  DataQuantY = quat.y();
  DataQuantZ = quat.z();
  DataQuantW = quat.w();

  Serial.print("Quaternion -> ");
  Serial.print("w: "); Serial.print(DataQuantW, 4);
  Serial.print(" x: "); Serial.print(DataQuantX, 4);
  Serial.print(" y: "); Serial.print(DataQuantY, 4);
  Serial.print(" z: "); Serial.println(DataQuantZ, 4);

  delay(BNO055_SAMPLERATE_DELAY_MS);
}
