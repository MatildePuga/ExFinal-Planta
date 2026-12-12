# Plant Monitor

> Um monitor de humidade do solo que acompanha o estado de uma planta e indica quando precisa de ser regada, ajudando a simplificar os cuidados diários.

![Descrição da imagem](images/prototipo.jpg)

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

O sensor envia um sinal analógico para a entrada A0 da Grove Base Shield, que está encaixada sobre o Arduino UNO Q. O microcontrolador interpreta esse valor e converte-o numa percentagem de humidade.

**Outputs**

O output principal é um ecrã LCD, que mostra:
- o desenho da planta e do vaso;
- a percentagem de humidade do solo;
- uma estimativa de dias até à próxima rega.

### Componentes utilizados

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO Q | 1 | Microcontrolador (MCU).Processa os dados do sensor e controla o ecrã. | — |
| Grove Base Shield | 1 | Placa de expansão encaixada sobre o Arduino UNO Q, que disponibiliza os conectores Grove para ligar o sensor e o ecrã. | — |
| Sensor de humidade do solo | 1 | Mede o nível de humidade da terra da planta. | Input |
| Ecrã LCD 16x2 (I2C) | 1 | Apresenta a percentagem de humidade, a representação gráfica da planta e do vaso e a estimativa de dias até à próxima rega. | Output |
| Cabos Grove | 2 | Estabelecem as ligações entre o sensor, o ecrã e a Grove Base Shield. | — |
| Cabo USB | 1 | Fornece alimentação ao Arduino e permite a ligação ao computador para programação e monitorização. | — |



### Esquema do circuito

O sensor de humidade e o LCD são ligados à Grove Base Shield, que está encaixada sobre o Arduino UNO Q. O sensor utiliza a entrada analógica A0, enquanto o ecrã utiliza a ligação I2C.

| Componente | Ligação ao Arduino | Função |
|---|---|---|
| Sensor | VCC | Alimentação elétrica |
| Sensor | GND | Ligação à terra |
| Sensor | A0 | Sinal analógico |
| LCD | VCC | Alimentação elétrica |
| LCD | GND | Ligação à terra |
| LCD | SDA | Transmissão de dados |
| LCD | SCL | Sincronização |

A Grove Base Shield permite estabelecer estas ligações através dos conectores Grove, sem necessidade de ligar diretamente os cabos aos pinos do Arduino UNO Q. O LCD utiliza o endereço I2C `0x3E`, definido no código.

![Descrição da imagem](images/ligação.jpg)

## d) MCU + Algoritmo

### Microcontrolador

O Arduino é o "cérebro" do objeto: recolhe e interpreta os dados do sensor e controla o que aparece no ecrã. A Grove Base Shield encontra-se encaixada sobre o Arduino UNO Q e funciona como interface de ligação entre o microcontrolador, o sensor de humidade e o ecrã LCD.

O código foi escrito em C++ no Visual Studio Code, com duas bibliotecas: Arduino.h (funções básicas do Arduino) e Wire.h (comunicação I2C com o ecrã). Está organizado em secções: variáveis, comunicação com o ecrã, elementos gráficos, inicialização e execução contínua.

### Arranque - setup()

Executa-se uma só vez, quando o Arduino é ligado ou reiniciado. Nesta fase:
- inicia a comunicação com o computador;
- configura o pino do sensor;
- estabelece a comunicação I2C e verifica se o ecrã responde (ajuda a detetar falhas nas ligações);
- configura o LCD e carrega os caracteres personalizados;
- mostra o nome do projeto durante alguns segundos.

### Ciclo principal - loop()

