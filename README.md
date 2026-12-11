# Plant Monitor

> Um monitor de humidade do solo que acompanha o estado de uma planta e indica quando precisa de ser regada, ajudando a simplificar os cuidados diários.

![Fotografia principal do projeto](https://github.com/MatildePuga/ExFinal-Planta/raw/main/media/foto-principal.jpg)

**Carolina Aniceto · Matilde Puga**  
Turma TL  
Design de Inovação · Exercício Final de Computação Física · ESELx 2026/27

---

## a) Conceito / Motivação

O *Plant Monitor* é um dispositivo interativo que permite acompanhar a humidade do solo de uma planta, apresentando essa informação de forma simples e visual.

O projeto parte da dificuldade que algumas pessoas sentem em perceber quando devem regar as suas plantas, sobretudo quando não têm experiência em jardinagem ou ainda não desenvolveram uma rotina de cuidados. Através de um sensor de humidade, o dispositivo recolhe informação do solo e comunica o seu estado através de um ecrã LCD.

Procurámos tornar a leitura dos dados mais intuitiva, recorrendo a uma representação gráfica de uma planta e de um vaso, com duas expressões diferentes. Quando a humidade está acima do limite definido, a planta apresenta-se saudável e o dispositivo estima quantos dias faltam até à próxima rega. Quando a humidade é igual ou inferior a 30%, a planta aparece murcha e surge a indicação «REGAR HOJE».

Desta forma, o projeto procura transformar uma leitura técnica numa comunicação mais acessível e próxima do utilizador.


## b) Referências

**Tamagotchi (Bandai, 1996):** cria uma relação emocional entre o utilizador e uma personagem digital que depende dos seus cuidados. Daqui retirámos a ideia de dar emoções a uma representação digital, para que o utilizador sinta responsabilidade pelas necessidades de outro ser.

![Descrição da imagem](images/tamagotchi.jpg)

**Lua (Mu Design):** um vaso inteligente que usa expressões faciais para comunicar as necessidades da planta, transformando dados de sensores em imagens fáceis de interpretar. Aproxima-se do nosso projeto pelo uso da personificação como forma de comunicação.

![Descrição da imagem](images/lua.jpg)

**Pixel art:** estilo gráfico que usa pequenos píxeis, normalmente com poucas cores, para representar personagens, objetos e emoções. Permite-nos tirar partido das limitações do ecrã LCD e criar uma identidade visual simples, reconhecível e criativa.

![Descrição da imagem](images/pixelart.jpg)


## c) Inputs / Outputs

**Input**

O input principal é um sensor de humidade do solo, inserido na terra. A interação é desencadeada pela alteração da humidade, seja pela rega feita pelo utilizador, seja pela secagem natural da terra.

O sensor envia um sinal analógico ao Arduino (pino A0), que o converte numa percentagem de humidade. Não são usados periféricos do computador (teclado, rato, webcam, microfone...).

**Outputs**

O output principal é um ecrã LCD, que mostra:
- o desenho da planta e do vaso;
- a percentagem de humidade do solo;
- uma estimativa de dias até à próxima rega.

### Componentes utilizados

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO Q | 1 | Microcontrolador (MCU).Processa os dados do sensor e controla o ecrã. | — |
| Sensor de humidade do solo | 1 | Mede o nível de humidade da terra da planta. | Input |
| Ecrã LCD 16x2 (I2C) | 1 | Apresenta a percentagem de humidade, a representação gráfica da planta e do vaso e a estimativa de dias até à próxima rega. | Output |
| Cabos Grove | 2 | Estabelecem as ligações elétricas entre o Arduino, o sensor e o ecrã. | — |
| Cabo USB | 1 | Fornece alimentação ao Arduino e permite a ligação ao computador para programação e monitorização. | — |


### Esquema do circuito

O sensor de humidade e o LCD são ligados ao Arduino. O sensor comunica através de uma entrada analógica, enquanto o ecrã utiliza o protocolo I2C.

| Componente | Ligação ao Arduino | Função |
|---|---|---|
| Sensor | A0 | Leitura analógica da humidade |
| Sensor | VCC | Alimentação |
| Sensor | GND | Terra |
| LCD | SDA | Comunicação de dados I2C |
| LCD | SCL | Sinal de relógio I2C |
| LCD | VCC | Alimentação |
| LCD | GND | Terra |

O LCD utiliza o endereço I2C `0x3E`, definido no código.

![Descrição da imagem](images/ligação.jpg)

## d) MCU + Algoritmo

O projeto foi desenvolvido em C++, utilizando o ambiente Visual Studio Code e as bibliotecas `Arduino.h` e `Wire.h`.

O Arduino funciona como unidade de controlo do sistema: recebe os valores do sensor, interpreta-os, calcula a percentagem de humidade e atualiza a informação apresentada no LCD.

### Como funciona

Microcontrolador
O Arduino é o "cérebro" do objeto: recolhe e interpreta os dados do sensor e controla o que aparece no ecrã.
O código foi escrito em C++ no Visual Studio Code, com duas bibliotecas: Arduino.h (funções básicas do Arduino) e Wire.h (comunicação I2C com o ecrã). Está organizado em secções: variáveis, comunicação com o ecrã, elementos gráficos, inicialização e execução contínua.
Arranque - setup()
Executa-se uma só vez, quando o Arduino é ligado ou reiniciado. Nesta fase:
inicia a comunicação com o computador;
configura o pino do sensor;
estabelece a comunicação I2C e verifica se o ecrã responde (ajuda a detetar falhas nas ligações);
configura o LCD e carrega os caracteres personalizados;
mostra o nome do projeto durante alguns segundos.

Ciclo principal - loop()
Repete-se continuamente. Em cada ciclo:
lê o sensor 10 vezes, com 10 ms entre leituras, e calcula a média. Isto reduz pequenas oscilações e torna o valor mais estável.
converte a média em percentagem com a função map(), que relaciona os valores analógicos de calibração com uma escala de 0% a 100%. A função constrain() garante que o resultado não sai deste intervalo.
decide o que mostrar:
humidade ≤ 30%: planta seca, vaso triste e a mensagem «REGAR HOJE»;
humidade > 30%: planta saudável, vaso feliz e estimativa de dias até à próxima rega;
envia os valores ao Serial Monitor, para acompanhamento no computador;
espera 500 ms e repete;
calibração do sensor.

O sensor não devolve uma percentagem, por isso definimos valores de referência para interpretar as leituras:

| Variável | Valor | Função |
|------------|-----------:|-------------------|----------------|
| DRY | 50 | Referência de solo seco |
| WET | 650 | Referência de solo húmido |
| WATER | 30% | Indica rega |
| LOSS | 5 | Perda diária estimada de humidade |

Variável	Valor	Função
DRY	50	Valor analógico de referência para o solo seco.
WET	650	Valor analógico de referência para o solo húmido.
WATER	30	Percentagem de humidade abaixo da qual é indicada a necessidade de rega.
LOSS	5	Redução estimada de 5 pontos percentuais de humidade por dia.

Exemplos teóricos, calculados com base nos parâmetros do código:

Valor analógico                     Humidade calculada                 Informação apresentada
50                                                                     0%                                                                      Regar hoje
200                                                                 25%                                                                     Regar hoje
230                                                                 30%                                                                     Regar hoje
350                                                                 50%                                                            Rega em 4 dias
500                                                                 75%                                                            Rega em 9 dias
650                                                                100%                                                        Rega em 14 dias

O limiar de 30% e os valores de calibração podem ser ajustados conforme o comportamento do sensor, o tipo de solo e as necessidades de cada espécie de planta.


**4. Interpretação do estado da planta**

O programa utiliza 30% como limite para determinar quando a planta necessita de ser regada.

- Humidade igual ou inferior a 30%: apresenta a planta murcha e a mensagem «REGAR HOJE».
- Humidade superior a 30%: apresenta a planta saudável e calcula uma estimativa dos dias até à próxima rega.

**5. Apresentação da informação**

O LCD apresenta a representação gráfica da planta e do vaso, a percentagem de humidade e a indicação relativa à rega. Em simultâneo, os valores do sensor e a percentagem calculada são enviados para o Serial Monitor.

Este ciclo repete-se a cada 500 milissegundos.

### Algoritmo simplificado

```text
INICIAR

Configurar o sensor
Iniciar comunicação I2C e série
Verificar ligação ao LCD
Inicializar o ecrã
Carregar caracteres personalizados

REPETIR:

    Ler o sensor 10 vezes
    Calcular a média das leituras

    Converter o valor numa percentagem
    Limitar a percentagem entre 0 e 100

    SE humidade <= 30%:
        Apresentar planta murcha
        Apresentar "REGAR HOJE"

    SENÃO:
        Apresentar planta saudável
        Estimar dias até à próxima rega
        Apresentar a estimativa

    Enviar valores para o Serial Monitor
    Esperar 500 milissegundos

FIM DO CICLO
```

### Caracteres personalizados

Uma das partes do desenvolvimento consistiu na criação de desenhos próprios para o LCD. Como o ecrã tem uma resolução limitada, recorremos a caracteres personalizados, definidos através de matrizes de oito linhas de dados binários.

Cada carácter corresponde a uma grelha de 5 × 8 píxeis. Para construir as representações gráficas da planta e do vaso, combinámos dois caracteres na horizontal, distribuídos pelas duas linhas do ecrã.

Foram criadas duas versões da representação: uma correspondente ao estado saudável e outra ao estado seco. Desta forma, a alteração da humidade também se traduz numa mudança visual.

### Calibração e estimativa da rega

Durante a programação, definimos valores de referência para converter as leituras analógicas do sensor numa percentagem de humidade. Estes valores foram ajustados através de testes com diferentes condições do solo.

O limite de rega foi definido nos 30%. Para estimar os dias até à próxima rega, o programa considera uma diminuição fixa de 5 pontos percentuais de humidade por dia (`LOSS = 5`).

O cálculo utilizado é:

```cpp
days = (humidity - WATER + LOSS - 1) / LOSS;
```

Esta operação permite estimar o número de dias necessários para a humidade atingir o limite de 30%, arredondando o resultado para cima.

**Exemplos de funcionamento:**

| Humidade atual | Estado apresentado | Estimativa |
|---:|---|---:|
| 0% | Planta murcha | Regar hoje |
| 25% | Planta murcha | Regar hoje |
| 30% | Planta murcha | Regar hoje |
| 50% | Planta saudável | 4 dias |
| 75% | Planta saudável | 9 dias |
| 100% | Planta saudável | 14 dias |

É importante referir que esta previsão é uma estimativa simplificada, baseada numa perda constante de 5 pontos percentuais por dia. Não corresponde a uma medição da evolução real da humidade ao longo dos dias, uma vez que essa variação depende de fatores como a planta, o tipo de solo e as condições ambientais.

### Código

O código completo encontra-se disponível no ficheiro `src/main.cpp` deste repositório.

## e) Referências técnicas

- [upir: OLEDs are Everywhere](https://www.youtube.com/watch?v=yhJNsQIChqI) — referência para explorar a criação de imagens através de píxeis em pequenos ecrãs.
- [Wokwi – Simulação do circuito](https://wokwi.com/projects/384807026722470913) — utilizado para explorar ligações e testar possíveis configurações antes da montagem física.

## Registo do protótipo

Durante o desenvolvimento, fomos construindo e testando o circuito, a programação e a interface visual, procurando garantir que os diferentes elementos funcionavam em conjunto.

![Protótipo inicial](https://github.com/MatildePuga/ExFinal-Planta/raw/main/media/prototipo-01.jpg)

**[Adicionar fotografias do protótipo final]**

**[Adicionar vídeo de demonstração]**

## Processo e experimentação

Ao longo do desenvolvimento, uma das primeiras dificuldades foi compreender as ligações entre os diferentes componentes, nomeadamente a distinção entre alimentação, terra e comunicação de dados. A exploração do simulador Wokwi ajudou-nos a antecipar algumas destas ligações antes de passarmos à montagem física.

Outra dificuldade foi trabalhar com as limitações do LCD e perceber como construir representações gráficas reconhecíveis através de caracteres personalizados. Foi necessário experimentar diferentes combinações de píxeis até conseguirmos representar a planta e o vaso nos dois estados.

Também realizámos vários testes com o sensor para perceber o comportamento das leituras e ajustar os valores de referência utilizados na conversão da humidade. A utilização da média de dez leituras foi uma opção para tornar os valores apresentados menos sujeitos a oscilações.

Ao nível da interface, procurámos encontrar uma forma de apresentar os dados sem tornar a leitura demasiado técnica. A representação visual da planta permitiu associar a informação numérica a um estado mais facilmente compreensível.

### Relação com o projeto (com)FORMA

Embora este exercício não tenha uma relação direta com o projeto (com)FORMA, permitiu explorar uma área diferente do design e experimentar a integração entre objetos físicos, programação e interação.

O desenvolvimento do *Plant Monitor* contribuiu para compreender melhor como a tecnologia pode ser utilizada para criar objetos que respondem ao ambiente e comunicam informação ao utilizador. Foi também uma oportunidade para explorar uma abordagem mais interativa ao design, que poderá ser útil em projetos futuros.

## Utilização de Inteligência Artificial

Durante o desenvolvimento do projeto, recorremos ao ChatGPT como ferramenta de apoio à compreensão e resolução de problemas técnicos. Foi utilizado para ajudar a interpretar instruções de programação, compreender erros e esclarecer dúvidas relacionadas com o funcionamento do Arduino e as ligações entre os componentes.

A ferramenta funcionou como apoio ao processo de aprendizagem e experimentação, sendo as decisões e os testes realizados no contexto do desenvolvimento do projeto.

## Como reproduzir o projeto

1. Clonar ou descarregar este repositório.
2. Abrir o projeto no Visual Studio Code, com o ambiente PlatformIO configurado.
3. Montar o circuito de acordo com o esquema apresentado.
4. Ligar o Arduino ao computador através do cabo USB.
5. Carregar o programa para a placa.
6. Abrir o Serial Monitor com uma velocidade de comunicação de **115200 baud**.
7. Colocar o sensor no solo e acompanhar a informação apresentada no LCD.

**Repositório:** https://github.com/MatildePuga/ExFinal-Planta

**[Adicionar ligação ao guia de instalação, se existir]**