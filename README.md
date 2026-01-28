<<<<<<< HEAD
# GPIO Control – TS-7970 (i.MX6)

Este projeto fornece uma **estrutura organizada, modular e funcional** para controlo de **GPIO** na placa **TS-7970 (i.MX6 Solo/Quad)**, incluindo:

- 📚 **Biblioteca de acesso a GPIO**
- 🛠 **Ferramenta de linha de comando `gpioctl`**
- 🔧 **Exemplos práticos** (LED, botão, PWM – em progresso)
- 🐧 **Compatibilidade com Linux Embedded e QNX Neutrino 6.6**
- 🏭 Estrutura pronta para **sistemas embarcados e automação industrial**

---

## 📦 Estrutura do Projeto

```text
.
├── include/
│   ├── gpio.h
│   └── board.h
│
├── src/
│   ├── gpio.c
│   ├── gpio_linux.c
│   ├── gpio_qnx.c
│   └── utils.c
│
├── tools/
│   └── gpioctl.c
│
├── examples/
│   ├── led/
│   ├── button/
│   └── pwm/
│
├── Makefile
├── README.md
└── LICENSE
```

---

## 🎯 Funcionalidades

### ✔ Implementado

- Inicialização de GPIO por **memória mapeada**
- Leitura e escrita de **pinos digitais**
- Ferramenta **`gpioctl`** para controlo via terminal
- Exemplo de **LED (vermelho funcional)**
- Exemplos base compatíveis com a **documentação oficial da EmbeddedTS**

### ⚠ Em progresso

- **PWM**  
  Estrutura pronta, dependente de configuração de **timer / clock do SoC**
- Exemplo completo de **botão**  
  Código presente, **ainda não testado em hardware**

---

## 🧰 Requisitos

### Hardware

- Placa **TS-7970 (i.MX6 Solo ou Quad)**
- LED + resistor
- Botão (opcional)
- Cartão SD **ou** boot via rede

### Software

- Linux Embedded **ou** QNX Neutrino 6.6
- Toolchain ARM  
  (ex: `arm-linux-gnueabihf-`)
- `make`
- (QNX) BSP da TS-7970 e utilitário `tshwctl`

---

## ⚙️ Compilação

### Linux

```bash
make
```

Ou especificando a toolchain:

```bash
make CROSS_COMPILE=arm-linux-gnueabihf-
```

### QNX Neutrino

```bash
make TARGET=qnx
```

---

## ▶️ Utilização – gpioctl

### Ligar um GPIO
```bash
./gpioctl set 23 1
```

### Desligar um GPIO
```bash
./gpioctl set 23 0
```

### Ler estado de um GPIO
```bash
./gpioctl get 23
```

📌 O **mapeamento dos GPIOs** segue a **documentação oficial da TS-7970 (EmbeddedTS)**.

---

## 🔌 Exemplos

### LED
```bash
cd examples/led
make
./led
```

### Botão
```bash
cd examples/button
make
./button
```

### PWM
```text
⚠ Exemplo presente, mas dependente de configuração adicional
  de clock/timer do SoC.
```

---

## 📄 Licença

Este projeto é distribuído sob a licença especificada no ficheiro **LICENSE**.

---

## 📌 Notas Finais

Este projeto foi desenvolvido com foco em:
- **clareza**
- **portabilidade**
- **uso real em sistemas embarcados**

Contribuições, testes adicionais e melhorias são bem-vindos.
=======
# tsgpioZ
GPIO control library and tools for TS-7970 (i.MX6)
>>>>>>> 686d54b9abb4937d02162d4bec07f48d46cef210
