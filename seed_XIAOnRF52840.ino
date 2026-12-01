#include <ArduinoBLE.h>

BLEService dataService(
  "19B10000-E8F2-537E-4F6C-D104768A1214"
);

BLEStringCharacteristic dataCharacteristic(
  "19B10001-E8F2-537E-4F6C-D104768A1214",
  BLERead | BLENotify,
  20
);

String incoming = "";

void setup() {
  Serial.begin(115200);   // XIAO USB debugging
  Serial1.begin(9600);    // XIAO D7 RX, D6 TX

  if (!BLE.begin()) {
    Serial.println("BLE failed to start");
    while (true);
  }

  BLE.setLocalName("XIAO-UNO");
  BLE.setAdvertisedService(dataService);

  dataService.addCharacteristic(dataCharacteristic);
  BLE.addService(dataService);

  dataCharacteristic.writeValue("Ready!");
  BLE.advertise();

  Serial.println("XIAO-UNO is advertising");
}

void loop() {
  BLE.poll();

  while (Serial1.available() > 0) {
    char c = Serial1.read();

    // Immediately show every received character over USB.
    Serial.write(c);

    if (c == '\n') {
      incoming.trim();

      if (incoming.length() > 0) {
        if (incoming.length() > 20) {
          incoming.remove(20);
        }

        dataCharacteristic.writeValue(incoming);
        Serial.print("Sent to BLE: ");
        Serial.println(incoming);
      }

      incoming = "";
    } else if (c != '\r' && incoming.length() < 20) {
      incoming += c;
    }
  }
}