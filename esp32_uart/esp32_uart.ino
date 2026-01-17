// ESP32 UART Example - 9600 baud
// Works with ESP32-WROOM-32 DevKitC V4 and most ESP32 boards

void setup() {
    // Initialize UART0 (default Serial) at 9600 baud
    Serial.begin(9600);
    
    // Wait for serial port to connect (optional, for debugging)
    delay(100);
}

void loop() {
    Serial.print("Hello from the VM! \r\n");
    delay(1000);  // 1 second delay
}
