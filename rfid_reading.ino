#include <Wire.h>
#include <Adafruit_PN532.h>
#include <WiFi.h>
#include <HTTPClient.h>

#define SDA_PIN 8
#define SCL_PIN 9
Adafruit_PN532 nfc(SDA_PIN, SCL_PIN);

// NEED TO MODIFY THESE TO MATCH WHERE YOU ARE! --------------
const char* ssid = "ConantAkash";
const char* password = "Nikidli2004";
// -----------------------------------------------------------

const char* serverName = "http://192.168.1.19:5000/rfid";

void sendGameStateToServer(String rfid_reading);

void setup() {
    // Init serial communications
    Serial.begin(9600);
    
    // Init connection to PN532 RFID reader
    Serial.println("Initializing PN532...");
    nfc.begin();

    uint32_t version = nfc.getFirmwareVersion();
    if (!version) {
        Serial.println("Didn't find PN532 board");
        while (1);
    }

    nfc.SAMConfig();
    Serial.println("PN532 initialized!");

    // Init conection to wifi
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nConnected!");

    Serial.println("\nSetup complete!");
}

void loop() {
    Serial.println("Waiting for NFC tag...");
    uint8_t success;
    uint8_t uid[7];
    uint8_t uidLength = 0;

    // Try to read from RFID
    success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength);
    if (!success) {
        delay(1000);
        return;
    }

    // Successful in reading from RFID!! ------------------------------
    
    // Get RFID and format as string
    String rfid_reading = "";   // <-- Use String for dynamic text
    Serial.print("Found NFC tag with UID: ");
    for (uint8_t i = 0; i < uidLength; i++) {
        // format as string
        Serial.print(uid[i], HEX);
        Serial.print(" ");
        rfid_reading += String(uid[i], HEX);
    }
    Serial.println();

    // Make sure wifi works
    if(WiFi.status() != WL_CONNECTED){
        delay(1000);
        return;
    }

    // WiFi is connected and good to go!! ------------------------------

    // Send RFID over HTTP packet to server
    sendGameStateToServer(rfid_reading);

    delay(1000);
}

void sendGameStateToServer(String rfid_reading) {
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    // JSON data to send
    String jsonData = "{\"sensor\":\"esp32s3\",\"value\":\"" + rfid_reading + "\"}";

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode > 0) {
      Serial.printf("HTTP Response code: %d\n", httpResponseCode);
      Serial.println(http.getString());
    } else {
      Serial.printf("Error code: %d\n", httpResponseCode);
    }

    http.end();
}
