# [Nome do projeto]

> Um objeto interativo que mede a humidade do solo e comunica as necessidades de uma planta através de expressões visuais, ajudando o utilizador a perceber quando deve regá-la.

![Fotografia principal do protótipo](media/foto-principal.jpg)

**Dupla:** Carolina Aniceto · Matilde Puga\
**Turma:** TL\
**Design de Inovação · Exercício Final de Computação Física · ESELx 2026/27**

---

## a) Conceito / Motivação

O nosso projeto é um objeto interativo que mede a humidade do solo de uma planta e comunica o que ela precisa através de um ecrã.
A ideia nasceu de um problema comum: nem sempre é fácil perceber quando devemos regar uma planta. Tanto a falta como o excesso de água a podem prejudicar. O projeto destina-se a quem tem plantas em casa, mas tem pouca experiência em jardinagem ou dificuldade em manter uma rotina de rega.
Queremos que o objeto seja mais do que um medidor. Demos "personalidade" à planta: o ecrã mostra uma planta e um vaso com duas expressões diferentes, que representam o estado do solo.

**Humidade adequada:** a planta tem ar saudável e o vaso está feliz.
**Humidade baixa (no limite definido):** a planta está murcha e o vaso triste.

Desta forma, exploramos a dimensão emocional da interação entre o utilizador e a planta, através de uma associação das necessidades da planta a emoções, incentivando a criação de hábitos de cuidado. 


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

**Output**

O output principal é um ecrã LCD, que mostra:
- o desenho da planta e do vaso;
- a percentagem de humidade do solo;
- uma estimativa de dias até à próxima rega.

A planta muda automaticamente conforme os dados do sensor: feliz se a água for adequada, triste se a terra estiver seca. Cria-se assim um ciclo: o dispositivo comunica uma necessidade, o utilizador rega, o sensor deteta a mudança e o ecrã reage.


### Componentes

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO Q | 1 | Microcontrolador (MCU).Processa os dados do sensor e controla o ecrã. | — |
| Sensor de humidade do solo | 1 | Mede o nível de humidade da terra da planta. | Input |
| Ecrã LCD 16x2 (I2C) | 1 | Apresenta a percentagem de humidade, a representação gráfica da planta e do vaso e a estimativa de dias até à próxima rega. | Output |
| Cabos Grove | 2 | Estabelecem as ligações elétricas entre o Arduino, o sensor e o ecrã. | — |
| Cabo USB | 1 | Fornece alimentação ao Arduino e permite a ligação ao computador para programação e monitorização. | — |


## Esquema do circuito

O circuito tem três elementos: o Arduino que é o centro do sistema, o sensor e o ecrã LCD.
O sensor liga-se à entrada analógica A0, e precisa de alimentação e ligação à terra.

O ecrã LCD comunica por I2C, que usa duas linhas: SDA (dados) e SCL (sincronização). No código, o endereço I2C do ecrã é 0x3E, o que permite ao Arduino identificá-lo.

![Descrição da imagem](images/ligação.jpg)


| Pino do Arduino | Ligado a |
|-----------------|----------|
| A0 | Sensor de humidade do solo – sinal analógico |
| 5V / VCC | Alimentação do sensor e do LCD |
| GND | Ligação à terra do sensor e do LCD |
| SDA | LCD – transmissão de dados (I2C) |
| SCL | LCD – sincronização (I2C) |


## d) MCU + Algoritmo

### Como funciona

**Microcontrolador**

O Arduino é o "cérebro" do objeto: recolhe e interpreta os dados do sensor e controla o que aparece no ecrã.
O código foi escrito em C++ no Visual Studio Code, com duas bibliotecas: Arduino.h (funções básicas do Arduino) e Wire.h (comunicação I2C com o ecrã). Está organizado em secções: variáveis, comunicação com o ecrã, elementos gráficos, inicialização e execução contínua.

**Arranque - setup()**

Executa-se uma só vez, quando o Arduino é ligado ou reiniciado. Nesta fase:
- inicia a comunicação com o computador;
- configura o pino do sensor;
- estabelece a comunicação I2C e verifica se o ecrã responde (ajuda a detetar falhas nas ligações);
- configura o LCD e carrega os caracteres personalizados;
- mostra o nome do projeto durante alguns segundos.

**Ciclo principal - loop()**

Repete-se continuamente. Em cada ciclo:
- lê o sensor 10 vezes, com 10 ms entre leituras, e calcula a média. Isto reduz pequenas oscilações e torna o valor mais estável.
- converte a média em percentagem com a função map(), que relaciona os valores analógicos de calibração com uma escala de 0% a 100%. A função constrain() garante que o resultado não sai deste intervalo.
- decide o que mostrar:
- humidade ≤ 30%: planta seca, vaso triste e a mensagem «REGAR HOJE»;
- humidade > 30%: planta saudável, vaso feliz e estimativa de dias até à próxima rega;
- envia os valores ao Serial Monitor, para acompanhamento no computador;
- espera 500 ms e repete;
- calibração do sensor.


### Calibração

[Valores lidos no Serial Monitor e limiares escolhidos.]

| Situação | Valor lido |
|----------|-----------:|
| [ex.: luz ambiente] | [ ] |
| [ex.: sensor tapado] | [ ] |
| **Limiar escolhido** | **[ ]** |

### Código

O código está em [`src/main.cpp`](src/main.cpp) (projeto PlatformIO) e está comentado.

## e) Referências técnicas

[Outros projetos e soluções semelhantes, tutoriais e documentação usados. Para cada um: link + o que foi aproveitado.]

- **[Título do tutorial / projeto](https://link)** — [o que foi aproveitado: circuito, parte do código, biblioteca…]
- **[Título do tutorial / projeto](https://link)** — [o que foi aproveitado]

## Registo do protótipo

[Fotografias do protótipo e vídeo de demonstração (máx. 60 s).]

![Protótipo em uso](media/prototipo-01.jpg)

**Vídeo:** [link para YouTube / Vimeo, ou ficheiro em `media/`]

## Processo

[Dificuldades, iterações e decisões: o que não funcionou à primeira, o que mudou e porquê. Possível articulação com o projeto (com)FORMA.]

- **Iteração 1:** [ ]
- **Iteração 2:** [ ]

## Uso de IA

[Que ferramentas de IA foram usadas (ChatGPT, Claude, Copilot…) e para quê. Indicar que partes do código ou do texto foram geradas ou assistidas. Se não foi usada, escrever «Não foi usada IA».]

---

## Como reproduzir este projeto

1. Clonar o repositório e abri-lo no VSCode com a extensão **PlatformIO** (**PIO Home → Projects → Add Existing**).
2. Montar o circuito segundo o [esquema](#esquema-do-circuito).
3. Ligar o Arduino por USB e fazer **Upload**.
4. Abrir o **Serial Monitor** (9600 baud) para ver os valores lidos.

Guia completo: [Computação Física com Arduino](https://hacktoimprove.com/classes/Recursos/ComputacaoFisicaArduino/)
