// Definicion de pines
const int potPin = A0;
const int lm35Pin = A1;
const int ledPin = 8;

void setup() {

  Serial.begin(9600);
  
  // Configuro el pin 8 para que se convierta en la salida cuando yo se lo pida. Si no lo hago todos serian INPUT
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // 1. Fase de Lectura Analógica (0 a 1023)
  
  // se limpia el canal A0 y lee la perilla
  analogRead(potPin); // Lectura fantasma (dummy read)
  delay(5);           // 5 milisegundos al capacitor interno para estabilizarse
  int potValue = analogRead(potPin); // guardamos el dato real

  // se limpia el canal A1 y leemos el sensor
  analogRead(lm35Pin); // Lectura fantasma para vaciar la basura del potenciómetro
  delay(5);            // Esperamos estabilización
  int lm35Raw = analogRead(lm35Pin); // Guardamos la temperatura limpia

  // 2. Fase de Escalamiento o Conversión
  // El ADC divide 5V en 1024 partes. El LM35 da 10mV o 0.01V por cada grado.
  float voltage = lm35Raw * (5.0 / 1023.0);
  float tempCelsius = voltage * 100.0;

  // 3. Fase de Decision para el LED (Digital PWM)
  // El led prendera al detectar cierto calor (ej. > 28°C)
  if (tempCelsius > 28.0) {
    digitalWrite(ledPin, HIGH); // Encender LED
  } else {
    digitalWrite(ledPin, LOW);  // Apagar LED
  }

  // 4. Fase de Transmisión Serial
  // datos separados por una coma para que Python los pueda cortar
  Serial.print(potValue);
  Serial.print(",");
  Serial.println(tempCelsius); 

  // Pausa de 500 milisegundos para no saturar bufer
  delay(500); 
}