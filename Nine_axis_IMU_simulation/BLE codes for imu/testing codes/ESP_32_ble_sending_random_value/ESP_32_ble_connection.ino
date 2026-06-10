#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

BLECharacteristic *pCharacteristic; 
bool device_connected = false;
int txValue =0;

//#define Service_UUID  "89328bad-7d46-478f-895a-6e6b65149303"
//#define Chacteristic_UUID_TX "768eb97f-0b0b-48c8-a410-f8b15f737c94"

#define Service_UUID "0xBABE"
#define Chacteristic_UUID_1 "0xBEE1" 
#define Chacteristic_UUID_2 "0xBEE2" 


class MyServerCallbacks: public BLEServerCallbacks {
  void onConnect(BLEServer* pServer){
    device_connected = true;
    Serial.println("Client connected");
  }

  void onDisconnect(BLEServer *pServer){
    device_connected = false;
    Serial.println("Client disconnected");
  }
};



void setup() {
    Serial.begin(9600);
    Serial.println("Starting BLE work!");

    BLEDevice::init("ESP32-BLE");

    BLEServer *pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService *pService = pServer->createService(Service_UUID);

    pCharacteristic = pService->createCharacteristic(
                      Chacteristic_UUID_1,
                      BLECharacteristic::PROPERTY_NOTIFY //| BLECharacteristic::PROPERTY_READ //
                    );
    pCharacteristic->addDescriptor(new BLE2902());

    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(Service_UUID);
    pAdvertising->start();

    Serial.println("waiting for a client connection to notify");
}

void loop() {
    
    if (device_connected) {
        txValue = random(0,20);
        char txstring[8];
          
        dtostrf(txValue, 1, 2, txstring);

        pCharacteristic->setValue(txstring);
        pCharacteristic->notify();

          
        Serial.println("Sent value: " + String(txstring));
      }

       

  delay(1000); 

}

