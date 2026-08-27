#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Dirección I2C típica: 0x27 o 0x3F. Pantalla de 16 columnas x 2 filas.
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int PIN_RELE = 3;
const int PIN_SENSOR = 6;
int water; 

void setup() {
  pinMode(PIN_RELE, OUTPUT);  
  pinMode(PIN_SENSOR, INPUT); 

  // Inicialización de la pantalla LCD
  lcd.init();
  lcd.backlight();
  
  // Mensaje de bienvenida inicial
  lcd.setCursor(0, 0);
  lcd.print("Sistema Riego");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  delay(1500);
  lcd.clear();
}

void loop() { 
  water = !digitalRead(PIN_SENSOR); // Lectura del sensor

  lcd.setCursor(0, 0);

  if (water == HIGH) // Suelo húmedo (nivel lleno)
  {
    digitalWrite(PIN_RELE, HIGH); // Corta el relé
    
    // Actualización del LCD
    lcd.print("Suelo: HUMEDO   "); // Espacios extra para borrar caracteres previos
    lcd.setCursor(0, 1);
    lcd.print("Bomba: APAGADA  ");
  }
  else // Suelo seco
  {
    digitalWrite(PIN_RELE, LOW); // Activa el relé
    
    // Actualización del LCD
    lcd.print("Suelo: SECO     ");
    lcd.setCursor(0, 1);
    lcd.print("Bomba: REGANDO.. ");
  }

  delay(400); 
}
