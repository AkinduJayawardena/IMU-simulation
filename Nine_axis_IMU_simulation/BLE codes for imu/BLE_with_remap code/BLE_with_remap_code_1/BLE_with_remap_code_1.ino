#include <BLEDevice.h>              //  data from these senssors 0x2B, 0x2E, 0x2F have assigned to imu 4 5 6
#include <BLEServer.h>              // so sstring format has been chaned  {0,g,g,g,1,g,g,g,2,g,g,g,3,x,y,z,w,4,x,y,z,w,5,x,y,z,w,}
#include <BLEUtils.h>               // 0x2E cordinates has been changed
#include <BLE2902.h>                // test configuration left hand write hand
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include "FS.h"
#include "SD.h"
#include "SPI.h"

/*IMU 1 =  
  IMU 2 = 0x2B Left  Hand
  IMU 3 = 0x2F Right Hand
  IMU 4 =
  IMU 5 = 0x2E spine
  IMU 6 =*/

#define BNO055_SAMPLERATE_DELAY_MS (30)   
#define NUM_SENSORS 3

uint8_t sensor_addresses[NUM_SENSORS] = {0x2F, 0x2B, 0x2E};
Adafruit_BNO055 bno[NUM_SENSORS];

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;

float DataQuantX = 0;
float DataQuantY = 0;
float DataQuantZ = 0;
float DataQuantW = 0;

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    deviceConnected = true;
  };
  void onDisconnect(BLEServer *pServer) {
    deviceConnected = false;
  }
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


void setup() {
  Serial.begin(115200);
  Serial.println("Connected and Uploaded");

  BLEDevice::init("SparkFun_nRF52840");
  //BLEDevice::init("ABCD");

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  pTxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_TX,
    BLECharacteristic::PROPERTY_NOTIFY
  );
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_RX,
    BLECharacteristic::PROPERTY_WRITE
  );
  pRxCharacteristic->setCallbacks(new MyCallbacks());

  pService->start();
  pServer->getAdvertising()->start();
  Serial.println("Waiting a client connection to notify...");

  // Initialize BNO055 sensors
  for (int i = 0; i < NUM_SENSORS; i++) {
    bno[i] = Adafruit_BNO055(-1, sensor_addresses[i], &Wire);
    if (!bno[i].begin()) {
      Serial.print("Ooops, no BNO055 detected at address 0x");
      Serial.print(sensor_addresses[i], HEX);
      Serial.println(" ... Check your wiring or I2C ADDR!");
      while (1);
    }
    delay(100);
    bno[i].setExtCrystalUse(true);

    
  }



}

void loop() {
  String dataForUnity = "";


  for(int i=0;i<3;i++){
   
    if(i==0){ //
      imu::Quaternion quat = bno[i].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      // Apply rotation correction — for example: +90° about X, -180° about Z
      imu::Quaternion q_rotated = rotateQuaternion(quat, 'x', 0);
      q_rotated = rotateQuaternion(q_rotated, 'y', 0);
      q_rotated = rotateQuaternion(q_rotated, 'z', 0);

      DataQuantX = q_rotated.x();
      DataQuantY = q_rotated.y();
      DataQuantZ = q_rotated.z();
      DataQuantW = q_rotated.w();


      int sensorIndex = i ;
      dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 3) + "," +
                      String(DataQuantY, 3) + "," +
                      String(DataQuantZ, 3) + "," +
                      String(DataQuantW, 3) + ",";

    }
    else if(i==1){
      //dataForUnity += "1,1.0,0.0,0.0,0.0,";

      
      imu::Quaternion quat = bno[i].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      // Apply rotation correction — for example: +90° about X, -180° about Z
      imu::Quaternion q_rotated = rotateQuaternion(quat, 'x', 0);
      q_rotated = rotateQuaternion(q_rotated, 'y', 0);
      q_rotated = rotateQuaternion(q_rotated, 'z', 0);

      DataQuantX = -q_rotated.x();
      DataQuantY = q_rotated.y();
      DataQuantZ =- q_rotated.z();
      DataQuantW = q_rotated.w();


      int sensorIndex = i ;
      dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 3) + "," +
                      String(DataQuantY, 3) + "," +
                      String(DataQuantZ, 3) + "," +
                      String(DataQuantW, 3) + ","; 
    }
    
    else if(i==2){
      //dataForUnity += "2,0.0,1.0,0.0,0.0,";

      
      imu::Quaternion quat = bno[i].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      // Apply rotation correction — for example: +90° about X, -180° about Z
      imu::Quaternion q_rotated = rotateQuaternion(quat, 'x', 0);
      q_rotated = rotateQuaternion(q_rotated, 'y', 0);
      q_rotated = rotateQuaternion(q_rotated, 'z', 0);

      DataQuantX = -q_rotated.x();
      DataQuantY = q_rotated.y();
      DataQuantZ = -q_rotated.z();
      DataQuantW = q_rotated.w();


      int sensorIndex = i ;
      dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 3) + "," +
                      String(DataQuantY, 3) + "," +
                      String(DataQuantZ, 3) + "," +
                      String(DataQuantW, 3) + ","; 

    }
    
  }

  // ---------- 3️⃣ Send final data ----------
  Serial.println(dataForUnity);

  if (deviceConnected) {
    pTxCharacteristic->setValue(dataForUnity.c_str());
    pTxCharacteristic->notify();
    delay(10);
  }

  // ---------- 4️⃣ BLE connection handling ----------
  if (!deviceConnected && oldDeviceConnected) {
    delay(500);
    pServer->startAdvertising();
    Serial.println("start advertising");
    oldDeviceConnected = deviceConnected;
  }
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }

  delay(40);
  }
