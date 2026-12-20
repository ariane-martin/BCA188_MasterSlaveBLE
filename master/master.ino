#include <BLEDevice.h>
#include <BLEClient.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

#define BUTTON_PIN 18

#define SERVICE_UUID "f64eb388-230b-4b56-8882-aaadee8c9714"
#define CHARACTERISTIC_UUID "75e30884-d4e2-4354-8f63-0dd187996abc"

bool ledState = false;
bool lastButtonState = HIGH;

BLEUUID serviceUUID(SERVICE_UUID);
BLEUUID characteristicUUID(CHARACTERISTIC_UUID);

bool sendCommandToSlave(const char *slaveName, String command) {
  Serial.println();
  Serial.print("Searching for ");
  Serial.println(slaveName);

  BLEScan *scan = BLEDevice::getScan();
  scan->setActiveScan(true);
  scan->setInterval(100);
  scan->setWindow(99);

  BLEScanResults* results = scan->start(5, false);

  BLEAdvertisedDevice *target = nullptr;

  for (int i = 0; i < results->getCount(); i++) {
    BLEAdvertisedDevice device = results->getDevice(i);

    if (device.getName() == slaveName &&
        device.haveServiceUUID() &&
        device.isAdvertisingService(serviceUUID)) {

      target = new BLEAdvertisedDevice(device);
      break;
    }
  }

  scan->clearResults();

  if (target == nullptr) {
    Serial.print("Could not find ");
    Serial.println(slaveName);
    return false;
  }

  Serial.print("Found ");
  Serial.println(slaveName);

  BLEClient *client = BLEDevice::createClient();

  Serial.println("Connecting...");

  if (!client->connect(target)) {
    Serial.println("Connection failed!");
    delete target;
    delete client;
    return false;
  }

  Serial.println("Connected!");

  BLERemoteService *service = client->getService(serviceUUID);

  if (service == nullptr) {
    Serial.println("Service not found!");
    client->disconnect();
    delete target;
    delete client;
    return false;
  }

  BLERemoteCharacteristic *characteristic =
    service->getCharacteristic(characteristicUUID);

  if (characteristic == nullptr) {
    Serial.println("Characteristic not found!");
    client->disconnect();
    delete target;
    delete client;
    return false;
  }

  characteristic->writeValue(
    (uint8_t *)command.c_str(),
    command.length(),
    true
  );

  Serial.print("Command sent to ");
  Serial.print(slaveName);
  Serial.print(": ");
  Serial.println(command);

  client->disconnect();

  delete target;
  delete client;

  return true;
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  BLEDevice::init("BLE_MASTER");

  Serial.println("MASTER READY");
  Serial.println("Press button to control both Slaves.");
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    delay(40);

    if (digitalRead(BUTTON_PIN) == LOW) {
      ledState = !ledState;

      String command = ledState ? "ON" : "OFF";

      Serial.println("======================");
      Serial.print("MASTER COMMAND: ");
      Serial.println(command);

      sendCommandToSlave("BLE_SLAVE_1", command);
      sendCommandToSlave("BLE_SLAVE_2", command);

      Serial.println("======================");

      while (digitalRead(BUTTON_PIN) == LOW) {
        delay(10);
      }
    }
  }

  lastButtonState = buttonState;
  delay(10);
}
