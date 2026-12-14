# pomoCat — Temporizador Pomodoro com ESP32

Projeto de conclusão de curso (TCC) que consiste em um temporizador Pomodoro desenvolvido com **ESP32-S3**, display touchscreen e uma aplicação web. O dispositivo permite configurar os períodos de estudo e pausa, acompanhar os ciclos e enviar as configurações para a aplicação web por Bluetooth Low Energy (BLE).

## Funcionalidades

- Interface gráfica com telas de início, configuração, cronômetro, pausas e conclusão.
- Configuração do tempo de estudo, pausa curta, pausa longa e quantidade de repetições.
- Controle do cronômetro: iniciar, pausar, continuar e reiniciar.
- Comunicação Bluetooth Low Energy entre o ESP32-S3 e a aplicação web.
- Exibição, no navegador, dos parâmetros recebidos do dispositivo.

## Tecnologias utilizadas

- C/C++ com Arduino
- ESP32-S3
- LVGL 9.3.0
- GFX Library for Arduino
- Driver JC3248W535 para display e touchscreen
- HTML e JavaScript
- Web Bluetooth API

## Estrutura do repositório

```text
pomocat-tcc/
├── firmware/
│   ├── PomoCat/                 # Código do ESP32 e interface gráfica
│   ├── libraries/
│   │   └── JC3248W535_Driver/   # Driver específico do display
│   └── partitions.csv           # Particionamento opcional para flash de 16 MB
├── web/
│   ├── index.html               # Página de conexão Bluetooth
│   └── app.js                   # Comunicação Web Bluetooth
├── docs/
│   ├── otimizacao-firmware.md
│   └── testes-e-limitacoes.md
└── README.md
```

## Hardware

- Placa com módulo ESP32-S3.
- Display touchscreen JC3248W535C_I_Y (controlador AXS15231B).
- Display configurado em orientação horizontal, resolução lógica de 480 × 320.
- Componentes e conexões integrados ao módulo/display utilizado no projeto.

> **Observação:** a configuração de pinos e a inicialização do display estão implementadas no driver incluído em `firmware/libraries/JC3248W535_Driver/`.

## Dependências

Instale no Arduino IDE:

1. **ESP32 by Espressif Systems** — pacote de placas para ESP32-S3.
2. **LVGL 9.3.0**.
3. **GFX Library for Arduino 1.6.9**.
4. O driver **JC3248W535_Driver**, incluído neste repositório.

Para disponibilizar o driver ao Arduino IDE, copie a pasta `firmware/libraries/JC3248W535_Driver` para a pasta `libraries` da sua instalação do Arduino, ou instale-a conforme o procedimento de bibliotecas locais do Arduino IDE.

O projeto utiliza as bibliotecas BLE fornecidas pelo pacote de placas ESP32.

## Como carregar o firmware

1. Instale as dependências listadas acima.
2. Abra `firmware/PomoCat/TelaPomoCat.ino` no Arduino IDE.
3. Selecione a placa ESP32-S3 compatível com o seu módulo.
4. Confira as opções de memória/flash da placa antes de compilar.
5. Compile e, se tudo estiver correto, carregue o firmware no dispositivo.

### Sobre o arquivo de partições

O arquivo `firmware/partitions.csv` reserva uma partição de aplicativo de 7 MB e uma área FATFS. Ele é uma configuração opcional para placas com **flash física de 16 MB**. Só selecione um esquema de partições personalizado compatível com esse arquivo depois de confirmar a capacidade de flash da sua placa. Não use essa configuração em placas com outra capacidade.

## Como executar a aplicação web

A comunicação utiliza a Web Bluetooth API. Em geral, use Chrome ou Edge em computador.

1. Abra um terminal dentro da pasta `web`.
2. Execute:

   ```bash
   python -m http.server 8000
   ```

3. Abra `http://localhost:8000` no navegador.
4. No dispositivo, entre na tela Bluetooth e ative o anúncio BLE.
5. Na página, clique em **Conectar ao PomoCat** e selecione o dispositivo.
6. A página exibirá os tempos de estudo, pausas e número de repetições recebidos.

A Web Bluetooth exige um contexto seguro, como `localhost` ou HTTPS, e um navegador compatível. A disponibilidade também pode variar conforme o sistema operacional e o dispositivo.

## Formato dos dados Bluetooth

A aplicação web lê uma característica BLE que fornece um objeto JSON com os seguintes campos:

```json
{
  "studyMinutes": 25,
  "shortBreakMinutes": 5,
  "longBreakMinutes": 15,
  "repetitions": 4
}
```

Os valores acima são apenas um exemplo do formato transmitido.

## Testes e limitações

A documentação em `docs/testes-e-limitacoes.md` descreve as verificações realizadas e o que ainda depende de compilação e teste no hardware físico. Não considere a presença dos arquivos como garantia de que o projeto foi compilado ou testado em qualquer configuração de placa.

## Autoria e contexto

Projeto desenvolvido como Trabalho de Conclusão de Curso (TCC) no curso Técnico em Informática.

---

Este repositório organiza os arquivos do projeto para consulta e apresentação. Consulte os avisos de licença das bibliotecas e dos recursos de terceiros antes de redistribuí-los ou modificá-los.
