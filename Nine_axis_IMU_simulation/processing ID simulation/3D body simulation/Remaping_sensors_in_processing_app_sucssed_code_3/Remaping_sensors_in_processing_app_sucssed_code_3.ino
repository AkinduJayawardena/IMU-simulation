#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"

/*
  IMU map:
  0x2B -> Left Hand
  0x2F -> Right Hand
  0x2E -> Spine
*/

#define BNO055_SAMPLERATE_DELAY_MS 100
#define NUM_SENSORS 3

uint8_t sensor_addresses[NUM_SENSORS] = {0x2B, 0x2F, 0x2E};
//uint8_t sensor_addresses[NUM_SENSORS] = {0x2E, 0x2F, 0x24};
Adafruit_BNO055 bno[NUM_SENSORS];

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;

float DataQuantX = 0;
float DataQuantY = 0;
float DataQuantZ = 0;
float DataQuantW = 0;

#define SERVICE_UUID           "56e00b53-3c71-4b10-bbbd-10350dd09707"
#define CHARACTERISTIC_UUID_RX "56e00b53-3c71-4b10-bbbd-10350dd09708"
#define CHARACTERISTIC_UUID_TX "56e00b53-3c71-4b10-bbbd-10350dd09709"

// ---------------------------------------------------------------------------
// BLE CALLBACKS
// ---------------------------------------------------------------------------
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) { deviceConnected = true; }
  void onDisconnect(BLEServer *pServer) { deviceConnected = false; }
};

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String rxValue = pCharacteristic->getValue();
    if (rxValue.length() > 0) {
      Serial.println("*********");
      Serial.print("Received Value: ");
      for (int i = 0; i < rxValue.length(); i++)
        Serial.print(rxValue[i]);
      Serial.println();
      Serial.println("*********");
    }
  }
};

// ---------------------------------------------------------------------------
// 🧮 Quaternion rotation functions
// ---------------------------------------------------------------------------

// Rotate quaternion by a single axis (x, y, or z)
imu::Quaternion rotateQuaternion(const imu::Quaternion& q, char axis, float angleDeg) {
  float angleRad = radians(angleDeg) / 2.0;
  imu::Quaternion qrot;

  if (axis == 'x')
    qrot = imu::Quaternion(cos(angleRad), sin(angleRad), 0, 0);
  else if (axis == 'y')
    qrot = imu::Quaternion(cos(angleRad), 0, sin(angleRad), 0);
  else if (axis == 'z')
    qrot = imu::Quaternion(cos(angleRad), 0, 0, sin(angleRad));
  else
    return q;

  return qrot * q * qrot.conjugate();
}

// Rotate quaternion by Euler angles (XYZ order)
imu::Quaternion rotateQuaternionEuler(const imu::Quaternion& q, float rx, float ry, float rz) {
  float cx = cos(radians(rx) / 2.0);
  float sx = sin(radians(rx) / 2.0);
  float cy = cos(radians(ry) / 2.0);
  float sy = sin(radians(ry) / 2.0);
  float cz = cos(radians(rz) / 2.0);
  float sz = sin(radians(rz) / 2.0);

  imu::Quaternion qrot(
    cx * cy * cz + sx * sy * sz,
    sx * cy * cz - cx * sy * sz,
    cx * sy * cz + sx * cy * sz,
    cx * cy * sz - sx * sy * cz
  );

  return qrot * q * qrot.conjugate();
}

// ---------------------------------------------------------------------------
// SETUP
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  Serial.println("Connected and Uploaded");

  BLEDevice::init("AhjhjCD");
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pTxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY
  );
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE
  );
  pRxCharacteristic->setCallbacks(new MyCallbacks());

  pService->start();
  pServer->getAdvertising()->start();
  Serial.println("Waiting for client connection...");

  // Initialize all BNO055 sensors
  for (int i = 0; i < NUM_SENSORS; i++) {
    bno[i] = Adafruit_BNO055(-1, sensor_addresses[i], &Wire);
    if (!bno[i].begin()) {
      Serial.print("Failed to initialize BNO055 at 0x");
      Serial.println(sensor_addresses[i], HEX);
      while (1);
    }
    bno[i].setExtCrystalUse(true);
    delay(100);
  }
}

