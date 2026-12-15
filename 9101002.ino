// WORLD SAFETY MOBILE - MOBILE 2 - FREE CODE
// Hardware can be sold. Code is ALWAYS FREE.
// ID: 9101002 - Phone 2

#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

// MOBILE 2 ID
String MY_ID = "9101002";
// MOBILE 1 ID - Who to call
String FRIEND_ID = "9101001";

// Pins - ESP32-C3
#define LORA_SCK 4
#define LORA_MISO 5
#define LORA_MOSI 6
#define LORA_NSS 7
#define LORA_RST 10
#define LORA_DIO0 2
#define PTT_BUTTON 0
#define MIC_PIN 3
#define SPEAKER_PIN 1

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  pinMode(PTT_BUTTON, INPUT_PULLUP);
  
  Wire.begin(8, 9);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("World Safety Mobile");
  display.println("ID: " + MY_ID);
  display.println("Calling: " + FRIEND_ID);
  display.println("Ready...");
  display.display();

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_NSS);
  LoRa.setPins(LORA_NSS, LORA_RST, LORA_DIO0);
  LoRa.begin(865E6);
  LoRa.setSpreadingFactor(12);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(5);
  LoRa.setTxPower(20);
}

void loop() {
  if (digitalRead(PTT_BUTTON) == LOW) {
    String msg = MY_ID + " -> " + FRIEND_ID + ": Hello, I am Safe!";
    LoRa.beginPacket();
    LoRa.print(msg);
    LoRa.endPacket();
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("Sending to:");
    display.println(FRIEND_ID);
    display.println(msg);
    display.display();
    delay(500);
  }

  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("Received:");
    display.println(incoming);
    display.println("RSSI: " + String(LoRa.packetRssi()));
    display.display();
    tone(SPEAKER_PIN, 1000, 200);
  }
}
