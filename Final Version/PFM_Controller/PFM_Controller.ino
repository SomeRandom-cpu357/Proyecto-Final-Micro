//EMITTER: Sends via ESP_Now the direction based on the controller's input

#include <WiFi.h>
#include <esp_now.h>

uint8_t receptorAddress[] = {0x1C, 0xC3, 0xAB, 0xBA, 0xBC, 0xF8}; //MAC Address of the Receptor ESP32
uint8_t msg = 0; //Message integer that will be transmitted from the Emitter ESP32 to the Receiver ESP32

//Pin definitions for the built-in LED, the four buttons, and the joystick
#define LED_BUILTIN 2
#define W 22
#define A 23
#define S 32
#define D 33
#define JX 34
#define JY 35

void setup() {
  //Sets the Serial Monitor to the correct baud rate for debugging information
  Serial.begin(115200);

  //Pin mode configurations for each of the four buttons
  pinMode(W, INPUT_PULLDOWN);
  pinMode(A, INPUT_PULLDOWN);
  pinMode(S, INPUT_PULLDOWN);
  pinMode(D, INPUT_PULLDOWN);

  //Pin mode configurations for the joystick
  pinMode(JY, INPUT);
  pinMode(JX, INPUT);

  //Pin mode configuration for the built-in LED (turns on when the Emitter ESP32 is connected to a power supply)
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);

  //Initializes WiFi and connects the Emitter ESP32 to the Receptor ESP32 via P2P (Peer-to-Peer) using ESP_Now
  WiFi.mode(WIFI_STA);
  if(esp_now_init() != ESP_OK) return;
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receptorAddress, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  //Function calls for the button & joystick inputs which are set to constantly listen for the appropriate event with a 125ms delay
  buttonInputs();
  joystickInputs();
  delay(125);
  msg = 0;
}

/*
buttonInputs method
Task: Read the input of the buttons from the Emitter ESP32 and send the respective data over to the receptor ESP32
*/
void buttonInputs()
{
  if(digitalRead(W))
  {
    Serial.println("Up");
    msg = 1;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
  else if(digitalRead(A))
  {
    Serial.println("Left");
    msg = 3;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
  else if(digitalRead(S))
  {
    Serial.println("Down");
    msg = 2;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
  else if(digitalRead(D))
  {
    Serial.println("Right");
    msg = 4;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
}

/*
joystickInputs method
Task: Read the input from the joystick connected to the Emitter ESP32 and send the respective data over to the receptor ESP32
*/
void joystickInputs()
{
  if(analogRead(JY) == 4095)
  {
    Serial.println("Up");
    msg = 1;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
  else if(analogRead(JY) == 0)
  {
    Serial.println("Down");
    msg = 2;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
  else if(analogRead(JX) == 4095)
  {
    Serial.println("Left");
    msg = 3;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
  else if(analogRead(JX) == 0)
  {
    Serial.println("Right");
    msg = 4;
    esp_now_send(receptorAddress, &msg, sizeof(msg));
  }
}
