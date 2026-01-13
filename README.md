# Watchdog Timer com Sensor VL53L0X no Raspberry Pi Pico

Projeto de monitoramento de sistema embarcado utilizando Watchdog Timer e sensor de distância VL53L0X no Raspberry Pi Pico. O sistema detecta travamentos e se recupera automaticamente.

## 📋 Descrição

Este projeto implementa um sistema de monitoramento robusto que utiliza o Watchdog Timer do RP2040 para detectar e recuperar automaticamente de travamentos do sistema. Inclui um sensor de distância VL53L0X via I2C com proteção contra travamento de barramento.

### Características

- ⏱️ Watchdog Timer para recuperação automática de falhas
- 📏 Sensor de distância VL53L0X (ToF - Time of Flight)
- 🔒 Proteção contra travamento de barramento I2C (timeouts)
- 💾 Contador persistente de resets em memória scratch
- 🚨 3 LEDs indicadores de estado do sistema
- 🔘 Botão para simulação de travamento manual
- 📊 Monitoramento via porta serial USB

## 🛠️ Hardware Necessário

- Raspberry Pi Pico / Pico W
- Sensor VL53L0X (I2C)
- 3 LEDs (verde, vermelho, azul)
- 1 Push button
- 3 Resistores de 220Ω (para LEDs)
- 2 Resistores de 4.7kΩ (pull-up I2C, se necessário)
- Cabo USB para programação
- Protoboard e jumpers

### Pinagem

| Componente | Pino GPIO | Função |
|------------|-----------|--------|
| LED OK (Verde) | GPIO 11 | Sistema funcionando normalmente |
| LED TRAVA (Vermelho) | GPIO 12 | Sistema em travamento simulado |
| LED BOOT (Azul) | GPIO 13 | Indicador de inicialização |
| Botão A | GPIO 5 | Simulação de travamento |
| VL53L0X SDA | GPIO 0 | I2C Data |
| VL53L0X SCL | GPIO 1 | I2C Clock |
| VL53L0X VCC | 3.3V | Alimentação |
| VL53L0X GND | GND | Terra |

### Diagrama de Ligação

```
Raspberry Pi Pico          VL53L0X
    GPIO 0 (SDA) -------- SDA
    GPIO 1 (SCL) -------- SCL
    3.3V ----------------- VCC
    GND ------------------ GND

    GPIO 11 ----------[220Ω]---> LED Verde ---> GND
    GPIO 12 ----------[220Ω]---> LED Vermelho -> GND
    GPIO 13 ----------[220Ω]---> LED Azul ----> GND
    
    GPIO 5 ------------> Botão --> GND
```

## 📦 Estrutura do Projeto

```
.
├── CMakeLists.txt    # Configuração do CMake
├── main.c            # Código principal
└── README.md         # Este arquivo
```

## 🚀 Como Compilar e Executar

### Pré-requisitos

- Raspberry Pi Pico SDK instalado
- CMake 3.13+
- GCC ARM Embedded Toolchain
- Visual Studio Code com extensão Raspberry Pi Pico (opcional)

### Compilação

1. Clone o repositório:
```bash
git clone <seu-repositório>
cd <diretório-do-projeto>
```

2. Configure o ambiente do Pico SDK:
```bash
export PICO_SDK_PATH=/caminho/para/pico-sdk
```

3. Compile o projeto:
```bash
mkdir build
cd build
cmake ..
make
```

4. O arquivo `Embarcatech_WatchDogTimer.uf2` será gerado na pasta `build/`

### Upload para o Pico

1. Conecte o Raspberry Pi Pico ao computador mantendo o botão BOOTSEL pressionado
2. Copie o arquivo `.uf2` para o drive que aparecer
3. O Pico reiniciará automaticamente e executará o programa

## 📊 Funcionamento

### Estados do Sistema

#### 1. **Inicialização Normal** (LED Azul piscando 5x)
```
[INFO] Inicializacao normal.
Watchdog ativo. Iniciando monitoramento...
```

#### 2. **Operação Normal** (LED Verde piscando)
```
Distancia: 245 mm
Distancia: 250 mm
Distancia: 248 mm
```

#### 3. **Travamento Simulado** (LED Vermelho piscando)
```
[FALHA] Loop de travamento manual ativo...
```
- Pressione e segure o Botão A
- Sistema entra em loop infinito
- Watchdog detecta falha após 4 segundos
- Sistema reinicia automaticamente

#### 4. **Recuperação Automática** (LED Azul piscando)
```
[ALERTA] Sistema recuperado pelo Watchdog! Resets: 1
Watchdog ativo. Iniciando monitoramento...
```

### Indicadores LED

| LED | Cor | Estado | Significado |
|-----|-----|--------|-------------|
| LED_BOOT | Azul | Pisca 5x na inicialização | Sistema iniciando |
| LED_OK | Verde | Pisca continuamente | Sistema operando normalmente |
| LED_TRAVA | Vermelho | Pisca quando botão pressionado | Travamento simulado ativo |

### Erros I2C

| Código | Significado |
|--------|-------------|
| 8888 | Falha ao iniciar medição no sensor |
| 9999 | Timeout na comunicação I2C |
| > 8000 | Erro de comunicação - verificar conexões |

## 🔧 Configurações

### Ajustar Tempo do Watchdog

No arquivo `main.c`:
```c
watchdog_enable(4000, 1);  // 4000ms = 4 segundos
```

**⚠️ Nota**: O tempo deve ser maior que o ciclo de leitura do sensor (aproximadamente 200ms).

### Modificar Timeout I2C