Repete-se continuamente. Em cada ciclo:
- lê o sensor 10 vezes, com 10 ms entre leituras, e calcula a média. Isto reduz pequenas oscilações e torna o valor mais estável.
- converte a média em percentagem com a função map(), que relaciona os valores analógicos de calibração com uma escala de 0% a 100%. A função constrain() garante que o resultado não sai deste intervalo.
- decide o que mostrar:
- humidade ≤ 30%: planta seca, vaso triste e a mensagem «REGAR HOJE»;
- humidade > 30%: planta saudável, vaso feliz e estimativa de dias até à próxima rega;
- envia os valores ao Serial Monitor, para acompanhamento no computador;
- espera 500 ms e repete;
- calibração do sensor.

O fluxograma seguinte sintetiza a sequência de funcionamento do programa, desde a leitura do sensor até à atualização da informação apresentada no ecrã LCD.

![Descrição da imagem](images/fluxograma.png)

O sensor não devolve uma percentagem, por isso definimos valores de referência para interpretar as leituras:

| Variável | Valor | Função |
|----------|-------|---------------------------|
| DRY | 50 | Referência de solo seco |
| WET | 650 | Referência de solo húmido |
| WATER | 30% | Indica rega |
| LOSS | 5 | Perda diária estimada de humidade |


### Estimativa da próxima rega

Para além de apresentar a percentagem de humidade do solo, o dispositivo estima quantos dias faltam até à próxima rega. Esta funcionalidade pretende ajudar o utilizador a organizar os cuidados com a planta.

O cálculo tem como referência o limite de rega definido nos 30% **(WATER = 30)** e considera uma diminuição fixa de 5 pontos percentuais de humidade por dia **(LOSS = 5)**.

A fórmula utilizada no código é:

*days = (humidity - WATER + LOSS - 1) / LOSS;*

Esta operação permite calcular quantos dias faltam para a humidade atingir o limite de 30%, arredondando o resultado para o número inteiro seguinte.

Exemplo: com uma humidade atual de 60%, o cálculo é (60 - 30 + 5 - 1) / 5, resultando numa estimativa de 6 dias até à próxima rega.


| Humidade atual | Estado apresentado | Estimativa |
|---:|---|---:|
| 0% | Planta murcha | Regar hoje |
| 25% | Planta murcha | Regar hoje |
| 30% | Planta murcha | Regar hoje |
| 50% | Planta saudável | 4 dias |
| 75% | Planta saudável | 9 dias |
| 100% | Planta saudável | 14 dias |


O limite de 30% e os valores de calibração podem ser ajustados de acordo com o comportamento do sensor, o tipo de solo e as necessidades da planta.

É importante referir que esta previsão é simplificada. O programa assume uma perda constante de 5 pontos percentuais por dia, não acompanhando a evolução real da humidade ao longo do tempo. Na realidade, a velocidade a que o solo seca depende de fatores como a temperatura, a exposição solar, a espécie da planta e o tipo de terra. Como o dispositivo não mede estas condições, os dias apresentados devem ser entendidos como uma estimativa e não como uma previsão exata da próxima rega.


### Interface gráfica

O ecrã LCD tem 16 colunas e 2 linhas. Cada carácter é uma grelha de 5 píxeis de largura por 8 de altura.
Para criar desenhos personalizados, definimos cada carácter com valores binários: cada linha do desenho tem cinco algarismos, em que 1 é um píxel ligado e 0 é um píxel desligado.

Como cada carácter é pequeno, dividimos a planta e o vaso em quatro: dois caracteres na primeira linha e dois na segunda, que juntos formam uma imagem maior.

Criámos duas versões da planta e do vaso, uma para cada estado de humidade. O programa escolhe os caracteres certos através de estruturas condicionais (if), de acordo com os valores do sensor.

Assim, a informação física recolhida no solo é ligada diretamente à sua representação visual, usando as limitações técnicas do ecrã como parte da linguagem gráfica do projeto.


### Código

O código completo encontra-se disponível no ficheiro `src/main.cpp` deste repositório.

## e) Referências técnicas

