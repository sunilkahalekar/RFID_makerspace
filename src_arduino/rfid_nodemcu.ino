#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>

// 1. WiFi Credentials
const char* ssid = "YOUR_WIFI_NAME";         // Replace with your WiFi Name
const char* password = "YOUR_WIFI_PASSWORD"; // Replace with your WiFi Password

// 2. Server URL (Your Computer's IP)
// Ensure this matches the folder name you created in htdocs
const char* serverUrl = "http://10.185.101.216/rfid_system/post_data.php";

// 3. Pin Definitions for RC522
#define SS_PIN D4
#define RST_PIN D3
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  SPI.begin();          // Init SPI bus
  mfrc522.PCD_Init();    // Init MFRC522 card
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Network!");
  Serial.print("NodeMCU IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.println("Ready to scan RFID tags...");
}

void loop() {
  // Check if a new card is present
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Convert the ID bytes to a String
  String cardID = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    cardID += String(mfrc522.uid.uidByte[i], HEX);
  }
  
  Serial.println("--------------------------");
  Serial.println("Card Scanned: " + cardID);

  // Send Data to PHP Server
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    // Initialize the HTTP request
    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    
    // Prepare the POST data
    String postData = "card_id=" + cardID;
    
    // Send the request
    int httpResponseCode = http.POST(postData);
    
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Server Response Code: " + String(httpResponseCode));
      Serial.println("Message: " + response);
    } else {
      Serial.print("Error in sending POST: ");
      Serial.println(http.errorToString(httpResponseCode).c_str());
    }
    
    http.end(); // Close connection
  } else {
    Serial.println("WiFi Disconnected");
  }

  // Wait 3 seconds to prevent multiple rapid scans of the same card
  delay(3000); 
  Serial.println("Ready for next scan...");
}