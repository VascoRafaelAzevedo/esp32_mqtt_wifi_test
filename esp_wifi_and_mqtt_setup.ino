#include <WiFi.h>
#include <PubSubClient.h>

//WiFi SetUp
const char *ssid = "wifi";
const char *password = "12345789";

//MQTT Broker
const char *mqtt_broker = "158.178.203.109";
const char *topic1 = "test/esp32";

const char *mqtt_username = "user"; //not implemented yet
const char *mqtt_password = "pass"; //not implemented yet

const int mqtt_port  = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  // Initialize serial communication at a baud rate of 115200
  Serial.begin(115200); 
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to Wifi....");
  }
  Serial.println("Connected!!");

  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  while(!client.connected()) {
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public MQTT broker \n", client_id.c_str());
    if (client.connect(client_id.c_str())) {
      Serial.println("CONNECTED TO BROKER");
    } else {
      Serial.println("failed state ");
      Serial.print(client.state());
      delay(2000);
    }

  }

  client.publish(topic1, "Hi, I'm ESP32 ");

  client.subscribe(topic1);
  
}

void callback(char *topic, byte *payload, unsigned int length) {
    Serial.print("Message arrived in topic: ");
    Serial.println(topic);
    Serial.print("Message:");
    for (int i = 0; i < length; i++) {
        Serial.print((char) payload[i]);
    }
    Serial.println();
    Serial.println("-----------------------");
}

void loop() {
  // Print a message to the Serial Monitor
  Serial.println("Hello from ESP32!"); 
  
  // Wait for 1 second
  delay(10000); 
}