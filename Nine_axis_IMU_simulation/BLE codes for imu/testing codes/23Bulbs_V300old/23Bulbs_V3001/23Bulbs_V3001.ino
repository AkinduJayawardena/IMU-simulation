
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

#define BNO055_SAMPLERATE_DELAY_MS (100)   
       // Delay between data requests
#define NUM_SENSORS 6
uint8_t sensor_addresses[NUM_SENSORS] = {0x2B, 0x2E, 0x2F, 0x26, 0x2C, 0x2E};
Adafruit_BNO055 bno[NUM_SENSORS];

BLEServer *pServer = NULL;
BLECharacteristic * pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;
uint8_t txValue = 0;
// uint16_t mtu = 40;


float DataQuantX = 0;
float DataQuantY = 0;
float DataQuantZ = 0;
float DataQuantW = 0;

#define SERVICE_UUID           "56e00b53-3c71-4b10-bbbd-10350dd09707" // UART service UUID
#define CHARACTERISTIC_UUID_RX "56e00b53-3c71-4b10-bbbd-10350dd09708"
#define CHARACTERISTIC_UUID_TX "56e00b53-3c71-4b10-bbbd-10350dd09709"

/*#define Service_UUID "(uint16_t)0xBABE"
#define Chacteristic_UUID_1 "(uint16_t)0xBEE1" 
#define Chacteristic_UUID_2 "(uint16_t)0xBEE2" */

/*#define Service_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define Chacteristic_UUID_1 "6E400001-B5A3-F393-E0A9-E50E24DCCA9E" 
#define Chacteristic_UUID_2 "6E400001-B5A3-F393-E0A9-E50E24DCCA9E" */


class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
    };

    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
    }
};

class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      //std::string rxValue = pCharacteristic->getValue();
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
  /*if(!SD.begin()){
        Serial.println("Card Mount Failed");
        return;
    }
    uint8_t cardType = SD.cardType();

    if(cardType == CARD_NONE){
        Serial.println("No SD card attached");
        return;
    }*/
  
  // Create the BLE Device
  //BLEDevice::init("SparkFun_nRF52840");

  BLEDevice::init("ABCD");


  //BLEDevice::setMTU(mtu);
  // int size = BLEDevice::getMTU();
  // Serial.print("dgghhhjjjkk-------");
  // Serial.println(size);

  // Create the BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create the BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create a BLE Characteristic
  pTxCharacteristic = pService->createCharacteristic(
										CHARACTERISTIC_UUID_TX,
										BLECharacteristic::PROPERTY_NOTIFY
									);
                      
  pTxCharacteristic->addDescriptor(new BLE2902());

  BLECharacteristic * pRxCharacteristic = pService->createCharacteristic(
											 CHARACTERISTIC_UUID_RX,
											BLECharacteristic::PROPERTY_WRITE
										);

  pRxCharacteristic->setCallbacks(new MyCallbacks());

  // Start the service
  pService->start();

  // Start advertising
  pServer->getAdvertising()->start();
  Serial.println("Waiting a client connection to notify...");

  for (int i = 0; i < NUM_SENSORS; i++)
  {
    bno[i] = Adafruit_BNO055(-1, sensor_addresses[i], &Wire);
    if (!bno[i].begin())
    {
      /* There was a problem detecting the BNO055 ... check your connections */
      Serial.print("Ooops, no BNO055 detected at address 0x");
      Serial.print(sensor_addresses[i], HEX);
      Serial.println(" ... Check your wiring or I2C ADDR!");
      while (1)
        ;
    }

  delay(100);

  bno[i].setExtCrystalUse(true);
  }
  
}

