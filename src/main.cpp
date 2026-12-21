#include <Arduino.h> 
#include <Wire.h>     // comunicação I2C (usada pelo ecrã)

const int SENSOR = A0;  // pino analógico onde está o sensor de humidade
const int DRY = 50;     // leitura do sensor que conta como 0% (seco)
const int WET = 650;    // leitura do sensor que conta como 100% (molhado)
const int WATER = 30;   // com esta percentagem ou menos, é preciso regar
const int LOSS = 5;     // estimativa de pontos de humidade perdidos por dia

const byte LCD = 0x3E;  // endereço I2C do ecrã

// Envia um comando ao ecrã 
void command(byte value) {
  Wire.beginTransmission(LCD);
  Wire.write(0x80);  // byte de controlo, "o que vem a seguir é um comando"
  Wire.write(value);
  Wire.endTransmission();
  delayMicroseconds(60);  // dá tempo ao ecrã para o executar
}

// Envia um caractere ou píxeis se for um desenho
void character(byte value) {
  Wire.beginTransmission(LCD);
  Wire.write(0x40);  // byte de controlo, "o que vem a seguir são dados"
  Wire.write(value);
  Wire.endTransmission();
}

// Coloca o cursor na coluna e linha indicadas
void cursor(byte col, byte row) {
  command(0x80 | (col + row * 0x40));
}

// Escreve um texto até ao fim da string
void text(const char* value) {
  while (*value) {
    character(*value++);
  }
}

// Guarda o desenho numa das 8 posições do ecrã
void customChar(byte index, const byte* pixels) {
  command(0x40 | (index << 3));  

  for (int i = 0; i < 8; i++) {
    character(pixels[i]);  // envia as 8 linhas do desenho
  }
}

// Cada número é uma linha de 5 píxeis: 1 = aceso, 0 = apagado.
// A flor e o vaso ocupam, cada um, dois caracteres lado a lado.

// FLOR SAUDAVEL

// metade esquerda da flor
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

// metade direita da flor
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

// metade esquerda do vaso 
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

// metade direita do vaso 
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

// FLOR SECA

// metade esquerda da flor seca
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

// metade direita da flor seca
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

// metade esquerda do vaso 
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

// metade direita do vaso 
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

// Corre uma única vez, quando a placa liga
void setup() {
  Serial.begin(115200);  // comunicação com o computador
  pinMode(SENSOR, INPUT);

  Wire.begin();  // inicia o I2C
  delay(100);    // espera que o ecrã arranque

  // Verifica se o LCD responde
  Wire.beginTransmission(LCD);

  if (Wire.endTransmission() != 0) {
    Serial.println("LCD nao encontrado");
  } else {
    Serial.println("LCD encontrado");
  }

  // Inicializar LCD 
  command(0x38);  
  delay(5);
  command(0x38);
  delay(5);
  command(0x38);

  command(0x0C);  // liga o ecrã, sem cursor visível
  command(0x01);  // limpa o ecrã
  delay(5);
  command(0x06);  // o cursor avança para a direita ao escrever

  // Carregar desenhos na memória
  // as posições são substituídas no loop conforme o estado da flor
  customChar(0, flowerLeft);
  customChar(1, flowerRight);
  customChar(2, potLeft);
  customChar(3, potRight);
  customChar(6, dryPotLeft);
  customChar(7, dryPotRight);

  // Mensagem de arranque
  cursor(0, 0);
  text("BLOOMIE");

  cursor(0, 1);
  text("A iniciar...");

  delay(1500);

  command(0x01);  // limpa a mensagem
  delay(5);
}

// Repete-se continuamente
void loop() {

  // Media de 10 leituras
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(SENSOR);
    delay(10);
  }

  int raw = total / 10;

  // Converte a leitura em percentagem, limitada entre 0 e 100
  int humidity = constrain(
    map(raw, DRY, WET, 0, 100),
    0, 100
  );

  int days = 0;  // dias que faltam para regar

  if (humidity > WATER) {
    // divide a margem acima do limite pela perda diária, arredondando para cima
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

// escolhe o desenho da flor (seca ou saudável)
if (humidity <= 30) {
    customChar(0, dryLeft);
    customChar(1, dryRight);
} else {
    customChar(0, flowerLeft);
    customChar(1, flowerRight);
}

// volta a posicionar o cursor e desenha a flor
cursor(0, 0);
character(0);
character(1);

cursor(0, 1);

// desenha o vaso por baixo da flor
if (humidity <= 30) {
    character(6);
    character(7);
} else {
    character(2);
    character(3);
}

  // SEGUNDA LINHA: VASO
  // (este bloco repete o anterior e pode ser apagado)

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
    text("REGAR HOJE    ");  // os espaços apagam o resto do texto anterior
  } else {

    snprintf(
      line, sizeof(line),
      "REGA:%2d DIAS     ", days
    );

    text(line);
  }

  delay(500);  
}