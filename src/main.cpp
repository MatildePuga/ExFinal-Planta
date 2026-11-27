#include <Arduino.h>

const int sensor = A0;

const int soloSeco = 800;
const int soloMolhado = 350;

const int sensibilidade = 2;
int ultimaHumidade = -1;

void setup() {
    Serial.begin(9600);
}

void loop() {

    // Média de 10 leituras do sensor
    long soma = 0;

    for (int i = 0; i < 10; i++) {
        soma += analogRead(sensor);
        delay(10);
    }

    int valor = soma / 10;

    // Converter para percentagem
    int humidade = map(valor, soloSeco, soloMolhado, 0, 100);
    humidade = constrain(humidade, 0, 100);

    // Atualizar apenas quando a humidade mudar
    if (ultimaHumidade == -1 ||
        abs(humidade - ultimaHumidade) >= sensibilidade) {

        Serial.print("Humidade do solo: ");
        Serial.print(humidade);
        Serial.print("% - ");

        // Estado do solo
        if (humidade <= 30) {
            Serial.println("Solo seco. Regar!");
        } 
        else if (humidade < 50) {
            Serial.println("Humidade baixa");
        } 
        else if (humidade <= 80) {
            Serial.println("Humidade adequada");
        } 
        else {
            Serial.println("Solo muito humido");
        }

        ultimaHumidade = humidade;
    }
}