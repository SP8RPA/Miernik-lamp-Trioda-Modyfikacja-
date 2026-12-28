#!/bin/bash
set -eu
mkdir -p build
avr-gcc -mmcu=atmega32 -DF_CPU=16000000UL -DDRIVER=4426 -std=gnu11 -O2 -Wall -Wextra -Wno-missing-braces -funsigned-char -fwrapv AVR/main.c -o build/96.elf
avr-size build/96.elf
avr-objcopy --set-start 0 -j .text -j .data -O ihex build/96.elf RC9_6_M32_TC4426.hex
