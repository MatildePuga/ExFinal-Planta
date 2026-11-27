#include <Arduino.h>

void setup() {
    Serial.begin(9600);
}

void loop() {
    int valor = analogRead(A0);

    int humidade = map(valor, 800, 350, 0, 100);
    humidade = constrain(humidade, 0, 100);

    Serial.print("Humidade do solo: ");
    Serial.print(humidade);
    Serial.println("%");

    delay(1000);