```c
// Timeout padrão: 10ms (10000 microssegundos)
i2c_write_timeout_per_char_us(I2C_PORT, SENSOR_ADDR, data, 2, false, 10000);
```

### Alterar Endereço I2C do Sensor

```c
#define SENSOR_ADDR 0x29  // Endereço padrão do VL53L0X
```

## 📈 Monitoramento Serial

Para visualizar os logs em tempo real:

### Linux/Mac
```bash
screen /dev/ttyACM0 115200
# ou
minicom -D /dev/ttyACM0 -b 115200
```

### Windows
Use PuTTY, Tera Term ou Arduino IDE Serial Monitor
- Porta: COMx (verificar no Gerenciador de Dispositivos)
- Baud rate: 115200

### Saída Esperada

```
[INFO] Inicializacao normal.
Watchdog ativo. Iniciando monitoramento...
Distancia: 245 mm
Distancia: 248 mm
Distancia: 250 mm
```

### Após Travamento

```
[ALERTA] Sistema recuperado pelo Watchdog! Resets: 1
Watchdog ativo. Iniciando monitoramento...
Distancia: 245 mm
```

## 🧪 Testes e Validação

### Teste 1: Operação Normal
1. Ligue o sistema
2. Observe o LED verde piscando
3. Verifique leituras de distância no serial monitor

### Teste 2: Simulação de Travamento
1. Pressione e segure o Botão A
2. LED vermelho começará a piscar
3. Após 4 segundos, sistema reiniciará automaticamente
4. LED azul piscará 5 vezes
5. Contador de resets será incrementado

### Teste 3: Sensor Desconectado
1. Desconecte o sensor VL53L0X
2. Sistema exibirá mensagens de erro I2C
3. Watchdog continuará ativo
4. Sistema não travará (proteção por timeout)

## 🐛 Troubleshooting

### Sensor não responde (erro 8888/9999)
**Soluções:**
- Verifique as conexões SDA/SCL
- Confirme alimentação de 3.3V no sensor
- Adicione resistores pull-up de 4.7kΩ se necessário
- Verifique endereço I2C com scanner

### Watchdog reinicia muito rápido
**Soluções:**
- Aumente o tempo do watchdog: `watchdog_enable(8000, 1);`
- Reduza delays no loop principal
- Verifique se `watchdog_update()` é chamado regularmente

### LEDs não acendem
**Soluções:**
- Verifique conexão dos resistores (220Ω)
- Confirme polaridade dos LEDs (perna longa = positivo)
- Teste pinos com multímetro

### Sistema não detecta botão
**Soluções:**
- Verifique se pull-up está habilitado: `gpio_pull_up(BotaoA)`
- Teste com `gpio_get(BotaoA)` e monitor serial
- Confirme conexão do botão ao GND

## 💡 Funcionalidades Avançadas

### Contador de Resets Persistente

O sistema utiliza a memória scratch do watchdog para manter um contador de resets:

```c
// Leitura do contador
uint32_t reset_count = watchdog_hw->scratch[0];

// Incremento
reset_count++;
watchdog_hw->scratch[0] = reset_count;
```

**Nota**: O contador é resetado apenas em power-off completo.

### Proteção contra Travamento I2C

Todas as operações I2C utilizam timeouts para evitar travamento infinito:

```c
i2c_write_timeout_per_char_us(..., 10000);  // 10ms timeout
i2c_read_timeout_per_char_us(..., 10000);   // 10ms timeout
```

## 📚 Conceitos Implementados

- ⏱️ **Watchdog Timer**: Temporizador de hardware que reinicia o sistema automaticamente
- 🔒 **Timeout I2C**: Proteção contra travamento de barramento
- 💾 **Memória Scratch**: Armazenamento persistente entre resets
- 🔄 **Recovery Automático**: Sistema se recupera sozinho de falhas
- 📊 **Debouncing**: Tratamento adequado de botões
- 🛡️ **Defensive Programming**: Código robusto com múltiplas proteções

## 👥 Autores

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/EderRenato">
        <img src="https://github.com/EderRenato.png" width="100px;" alt="Eder Renato"/><br>
        <sub><b>Eder Renato</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/Beroradin">
        <img src="https://github.com/Beroradin.png" width="100px;" alt="Matheus Pereira"/><br>
        <sub><b>Matheus Pereira</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/Brunis1108">
        <img src="https://github.com/Brunis1108.png" width="100px;" alt="Bruna Alves"/><br>
        <sub><b>Bruna Alves</b></sub>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/marifariasz">
        <img src="https://github.com/marifariasz.png" width="100px;" alt="Mariana Silva"/><br>
        <sub><b>Mariana Silva</b></sub>
      </a>
    </td>
  </tr>
</table>

## 📄 Licença

Este projeto é disponibilizado para fins educacionais.

## 🙏 Agradecimentos

- Raspberry Pi Foundation
- STMicroelectronics (VL53L0X)
- Comunidade Embarcatech

## 📚 Referências

- [Raspberry Pi Pico SDK - Watchdog](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html#hardware_watchdog)
- [VL53L0X Datasheet](https://www.st.com/resource/en/datasheet/vl53l0x.pdf)
- [I2C Protocol Specification](https://www.nxp.com/docs/en/user-guide/UM10204.pdf)
- [Watchdog Timers in Embedded Systems](https://interrupt.memfault.com/blog/firmware-watchdog-best-practices)

---

**⚠️ Importante**: Este é um projeto educacional. Para aplicações críticas de segurança, implemente redundâncias adicionais e testes extensivos.
