#include <BLEDevice.h>             //Code  for test 1 senssor
#include <BLEServer.h>              
#include <BLEUtils.h>               
#include <BLE2902.h>                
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

#define BNO055_SAMPLERATE_DELAY_MS (100)   
#define NUM_SENSORS 3

uint8_t sensor_addresses[NUM_SENSORS] = {0x2B, 0x28, 0x2E};
Adafruit_BNO055 bno[NUM_SENSORS];

BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;

float DataQuantX = 0;
float DataQuantY = 0;
float DataQuantZ = 0;
float DataQuantW = 0;

/*#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"*/

#define SERVICE_UUID           "56e00b53-3c71-4b10-bbbd-10350dd09707" // UART service UUID
#define CHARACTERISTIC_UUID_RX "56e00b53-3c71-4b10-bbbd-10350dd09708"
#define CHARACTERISTIC_UUID_TX "56e00b53-3c71-4b10-bbbd-10350dd09709"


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

void setup() {
  Serial.begin(115200);
  Serial.println("Connected and Uploaded");

  //BLEDevice::init("SparkFun_nRF52840");
  BLEDevice::init("ABCD");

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
  for (int i = 1; i < 2; i++) {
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
 /* // 1️⃣ Enter config mode
Wire.beginTransmission(0x2F);  // adjest the sensor cordinates 
Wire.write(0x3D);        // OPR_MODE register
Wire.write(0x00);        // CONFIGMODE
Wire.endTransmission();
delay(25);               // wait for mode switch

// 2️⃣ Change settings (axis remap etc.)
Wire.beginTransmission(0x2F); // adjest the sensor cordinates 
Wire.write(0x41);        // AXIS_MAP_CONFIG
Wire.write(0x18);        // Your remap setting 0x12
Wire.endTransmission();
 
Wire.beginTransmission(0x2F); // adjest the sensor cordinates 
Wire.write(0x42);        // AXIS_MAP_SIGN
Wire.write(0x01);        // Your sign setting 0x02
Wire.endTransmission();

// 3️⃣ Back to operation mode
Wire.beginTransmission(0x2F);// adjest the sensor cordinates 
Wire.write(0x3D);
Wire.write(0x0C);        // NDOF
Wire.endTransmission();
delay(25);               // wait for sensor to start fusing again

//  L- hand
/*Wire.beginTransmission(0x2B);  // adjest the sensor cordinates 
Wire.write(0x3D);        // OPR_MODE register
Wire.write(0x00);        // CONFIGMODE
Wire.endTransmission();
delay(25);               // wait for mode switch

// 2️⃣ Change settings (axis remap etc.)
Wire.beginTransmission(0x2B); // adjest the sensor cordinates 
Wire.write(0x41);        // AXIS_MAP_CONFIG
Wire.write(0x12);        // Your remap setting
Wire.endTransmission();

Wire.beginTransmission(0x2B); // adjest the sensor cordinates 
Wire.write(0x42);        // AXIS_MAP_SIGN
Wire.write(0x05);        // Your sign setting
Wire.endTransmission();

// 3️⃣ Back to operation mode
Wire.beginTransmission(0x2B);// adjest the sensor cordinates 
Wire.write(0x3D);
Wire.write(0x0C);        // NDOF
Wire.endTransmission();
delay(25);               // wait for sensor to start fusing again*/
}

void loop() {
  String dataForUnity = "";
/*
  // ---------- 1️⃣ First 3 sensors: FIXED quaternion values ----------
  dataForUnity += "0,1.0,0.0,0.0,0.0,";
  dataForUnity += "1,0.0,1.0,0.0,0.0,";
  dataForUnity += "2,0.0,0.0,1.0,0.0,";

  // ---------- 2️⃣ Next 3 sensors: REAL quaternion data ----------
  for (int i = 0; i < 3; i++) {
    imu::Quaternion quat = bno[i].getQuat();
    delay(BNO055_SAMPLERATE_DELAY_MS);

    DataQuantX = quat.x();
    DataQuantY = quat.y();
    DataQuantZ = quat.z();
    DataQuantW = quat.w();

    int sensorIndex = i + 3; // sensors 3, 4, 5
    dataForUnity += String(sensorIndex) + "," +
                    String(DataQuantX, 2) + "," +
                    String(DataQuantY, 2) + "," +
                    String(DataQuantZ, 2) + "," +
                    String(DataQuantW, 2) + ",";
  }*/

  for(int i=0;i<6;i++){
    if(i==0){
      dataForUnity += "0,1.0,0.0,0.0,0.0,";
    }
    else if(i==1){ //0x2B Left  Hand
      imu::Quaternion quat = bno[0].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      DataQuantX = quat.x();
      DataQuantY = quat.y();
      DataQuantZ = quat.z();
      DataQuantW = quat.w();

      int sensorIndex = i ;
      /*dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 2) + "," +
                      String(DataQuantY, 2) + "," +
                      String(DataQuantZ, 2) + "," +
                      String(DataQuantW, 2) + ",";*/

    }
    else if(i==2){ //0x2F Right Hand
      imu::Quaternion quat = bno[1].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      DataQuantX = -quat.x(); //// x z adjest to negative for match sensor and processing software// 
      DataQuantY = quat.y();
      DataQuantZ = -quat.z();
      DataQuantW = quat.w();

      int sensorIndex = i ; 
      /*dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 4) + "," +
                      String(DataQuantY, 4) + "," +
                      String(DataQuantZ, 4) + "," +
                      String(DataQuantW, 4) + ",";*/
      Serial.print("Quaternion -> ");
      Serial.print("w: "); Serial.print(DataQuantW, 4);
      Serial.print(" x: "); Serial.print(DataQuantX, 4);
      Serial.print(" y: "); Serial.print(DataQuantY, 4);
      Serial.print(" z: "); Serial.println(DataQuantZ, 4);

    }
    else if(i==3){
      dataForUnity += "3,0.0,1.0,0.0,0.0,";
    }
    else if(i==4){ //0x2E spine
      imu::Quaternion quat = bno[2].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      /*DataQuantX = quat.x();
      DataQuantY = quat.y();
      DataQuantZ = quat.z();
      DataQuantW = quat.w();

      int sensorIndex = i ;
      dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 2) + "," +
                      String(DataQuantY, 2) + "," +
                      String(DataQuantZ, 2) + "," +
                      String(DataQuantW, 2) + ",";*/
      
    }
    else if(i==5){
      dataForUnity += "5,0.0,0.0,1.0,0.0,";
    }
  }

  // ---------- 3️⃣ Send final data ----------
  //Serial.println(dataForUnity);

  /*if (deviceConnected) {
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

  delay(40);*/
  }
