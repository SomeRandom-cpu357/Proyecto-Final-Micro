// RECEPTOR: recibe por ESP-NOW una direccion (1-4) y mueve un muñequito en la LCD 16x2

#include <WiFi.h>
#include <esp_now.h>
#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7 (modo 4 bits, RW a GND)
LiquidCrystal lcd(19, 23, 18, 17, 16, 4);

volatile uint8_t direccion = 0;      // 1 = Arriba, 2 = Abajo, 3 = Izquierda, 4 = Derecha
volatile bool nuevoMensaje = false;  // se activa cuando llega una direccion

int x = 0;   // columna del muñequito
int y = 0;   // fila del muñequito 

// Muñequito (stick figure) de 5x8 puntos
byte persona[8] = {
  B01110,   //  cabeza
  B01110,   //  cabeza
  B00100,   //  cuello
  B11111,   //  brazos
  B00100,   //  cuerpo
  B01010,   //  piernas
  B10001,   //  pies
  B00000
};

void setup() {
  Serial.begin(115200);
  lcd.begin(16, 2);
  lcd.createChar(1, persona);   // guarda el muñequito como el caracter 1
  lcd.print("Receptor listo");

  // Encender el radio y mostrar la MAC (la que usa el emisor)
  WiFi.mode(WIFI_STA);
  WiFi.begin();
  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error iniciando ESP-NOW");
    return;
  }

  // Se ejecuta cada vez que llega un paquete; solo acepta paquetes de 1 byte
  esp_now_register_recv_cb([](const esp_now_recv_info_t *info, const uint8_t *data, int len) {
    if (len == 1) {
      direccion = data[0];
      nuevoMensaje = true;
    }
  });

  // Dibujar el muñequito en la esquina de arriba a la izquierda
  delay(1000);
  lcd.clear();
  lcd.setCursor(x, y);
  lcd.write(byte(1));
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

  if (nuevoMensaje) {
    nuevoMensaje = false;

    // Borrar el muñequito de donde estaba
    lcd.setCursor(x, y);
    lcd.print(" ");

    // Mover sin salirse de la pantalla
    if (direccion == 1 && y > 0)       y--;   // Arriba
    else if (direccion == 2 && y < 1)  y++;   // Abajo
    else if (direccion == 3 && x > 0)  x--;   // Izquierda
    else if (direccion == 4 && x < 15) x++;   // Derecha

    // Dibujar el muñequito en la nueva posicion
    lcd.setCursor(x, y);
    lcd.write(byte(1));

    Serial.println("Mensaje recibido");
  }
}