# PomoCat 

### Temporizador Pomodoro com ESP32-S3 e conexão Bluetooth

O **pomoCat** é um projeto desenvolvido como Trabalho de Conclusão de Curso (TCC), com o objetivo de criar um temporizador baseado na técnica Pomodoro. O projeto combina programação, eletrônica e desenvolvimento Web em um dispositivo interativo.

## Sobre o projeto

O dispositivo utiliza um ESP32-S3 e um display touchscreen para apresentar uma interface gráfica na qual o usuário pode configurar os períodos de estudo e descanso.

Além disso, possui integração Bluetooth, permitindo enviar as configurações do temporizador para uma aplicação Web.

## Funcionalidades

- Configuração do tempo de estudo.
- Configuração dos períodos de pausa curta e longa.
- Definição da quantidade de repetições.
- Interface gráfica exibida no display.
- Comunicação Bluetooth entre o dispositivo e a aplicação Web.
- Recebimento e apresentação dos dados enviados pelo ESP32-S3 na página Web.

##  Tecnologias utilizadas

**Hardware e sistemas embarcados**
- ESP32-S3
- Display touchscreen JC3248W535C_I_Y
- Componentes eletrônicos

**Programação e interface**
- C++
- LVGL 9.3
- SquareLine Studio
- HTML
- JavaScript
- Web Bluetooth API

## Organização do projeto

O repositório contém os arquivos do firmware do ESP32-S3, os componentes da interface gráfica, a aplicação Web e documentos relacionados ao desenvolvimento e à otimização do projeto.

## Comunicação Bluetooth

A comunicação utiliza Bluetooth Low Energy (BLE), por meio de um serviço GATT. A aplicação Web utiliza a Web Bluetooth API para se conectar ao dispositivo e receber os dados configurados.

## Contexto acadêmico

Projeto desenvolvido como Trabalho de Conclusão de Curso do Técnico em Informática, no Instituto Federal de São Paulo (IFSP) – Campus Jacareí.

---

**Projeto acadêmico – 2026**