// ---------------------------------------------------------------------------
// LOOP
// ---------------------------------------------------------------------------
void loop() {
  String dataForUnity = "";

  for (int i = 0; i < 6; i++) {
    if (i == 0) {
      dataForUnity += "0,1.0,0.0,0.0,0.0,";
    }

    else if (i == 1) {  // Left Hand (0x2B)
      /*imu::Quaternion quat = bno[0].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      // Apply correction rotation if needed
      imu::Quaternion q_rotated = rotateQuaternionEuler(quat, 0, 0, 0); // adjust as needed

      DataQuantX = q_rotated.x();
      DataQuantY = q_rotated.y();
      DataQuantZ = q_rotated.z();
      DataQuantW = q_rotated.w();

      dataForUnity += "1," + String(DataQuantX, 4) + "," +
                      String(DataQuantY, 4) + "," +
                      String(DataQuantZ, 4) + "," +
                      String(DataQuantW, 4) + ",";*/
    }

    else if (i == 2) {  // Right Hand (0x2F)
      imu::Quaternion quat = bno[1].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      // Apply rotation correction — for example: +90° about X, -180° about Z
      imu::Quaternion q_rotated = rotateQuaternion(quat, 'x', 90);
      q_rotated = rotateQuaternion(q_rotated, 'y', 0);
      q_rotated = rotateQuaternion(q_rotated, 'z', 180);

      DataQuantX = q_rotated.x();
      DataQuantY = q_rotated.y();
      DataQuantZ = q_rotated.z();
      DataQuantW = q_rotated.w();

      /*dataForUnity += "2," + String(DataQuantX, 4) + "," +
                      String(DataQuantY, 4) + "," +
                      String(DataQuantZ, 4) + "," +
                      String(DataQuantW, 4) + ",";*/

      // Debug
      Serial.print("Quaternion -> w: "); Serial.print(DataQuantW, 4);
      Serial.print(" x: "); Serial.print(-DataQuantX, 4);
      Serial.print(" y: "); Serial.print(DataQuantY, 4);
      Serial.print(" z: "); Serial.println(-DataQuantZ, 4);

      sensors_event_t event;
      bno[1].getEvent(&event);
      Serial.print("Euler -> Heading: "); Serial.print(event.orientation.x, 2);
      Serial.print("°, Roll: "); Serial.print(event.orientation.y, 2);
      Serial.print("°, Pitch: "); Serial.println(event.orientation.z, 2);
      Serial.println("------------------------------------");
    }

    else if (i == 3) {
      dataForUnity += "3,0.0,1.0,0.0,0.0,";
    }

    else if (i == 4) {  // Spine (0x2E)
     /* imu::Quaternion quat = bno[2].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      // Example: small rotation to align with body frame
      imu::Quaternion q_rotated = rotateQuaternionEuler(quat, 0, 0, 90);

      DataQuantX = q_rotated.x();
      DataQuantY = q_rotated.y();
      DataQuantZ = q_rotated.z();
      DataQuantW = q_rotated.w();

      dataForUnity += "4," + String(DataQuantX, 4) + "," +
                      String(DataQuantY, 4) + "," +
                      String(DataQuantZ, 4) + "," +
                      String(DataQuantW, 4) + ",";*/
    }

    else if (i == 5) {
      dataForUnity += "5,0.0,0.0,1.0,0.0,";
    }
  }

  // Send quaternion string to Unity via BLE
  if (deviceConnected) {
    pTxCharacteristic->setValue(dataForUnity.c_str());
    pTxCharacteristic->notify();
  }

  // Handle reconnection
  if (!deviceConnected && oldDeviceConnected) {
    delay(500);
    pServer->startAdvertising();
    Serial.println("Restart advertising");
    oldDeviceConnected = deviceConnected;
  }

  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }

  delay(40);
}
