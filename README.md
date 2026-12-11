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

![Representação gráfica da planta](https://github.com/MatildePuga/ExFinal-Planta/raw/main/images/pixelart.jpg)

## b) Referências

Durante o desenvolvimento do projeto, procurámos referências que nos ajudassem a compreender como representar informação através de uma interface reduzida e de elementos gráficos simples.

Uma das referências foi o universo dos **Tamagotchi**, particularmente a forma como comunicam o estado e as necessidades de um ser virtual através de pequenas representações gráficas e interações simples. Esta referência ajudou-nos a pensar na planta como um elemento visual com diferentes estados, em vez de apresentar apenas valores numéricos.

![Referência Tamagotchi](https://github.com/MatildePuga/ExFinal-Planta/raw/main/images/tamagotchi.jpg)

Também explorámos representações gráficas em *pixel art*, que serviram de inspiração para desenvolver os desenhos personalizados apresentados no LCD. Esta linguagem permitiu-nos trabalhar com as limitações do ecrã e criar uma representação visual reconhecível com poucos píxeis.

![Referência pixel art](https://github.com/MatildePuga/ExFinal-Planta/raw/main/images/pixelart.jpg)

Para compreender melhor a construção de desenhos através de píxeis, consultámos o vídeo *upir: OLEDs are Everywhere*, que explora a criação de imagens em pequenos ecrãs.

Outra ferramenta utilizada foi o simulador Wokwi, que nos permitiu explorar possíveis ligações entre componentes e compreender melhor o funcionamento do circuito antes de trabalhar com os componentes físicos.

## c) Inputs / Outputs

O projeto utiliza um sensor de humidade do solo como entrada e um ecrã LCD como principal saída de informação.

**Input**

- Sensor de humidade do solo: recolhe os valores analógicos correspondentes à humidade presente na terra.
- O sensor está ligado ao pino analógico A0 do Arduino.

**Outputs**

- Ecrã LCD 16x2: apresenta a percentagem de humidade, a representação gráfica da planta e do vaso e a indicação relativa à próxima rega.
- Serial Monitor: apresenta os valores recolhidos pelo sensor e a percentagem de humidade calculada, permitindo acompanhar as leituras durante os testes.

### Componentes utilizados

| Componente | Quantidade |
|---|---:|
| Arduino UNO Q | 1 |
| Sensor de humidade do solo | 1 |
| LCD 16x2 com comunicação I2C | 1 |
| Cabos Grove | 2 |
| Cabo USB | 1 |

### Esquema do circuito

![Esquema do circuito](https://github.com/MatildePuga/ExFinal-Planta/raw/main/media/esquema.png)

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

![Fotografia das ligações físicas](https://github.com/MatildePuga/ExFinal-Planta/raw/main/images/liga%C3%A7%C3%A3o.jpg)

## d) MCU + Algoritmo

O projeto foi desenvolvido em C++, utilizando o ambiente Visual Studio Code e as bibliotecas `Arduino.h` e `Wire.h`.

O Arduino funciona como unidade de controlo do sistema: recebe os valores do sensor, interpreta-os, calcula a percentagem de humidade e atualiza a informação apresentada no LCD.

### Como funciona

**1. Inicialização**

Quando o dispositivo é ligado, o programa inicia a comunicação série e a comunicação I2C. De seguida, verifica se o LCD responde ao endereço definido, inicializa o ecrã e carrega os caracteres gráficos personalizados na sua memória. Durante este processo, apresenta a mensagem «PLANT MONITOR» e «A iniciar...».

**2. Leitura do sensor**

O programa realiza dez leituras consecutivas do sensor, com um intervalo de 10 milissegundos entre cada uma. Calcula depois a média dessas leituras, procurando reduzir as variações entre valores consecutivos.

**3. Conversão dos valores**

A leitura analógica é convertida numa percentagem de humidade entre 0% e 100%, utilizando os valores de referência definidos no código:

- `DRY = 50`: referência para o solo seco.
- `WET = 650`: referência para o solo húmido.

Os valores são limitados ao intervalo entre 0 e 100%.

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