#include "hardware/i2c.h"
#include "hardware/structs/watchdog.h"
#include "hardware/watchdog.h"
#include "pico/stdlib.h"
#include <stdio.h>

#define LED_OK 11
#define LED_TRAVA 12
#define LED_BOOT 13
#define BotaoA 5
#define I2C_PORT i2c0
#define SDA_PIN 0
#define SCL_PIN 1

#define SENSOR_ADDR 0x29

// Função de escrita com proteção de tempo (timeout)
bool vl53l0x_write_reg_safe(uint8_t reg, uint8_t value) {
  uint8_t data[] = {reg, value};
  // Timeout de 10ms para evitar travamento do barramento
  int result = i2c_write_timeout_per_char_us(I2C_PORT, SENSOR_ADDR, data, 2,
                                             false, 10000);
  return (result >= 0);
}

// Função de leitura com proteção de tempo
uint16_t vl53l0x_read_distance_safe() {
  uint8_t reg = 0x1E;
  uint8_t data[2];

  // Inicia medição - se falhar, retorna erro
  if (!vl53l0x_write_reg_safe(0x00, 0x01))
    return 8888;

  sleep_ms(50);

  // Tenta ler os registradores de distância com timeout
  if (i2c_write_timeout_per_char_us(I2C_PORT, SENSOR_ADDR, &reg, 1, true,
                                    10000) < 0)
    return 9999;
  if (i2c_read_timeout_per_char_us(I2C_PORT, SENSOR_ADDR, data, 2, false,
                                   10000) < 0)
    return 9999;

  return (uint16_t)((data[0] << 8) | data[1]);
}

void init_system() {
  stdio_init_all();

  gpio_init(LED_OK);
  gpio_set_dir(LED_OK, GPIO_OUT);
  gpio_init(LED_TRAVA);
  gpio_set_dir(LED_TRAVA, GPIO_OUT);
  gpio_init(LED_BOOT);
  gpio_set_dir(LED_BOOT, GPIO_OUT);

  gpio_init(BotaoA);
  gpio_set_dir(BotaoA, GPIO_IN);
  gpio_pull_up(BotaoA);

  i2c_init(I2C_PORT, 100 * 1000);
  gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
  gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
  gpio_pull_up(SDA_PIN);
  gpio_pull_up(SCL_PIN);
}

int main() {
  init_system();
  sleep_ms(2000);

  if (watchdog_caused_reboot()) {
    uint32_t reset_count = watchdog_hw->scratch[0];
    reset_count++;
    watchdog_hw->scratch[0] = reset_count;
    printf("\n[ALERTA] Sistema recuperado pelo Watchdog! Resets: %d\n",
           reset_count);
  } else {
    printf("\n[INFO] Inicializacao normal.\n");
    watchdog_hw->scratch[0] = 0;
  }

  for (int i = 0; i < 5; i++) {
    gpio_put(LED_BOOT, 1);
    sleep_ms(100);
    gpio_put(LED_BOOT, 0);
    sleep_ms(100);
  }

  // Mantido em 4000ms para garantir tempo de inicialização do sensor
  watchdog_enable(4000, 1);
  printf("Watchdog ativo. Iniciando monitoramento...\n");

  while (1) {
    if (!gpio_get(BotaoA)) {
      printf("[FALHA] Loop de travamento manual ativo...\n");
      while (!gpio_get(BotaoA)) {
        gpio_put(LED_TRAVA, 1);
        sleep_ms(100);
        gpio_put(LED_TRAVA, 0);
        sleep_ms(100);
      }
    }

    uint16_t dist = vl53l0x_read_distance_safe();

    if (dist > 8000) {
      printf("Erro de comunicacao I2C. Verifique fios e pull-ups.\n");
    } else {
      printf("Distancia: %d mm\n", dist);
    }

    gpio_put(LED_OK, 1);
    sleep_ms(100);
    gpio_put(LED_OK, 0);
    sleep_ms(100);

    watchdog_update();
  }
}
