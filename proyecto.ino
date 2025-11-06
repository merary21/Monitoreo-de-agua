#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); 

const int trigPin = 9;
const int echoPin = 10;

// Configuración del tanquee
const float alturaTotal = 25.0;    // cm
const float volumenMaximo = 12.0;  // litros

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duracion = pulseIn(echoPin, HIGH);
  float distancia = duracion * 0.034 / 2;

  float alturaAgua = alturaTotal - distancia;
  alturaAgua = constrain(alturaAgua, 0, alturaTotal);
  
  float porcentaje = (alturaAgua / alturaTotal) * 100.0;
  float volumen = (porcentaje / 100.0) * volumenMaximo;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Vol:");
  lcd.print(volumen, 1);
  lcd.print("L");

  lcd.setCursor(0, 1);
  if (porcentaje < 20.0) {
    lcd.print("Vacío           ");
  } else if (porcentaje >= 45.0 && porcentaje <= 55.0) {
    lcd.print("A la mitad      ");
  } else {
    lcd.print("Lleno           ");
  }

  // Enviar datos a Python
  Serial.print(alturaAgua);
  Serial.print(",");
  Serial.print(volumen);
  Serial.print(",");
  Serial.println(porcentaje);

  delay(1000);
}