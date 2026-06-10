#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

#define BNO055_SAMPLERATE_DELAY_MS (100)

// Two sensor I2C addresses
#define SENSOR0_ADDR 0x2F
#define SENSOR1_ADDR 0x2B

Adafruit_BNO055 bno0 = Adafruit_BNO055(-1, SENSOR0_ADDR, &Wire);
Adafruit_BNO055 bno1 = Adafruit_BNO055(-1, SENSOR1_ADDR, &Wire);

// BLE setup
BLEServer *pServer = NULL;
BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;
bool oldDeviceConnected = false;

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

// BLE callbacks
class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) { deviceConnected = true; };
  void onDisconnect(BLEServer *pServer) { deviceConnected = false; }
};

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String rxValue = pCharacteristic->getValue();
    if (rxValue.length() > 0) {
      Serial.print("Received Value: ");
      Serial.println(rxValue);
    }
  }
};

// Set BNO055 to AMG (raw Accel+Mag+Gyro) mode
void setMode_AMG(uint8_t address) {
  Wire.beginTransmission(address);
  Wire.write(0x3D);
  Wire.write(0x07); // AMG mode
  Wire.endTransmission();
  delay(30);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Starting BLE + Dual BNO055 Raw Data Stream...");

  // BLE setup
  BLEDevice::init("SparkFun_nRF52840");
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
  Serial.println("BLE advertising started... Waiting for client.");

  // Initialize I2C
  Wire.begin();

  // Initialize both BNO055 sensors
  if (!bno0.begin()) {
    Serial.println("❌ BNO055 not detected at 0x2F!");
    while (1);
  }
  delay(100);
  if (!bno1.begin()) {
    Serial.println("❌ BNO055 not detected at 0x2B!");
    while (1);
  }
  delay(100);

  // Configure both sensors
  setMode_AMG(SENSOR0_ADDR);
  setMode_AMG(SENSOR1_ADDR);
  bno0.setExtCrystalUse(true);
  bno1.setExtCrystalUse(true);
  Serial.println("✅ Both sensors initialized successfully!");
}

void loop() {

  float DataQuantX0, DataQuantY0, DataQuantZ0, DataQuantW0;
  float DataQuantX1, DataQuantY1, DataQuantZ1, DataQuantW1;

  sensors_event_t accel0, mag0, gyro0, temp0;
  sensors_event_t accel1, mag1, gyro1, temp1;

  // Read sensor 0 (ID = 0)
  bno0.getEvent(&accel0, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno0.getEvent(&mag0, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno0.getEvent(&gyro0, Adafruit_BNO055::VECTOR_GYROSCOPE);

  // Read sensor 1 (ID = 1)
  bno1.getEvent(&accel1, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  bno1.getEvent(&mag1, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  bno1.getEvent(&gyro1, Adafruit_BNO055::VECTOR_GYROSCOPE);


  imu::Quaternion quat0 = bno0.getQuat();
  delay(BNO055_SAMPLERATE_DELAY_MS);

  DataQuantX0 = quat0.x();
  DataQuantY0 = quat0.y();
  DataQuantZ0 = quat0.z();
  DataQuantW0 = quat0.w();
  
  imu::Quaternion quat1 = bno1.getQuat();
  delay(BNO055_SAMPLERATE_DELAY_MS);

  DataQuantX1 = quat1.x();
  DataQuantY1 = quat1.y();
  DataQuantZ1 = quat1.z();
  DataQuantW1 = quat1.w();
  // Create combined data string
  String dataRow = "";

  // Sensor 0 data
  dataRow += "0," +
             String(accel0.acceleration.x, 3) + "," +
             String(accel0.acceleration.y, 3) + "," +
             String(accel0.acceleration.z, 3) + "," +
             String(gyro0.gyro.x, 3) + "," +
             String(gyro0.gyro.y, 3) + "," +
             String(gyro0.gyro.z, 3) + ","+
             String(mag0.magnetic.x, 3) + "," +
             String(mag0.magnetic.y, 3) + "," +
             String(mag0.magnetic.z, 3) + ","+
             String(DataQuantX0, 2) + "," +
             String(DataQuantY0, 2) + "," +
             String(DataQuantZ0, 2) + "," +
             String(DataQuantW0, 2) ;

  // Sensor 1 data
  dataRow += ",1," +
             String(accel1.acceleration.x, 3) + "," +
             String(accel1.acceleration.y, 3) + "," +
             String(accel1.acceleration.z, 3) + "," +
             String(gyro1.gyro.x, 3) + "," +
             String(gyro1.gyro.y, 3) + "," +
             String(gyro1.gyro.z, 3) +"," +
             String(mag1.magnetic.x, 3) + "," +
             String(mag1.magnetic.y, 3) + "," +
             String(mag1.magnetic.z, 3) + "," +
             String(DataQuantX1, 2) + "," +
             String(DataQuantY1, 2) + "," +
             String(DataQuantZ1, 2) + "," +
             String(DataQuantW1, 2) ;

  // Print to serial
  Serial.println(dataRow);

  // Send via BLE
  if (deviceConnected) {
    pTxCharacteristic->setValue(dataRow.c_str());
    pTxCharacteristic->notify();
  }

  // BLE reconnection handling
  if (!deviceConnected && oldDeviceConnected) {
    delay(500);
    pServer->startAdvertising();
    Serial.println("Restart advertising...");
    oldDeviceConnected = deviceConnected;
  }
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }

  delay(BNO055_SAMPLERATE_DELAY_MS);
}
