#include <Arduino.h>
#include <Wire.h>

// CONFIGURACAO

const int SENSOR = A0;
const int DRY = 50;
const int WET = 650;
const int WATER = 30;
const int LOSS = 5;

const byte LCD = 0x3E;

// COMUNICACAO COM O ECRA

void command(byte value) {
  Wire.beginTransmission(LCD);
  Wire.write(0x80);
  Wire.write(value);
  Wire.endTransmission();
  delayMicroseconds(60);
}

void character(byte value) {
  Wire.beginTransmission(LCD);
  Wire.write(0x40);
  Wire.write(value);
  Wire.endTransmission();
}

void cursor(byte col, byte row) {
  command(0x80 | (col + row * 0x40));
}

void text(const char* value) {
  while (*value) {
    character(*value++);
  }
}

void customChar(byte index, const byte* pixels) {
  command(0x40 | (index << 3));

  for (int i = 0; i < 8; i++) {
    character(pixels[i]);
  }
}

// ==============================
// DESENHOS PERSONALIZADOS
// ==============================

// FLOR SAUDAVEL

const byte flowerLeft[8] = {
  0b10000,
  0b11100,
  0b01111,
  0b00000,
  0b11100,
  0b01111,
  0b00011,
  0b00001
};

const byte flowerRight[8] = {
  0b00011,
  0b01110,
  0b11100,
  0b10000,
  0b10000,
  0b10111,
  0b11110,
  0b10000
};

const byte potLeft[8] = {
  0b11111,
  0b01000,
  0b01010,
  0b01000,
  0b01010,
  0b01001,
  0b01000,
  0b00111
};

const byte potRight[8] = {
  0b11111,
  0b00010,
  0b01010,
  0b00010,
  0b01010,
  0b10010,
  0b00010,
  0b11100
};

const byte dryLeft[8] = {
  0b00000,
  0b00000,
  0b00110,
  0b01101,
  0b01001,
  0b00001,
  0b00011,
  0b00101
};

const byte dryRight[8] = {
  0b00000,
  0b01110,
  0b11010,
  0b10000,
  0b10000,
  0b11110,
  0b11010,
  0b10000
};

const byte dryPotLeft[8] = {
  0b11111,
  0b01000,
  0b01010,
  0b01000,
  0b01001,
  0b01010,
  0b01000,
  0b00111
};

const byte dryPotRight[8] = {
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
// INICIAR
// ==============================

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR, INPUT);

  Wire.begin();
  delay(100);

  // Verificar se o LCD responde
  Wire.beginTransmission(LCD);

  if (Wire.endTransmission() != 0) {
    Serial.println("LCD nao encontrado");
  } else {
    Serial.println("LCD encontrado");
  }

  // Inicializar LCD 16x2
  command(0x38);
  delay(5);
  command(0x38);
  delay(5);
  command(0x38);

  command(0x0C);
  command(0x01);
  delay(5);
  command(0x06);

  // Carregar desenhos na memoria
  customChar(0, flowerLeft);
  customChar(1, flowerRight);
  customChar(2, potLeft);
  customChar(3, potRight);
  customChar(6, dryPotLeft);
  customChar(7, dryPotRight);

  cursor(0, 0);
  text("PLANT MONITOR");

  cursor(0, 1);
  text("A iniciar...");

  delay(1500);

  command(0x01);
  delay(5);
}

// ==============================
// CICLO PRINCIPAL
// ==============================

void loop() {

  // Media de 10 leituras
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(SENSOR);
    delay(10);
  }

  int raw = total / 10;

  int humidity = constrain(
    map(raw, DRY, WET, 0, 100),
    0, 100
  );

  int days = 0;

  if (humidity > WATER) {
    days = (humidity - WATER + LOSS - 1) / LOSS;
  }

  // Mostrar dados no computador
  Serial.print("Sensor: ");
  Serial.print(raw);
  Serial.print(" | Humidade: ");
  Serial.print(humidity);
  Serial.println("%");

  // PRIMEIRA LINHA: FLOR

  cursor(0, 0);

if (humidity <= 30) {
    customChar(0, dryLeft);
    customChar(1, dryRight);
} else {
    customChar(0, flowerLeft);
    customChar(1, flowerRight);
}

cursor(0, 0);
character(0);
character(1);

cursor(0, 1);

if (humidity <= 30) {
    character(6);
    character(7);
} else {
    character(2);
    character(3);
}

  // SEGUNDA LINHA: VASO

cursor(0, 1);

if (humidity <= 30) {
    character(6);
    character(7);
} else {
    character(2);
    character(3);
}

  // PERCENTAGEM

  char line[17];

  cursor(3 , 0);

  snprintf(
    line, sizeof(line),
    "HUMIDADE:%3d%% ", humidity
  );

  text(line);

  character(' ');

  // PREVISAO DA REGA

  cursor(3, 1);

  if (humidity <= WATER) {
    text("REGAR HOJE    ");
  } else {

    snprintf(
      line, sizeof(line),
      "REGA:%2d DIAS     ", days
    );

    text(line);
  }

  delay(500);
}
