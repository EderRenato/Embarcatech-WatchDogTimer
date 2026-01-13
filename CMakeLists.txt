cmake_minimum_required(VERSION 3.13)

# Definições de Placa e Plataforma
set(PICO_BOARD pico2_w CACHE STRING "Board type")
set(PICO_PLATFORM rp2350 CACHE STRING "Platform type")

include(pico_sdk_import.cmake)

project(Embarcatech WatchDogTimer C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(Embarcatech WatchDogTimer main.c)

# Configuração de Saída USB/UART
pico_enable_stdio_usb(Embarcatech WatchDogTimer 1)
pico_enable_stdio_uart(Embarcatech WatchDogTimer 0)

target_link_libraries(Embarcatech WatchDogTimer pico_stdlib)

# Gera arquivos .uf2, .hex, etc.
pico_add_extra_outputs(Embarcatech WatchDogTimer)
