#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==============================
// CONFIGURACAO
// ==============================

const int SENSOR = A0;
const int DRY = 50;
const int WET = 650;
const int WATER = 30;
const int LOSS = 5;

// Enderecos possiveis do LCD

LiquidCrystal_I2C lcd27(0x27, 16, 2);
LiquidCrystal_I2C lcd3F(0x3F, 16, 2);

LiquidCrystal_I2C* lcd = nullptr;

// ==============================
// DESENHOS PERSONALIZADOS
// ==============================

// FLOR SAUDAVEL

byte flowerLeft[8] = {
  0b10000,
  0b11100,
  0b01111,
  0b00000,
  0b11100,
  0b01111,
  0b00011,
  0b00001
};

byte flowerRight[8] = {
  0b00011,
  0b01110,
  0b11100,
  0b10000,
  0b10000,
  0b10111,
  0b11110,
  0b10000
};

// VASO FELIZ

byte potLeft[8] = {
  0b11111,
  0b01000,
  0b01010,
  0b01000,
  0b01010,
  0b01001,
  0b01000,
  0b00111
};

byte potRight[8] = {
  0b11111,
  0b00010,
  0b01010,
  0b00010,
  0b01010,
  0b10010,
  0b00010,
  0b11100
};

// FLOR SECA

byte dryLeft[8] = {
  0b00000,
  0b00000,
  0b00110,
  0b01101,
  0b01001,
  0b00001,
  0b00011,
  0b00101
};

byte dryRight[8] = {
  0b00000,
  0b01110,
  0b11010,
  0b10000,
  0b10000,
  0b11110,
  0b11010,
  0b10000
};

// VASO TRISTE

byte dryPotLeft[8] = {
  0b11111,
  0b01000,
  0b01010,
  0b01000,
  0b01001,
  0b01010,
  0b01000,
  0b00111
};

byte dryPotRight[8] = {
  0b11111,
  0b00010,
  0b01010,
  0b00010,
  0b10010,
  0b01010,
  0b00010,
  0b11100
};

// ==============================
// DETETAR LCD
// ==============================

bool detectLCD(byte address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

// ==============================
// INICIAR
// ==============================

void setup() {

  Serial.begin(115200);
  pinMode(SENSOR, INPUT);

  Wire.begin();
  delay(100);

  // Detetar automaticamente o endereco

  if (detectLCD(0x27)) {

    lcd = &lcd27;
    Serial.println("LCD encontrado: 0x27");

  } else if (detectLCD(0x3F)) {

    lcd = &lcd3F;
    Serial.println("LCD encontrado: 0x3F");

  } else {

    Serial.println("LCD nao encontrado");

    // Procurar outros enderecos I2C

    for (byte address = 1; address < 127; address++) {

      if (detectLCD(address)) {
        Serial.print("Dispositivo I2C: 0x");
        Serial.println(address, HEX);
      }

    }

    return;
  }

  // Inicializar o ecra

  lcd->init();
  lcd->backlight();
  lcd->clear();

  // Carregar desenhos personalizados

  lcd->createChar(0, flowerLeft);
  lcd->createChar(1, flowerRight);
  lcd->createChar(2, potLeft);
  lcd->createChar(3, potRight);

  lcd->createChar(4, dryLeft);
  lcd->createChar(5, dryRight);
  lcd->createChar(6, dryPotLeft);
  lcd->createChar(7, dryPotRight);

  // Mensagem inicial

  lcd->setCursor(0, 0);
  lcd->print("PLANT MONITOR");

  lcd->setCursor(0, 1);
  lcd->print("A iniciar...");

  delay(1500);

  lcd->clear();
}

// ==============================
// CICLO PRINCIPAL
// ==============================

void loop() {

  // Verificar se o LCD foi encontrado

  if (lcd == nullptr) {
    delay(1000);
    return;
  }

  // Media de 10 leituras do sensor

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(SENSOR);
    delay(10);

  }

  int raw = total / 10;

  // Converter para percentagem

  int humidity = constrain(
    map(raw, DRY, WET, 0, 100),
    0, 100
  );

  // Calcular dias ate a proxima rega

  int days = 0;

  if (humidity > WATER) {

    days = (humidity - WATER + LOSS - 1) / LOSS;

  }

  // Mostrar dados no Serial Monitor

  Serial.print("Sensor: ");
  Serial.print(raw);
  Serial.print(" | Humidade: ");
  Serial.print(humidity);
  Serial.println("%");

  // ==============================
  // DESENHAR A PLANTA E O VASO
  // ==============================

  if (humidity <= WATER) {

    // Flor seca

    lcd->setCursor(0, 0);
    lcd->write(byte(4));
    lcd->write(byte(5));

    // Vaso triste

    lcd->setCursor(0, 1);
    lcd->write(byte(6));
    lcd->write(byte(7));

  } else {

    // Flor saudavel

    lcd->setCursor(0, 0);
    lcd->write(byte(0));
    lcd->write(byte(1));

    // Vaso feliz

    lcd->setCursor(0, 1);
    lcd->write(byte(2));
    lcd->write(byte(3));

  }

  // ==============================
  // MOSTRAR HUMIDADE
  // ==============================

  char line[17];

  lcd->setCursor(3, 0);

  snprintf(
    line,
    sizeof(line),
    "HUMIDADE:%3d%%",
    humidity
  );

  lcd->print(line);

  // ==============================
  // PREVISAO DA REGA
  // ==============================

  lcd->setCursor(3, 1);

  if (humidity <= WATER) {

    lcd->print("REGAR HOJE   ");

  } else {

    snprintf(
      line,
      sizeof(line),
      "REGA:%2d DIAS ",
      days
    );

    lcd->print(line);

  }

  delay(500);
}