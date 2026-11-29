//TODO: Pins to define: 22 (W), 23 (A), 32 (S), 33 (D) (DONE)
//TODO: Figure out which 2 pins to use for the joystick (DONE)
//TODO: Connect the rest of the buttons and test for the expected response (DONE)
//TODO: Connect the joystick and test for the expected response (DONE)
//TODO: Implement WiFi functionality and test for the expected response (DONE)

#include <WiFi.h>
#include <esp_now.h>

uint8_t receptorAddress[] = {0x1C, 0xC3, 0xAB, 0xBA, 0xBC, 0xF8};
uint8_t msg = 0;

#define LED_BUILTIN 2
#define W 22
#define A 23
#define S 32
#define D 33
#define JX 34
#define JY 35

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Movement Controls (WASD)");
  pinMode(W, INPUT_PULLDOWN);
  pinMode(A, INPUT_PULLDOWN);
  pinMode(S, INPUT_PULLDOWN);
  pinMode(D, INPUT_PULLDOWN);
  pinMode(JY, INPUT);
  pinMode(JX, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  WiFi.mode(WIFI_STA);
  if(esp_now_init() != ESP_OK) return;
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receptorAddress, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  // put your main code here, to run repeatedly:
  buttonInputs();
  joystickInputs();
  delay(500);
  msg = 0;
}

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
