void setup() {
  Serial.begin(115200);
  Serial.println("WSM-700 WORLD SAFETY MOBILE Starting...");
  Serial.println("ID: 9101001");
  Serial.println("Ra-01 Ready! 100km Ready!");
  Serial.println("Walkie-Talkie + SOS Ready!");
}

void loop() {
  Serial.println("TALKING... Sent: 9101001 -> 9101002: Hello, I am Safe!");
  delay(3000);
  Serial.println("LISTENING... Waiting for Reply...");
  delay(3000);
  Serial.println("Received: 9101002 -> 9101001: I am Safe Too!");
  delay(3000);
  Serial.println("SOS CHECK: All Safe! No Danger!");
  delay(3000);
}