**upir: OLEDs are Everywhere**
Vídeo do Youtube sobre como usar pequenos ecrãs com Arduino e exemplo parecido ao projeto. 
**O que aproveitámos:** ajudou-nos a perceber o que era possível fazer com ecrãs pequenos, nomeadamente desenhar imagens pixel a pixel, o que serviu de inspiração para a planta e o vaso.

Link: https://www.youtube.com/watch?v=yhJNsQIChqI

**Projeto Wokwi (upir)**
Simulador online onde se pode montar e testar circuitos de Arduino sem material físico.
**O que aproveitámos:** não usámos o código diretamente, mas serviu-nos para explorar o que seria possível fazer e para ver como funcionariam os materiais antes de os termos connosco.

Link: https://wokwi.com/projects/384807026722470913

## Registo do protótipo

Durante o desenvolvimento, fomos construindo e testando o circuito, a programação e a interface visual, procurando garantir que os diferentes elementos funcionavam em conjunto.

![Protótipo inicial](https://github.com/MatildePuga/ExFinal-Planta/raw/main/media/prototipo-01.jpg)

**[Adicionar fotografias do protótipo final]**

**[Adicionar vídeo de demonstração]**

**Nota sobre as imagens do circuito**

Ao longo do README são apresentadas imagens de diferentes momentos do desenvolvimento. Algumas fotografias correspondem ao circuito utilizado como referência para a explicação das ligações e do funcionamento do projeto. No entanto, as imagens mais recentes, incluindo as do protótipo final e o vídeo de demonstração, mostram uma montagem adaptada, uma vez que deixámos de ter acesso ao circuito inicial e tivemos de utilizar um LCD diferente. Por esse motivo, podem existir diferenças entre as ligações e os componentes visíveis nas fotografias.

## Processo

**Dificuldades**

Perceber algumas ligações. No início não era claro como ligar o sensor e o ecrã ao Arduino. Foi preciso perceber que fio ia para onde, o que cada ligação fazia, como VCC ser o fio que transmite energia e o que significa cada sigla. 

“Acender” os pixéis certos. O ecrã LCD só está preparado para texto, então tivemos de aprender a criar caracteres personalizados, definindo cada pixel como 0 e 1, sendo 0 apagado e 1 acesso. 

**Iterações**

Calibração: o sensor devolve valores analógicos, por isso testámos o sensor em condições diferentes para definir os valores do solo seco e húmido. 

Estabilização das leituras. Inicialmente os valores oscilavam muito, então, passámos a fazer dez leituras e a calcular a média. 

Interface. Começámos com uma ideia de desenho da planta e do vaso, mas ao longo do projeto sentimos a necessidade de a alterar, para que adequasse ao que tínhamos imaginado que seria um ser vivo com expressões. 


### Relação com o projeto (com)FORMA

O nosso projeto não tem uma articulação direta com o (com)FORMA. No entanto, a experiência de criar um objeto interativo, que combina sensores, ecrã e código, foi muito enriquecedora e despertou o nosso interesse por este tipo de projetos. 

## Utilização de Inteligência Artificial

Durante o desenvolvimento do trabalho recorremos ao uso da Inteligência Artificial “ChatGPT” no modelo Plus. Escolhemos utilizar esta IA porque tivemos acesso a este modelo mais avançado e achámos uma mais valia aproveitá-lo para auxiliar no decorrer do trabalho. 
Foi utilizada para correção de erros, explicação de algumas instâncias no código e na montagem do Arduino. 


## Como reproduzir o projeto

1. Clonar ou descarregar este repositório.
2. Abrir o projeto no Visual Studio Code, com o ambiente PlatformIO configurado.
3. Montar o circuito de acordo com o esquema apresentado.
4. Ligar o Arduino ao computador através do cabo USB.
5. Carregar o programa para a placa.
6. Abrir o Serial Monitor com uma velocidade de comunicação de **115200 baud**.
7. Colocar o sensor no solo e acompanhar a informação apresentada no LCD.

**Repositório:** https://github.com/MatildePuga/ExFinal-Planta
