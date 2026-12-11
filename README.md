# [Nome do projeto]

> [Uma frase que descreve o objeto: «Um objeto que ___ quando ___, para ___.»]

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

### Componentes

| Componente | Quantidade | Função no projeto | Input / Output |
|------------|-----------:|-------------------|----------------|
| Arduino UNO | 1 | Microcontrolador (MCU) | — |
| Sensor de humidade do solo | 1 | Mede o nível de humidade da terra da planta. | Input |
| Ecrã LCD 16x2 (I2C) | 1 | Apresenta a percentagem de humidade, a representação gráfica da planta e do vaso e a estimativa de dias até à próxima rega. | Output |
| Cabos Grove | 2 | Estabelecem as ligações elétricas entre o Arduino, o sensor e o ecrã. | — |
| Cabo USB | 1 | Fornece alimentação ao Arduino e permite a ligação ao computador para programação e monitorização. | — |

### Ligação ao computador (se existir)

[Apagar esta secção se o projeto não usar o computador.]

| Sentido | O que circula pela porta série | Exemplo |
|---------|--------------------------------|---------|
| Computador → Arduino (input) | [ex.: tecla premida, volume do microfone, dados da webcam] | [o que provoca no objeto] |
| Arduino → Computador (output) | [ex.: valor do sensor enviado com `Serial.println()`] | [o que aparece no ecrã / projetor / som] |

- **Sketch p5.js:** [link para o repositório]
- **GitHub Pages:** [link para a página]

## Esquema do circuito

[Esquema desenhado (Tinkercad, Fritzing ou à mão) e/ou fotografia legível da montagem. Indicar os pinos usados.]

![Esquema do circuito](media/esquema.png)

| Pino do Arduino | Ligado a |
|-----------------|----------|
| [A0] | [sinal do LDR] |
| [13] | [LED] |
| 5V / GND | [alimentação] |

## d) MCU + Algoritmo

### Como funciona

[Explicar a lógica: o que acontece no `setup()` (uma vez) e a cada volta do `loop()`. Pode ser texto, fluxograma ou pseudocódigo.]

```text
SE [condição, ex.: valor do sensor < limiar]
ENTÃO [ação, ex.: liga o LED]
SENÃO [ação, ex.: desliga o LED]
```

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
