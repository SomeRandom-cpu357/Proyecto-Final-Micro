#include <WiFi.h>
#include <esp_now.h>
#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(19, 23, 18, 17, 16, 4);

volatile uint8_t direccion = 0;      // 1 = Arriba, 2 = Abajo, 3 = Izquierda, 4 = Derecha
volatile bool nuevoMensaje = false;

void setup() {
  Serial.begin(115200);
  lcd.begin(16, 2);
  lcd.print("Receptor listo");

  WiFi.mode(WIFI_STA);
  WiFi.begin();
  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error iniciando ESP-NOW");
    return;
  }

  esp_now_register_recv_cb([](const esp_now_recv_info_t *info, const uint8_t *data, int len) {
    if (len == 1) {
      direccion = data[0];
      nuevoMensaje = true;
    }
  });
}

void loop() {
  // Prueba sin transmisor: w/s/a/d en el Serial Monitor simulan un mensaje
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'w') { direccion = 1; nuevoMensaje = true; }
    if (c == 's') { direccion = 2; nuevoMensaje = true; }
    if (c == 'a') { direccion = 3; nuevoMensaje = true; }
    if (c == 'd') { direccion = 4; nuevoMensaje = true; }
  }


// Si recibe una transmision, corre
  if (nuevoMensaje) {
    nuevoMensaje = false;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Direccion:");
    lcd.setCursor(0, 1);

    if (direccion == 1)      lcd.print("Arriba");
    else if (direccion == 2) lcd.print("Abajo");
    else if (direccion == 3) lcd.print("Izquierda");
    else if (direccion == 4) lcd.print("Derecha");

    Serial.println("Mensaje recibido");
  }
}