void loop() {
 String dataForUnity = "";

 //Get IMU data
 for(byte w=0; w<6;w++){
  /*if(w==0){
  imu::Quaternion quat1 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = (quat1.x());
  DataQuantY = (quat1.y());
  DataQuantZ = (quat1.z());
  DataQuantW = (quat1.w());
//  Serial.print(DataQuantX);  Serial.println("  \t"); // Print quaternion w
//  Serial.print(DataQuantY);  Serial.println("  \t"); // Print quaternion x
//  Serial.print(DataQuantZ);  Serial.println("  \t"); // Print quaternion y
//  Serial.print(DataQuantW);  Serial.println("     ");   // Print quaternion z

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;                  
  
  }
 else if(w==1){
   imu::Quaternion quat2 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = (quat2.x());
  DataQuantY = (quat2.y());
  DataQuantZ = (quat2.z());
  DataQuantW = (quat2.w());

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }
 else if(w==2){
   imu::Quaternion quat3 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = (quat3.x());
  DataQuantY = (quat3.y());
  DataQuantZ = (quat3.z());
  DataQuantW = (quat3.w());

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }*/
if(w==0){
  imu::Quaternion quat1 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = 0;
  DataQuantY = 0;
  DataQuantZ = 0;
  DataQuantW = 1;
//  Serial.print(DataQuantX);  Serial.println("  \t"); // Print quaternion w
//  Serial.print(DataQuantY);  Serial.println("  \t"); // Print quaternion x
//  Serial.print(DataQuantZ);  Serial.println("  \t"); // Print quaternion y
//  Serial.print(DataQuantW);  Serial.println("     ");   // Print quaternion z

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;                  
  
  }
else if(w==1){
   imu::Quaternion quat2 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = 1;
  DataQuantY = 0;
  DataQuantZ = 0;
  DataQuantW = 0;

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }
 else if(w==2){
   imu::Quaternion quat3 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = 0;
  DataQuantY = 1;
  DataQuantZ = 0;
  DataQuantW = 0;

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }
 else if(w==3){
   imu::Quaternion quat4 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = (quat4.x());
  DataQuantY = (quat4.y());
  DataQuantZ = (quat4.z());
  DataQuantW = (quat4.w());

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }
 else if(w==4){
   imu::Quaternion quat5 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = (quat5.x());
  DataQuantY = (quat5.y());
  DataQuantZ = (quat5.z());
  DataQuantW = (quat5.w());

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }
 else if(w==5){
   imu::Quaternion quat6 = bno[w].getQuat();           // Request quaternion data from BNO055
  delay(BNO055_SAMPLERATE_DELAY_MS); 
  DataQuantX = (quat6.x());
  DataQuantY = (quat6.y());
  DataQuantZ = (quat6.z());
  DataQuantW = (quat6.w());

String IMUdata =(String(w) + "," + \
                        String(DataQuantX) + "," + \
                        String(DataQuantY) + "," + \
                        String(DataQuantZ) + "," + \
                        String(DataQuantW) + ","  \
                       );
     dataForUnity = dataForUnity + IMUdata;   
 }
 }
 delay(10);
 Serial.println(dataForUnity);
 String writedata = dataForUnity + "\n";
// appendFile(SD, "/Data.txt", writedata.c_str());
 Serial.println(" ");
    if (deviceConnected) {
      pTxCharacteristic->setValue(dataForUnity.c_str()); //.c_str()
      //  pTxCharacteristic->setValue("0,-0.15,-0.15,0.85,0");
        pTxCharacteristic->notify();
        // txValue++;
		delay(10); 
	}

    // disconnecting
    if (!deviceConnected && oldDeviceConnected) {
        delay(500); // give the bluetooth stack the chance to get things ready
        pServer->startAdvertising(); // restart advertising
        Serial.println("start advertising");
        oldDeviceConnected = deviceConnected;
    }
    // connecting
    if (deviceConnected && !oldDeviceConnected) {
		// do stuff here on connecting
        oldDeviceConnected = deviceConnected;
    }
    delay(40);
}

void appendFile(fs::FS &fs, const char * path, const char * message){
    Serial.printf("Appending to file: %s\n", path);

    File file = fs.open(path, FILE_APPEND);
    if(!file){
        Serial.println("Failed to open file for appending");
        return;
    }
    if(file.print(message)){
        Serial.println("Message appended");
    } else {
        Serial.println("Append failed");
    }
    file.close();
}
