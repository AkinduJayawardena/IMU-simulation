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

#define BNO055_SAMPLERATE_DELAY_MS (100)   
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
      imu::Quaternion quat = bno[0].getQuat();
      delay(BNO055_SAMPLERATE_DELAY_MS);

      DataQuantX = quat.x();
      DataQuantY = quat.y();
      DataQuantZ = quat.z();
      DataQuantW = quat.w();

      int sensorIndex = i ;
      dataForUnity += String(sensorIndex) + "," +
                      String(DataQuantX, 2) + "," +
                      String(DataQuantY, 2) + "," +
                      String(DataQuantZ, 2) + "," +
                      String(DataQuantW, 2) + ",";

    }
    else if(i==1){
      dataForUnity += "1,1.0,0.0,0.0,0.0,";
    }
    
    else if(i==2){
      dataForUnity += "2,0.0,1.0,0.0,0.0,";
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
