#define W 2
#define A 4
#define S 17
#define D 18
#define JX 14
#define JY 12

int up = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Movement Controls (WASD)");
  pinMode(W, INPUT_PULLDOWN);
  pinMode(A, INPUT_PULLDOWN);
  pinMode(S, INPUT_PULLDOWN);
  pinMode(D, INPUT_PULLDOWN);
  pinMode(JY, INPUT_PULLDOWN);
  pinMode(JX, INPUT_PULLDOWN);
}

void loop() {
  buttonInputs();
  joystickInputs();
  delay(500);
}


void buttonInputs()
{
  if(digitalRead(W))
  {
    Serial.println("Up");
  }
  else if(digitalRead(A))
  {
    Serial.println("Left");
  }
  else if(digitalRead(S))
  {
    Serial.println("Down");
  }
  else if(digitalRead(D))
  {
    Serial.println("Right");
  }
}

void joystickInputs()
{
  if(analogRead(JY) == 4095)
  {
    Serial.println("Up");
  }
  else if(analogRead(JY) == 0)
  {
    Serial.println("Down");
  }
  else if(analogRead(JX) == 4095)
  {
    Serial.println("Left");
  }
  else if(analogRead(JX) == 0)
  {
    Serial.println("Right");
  }
}