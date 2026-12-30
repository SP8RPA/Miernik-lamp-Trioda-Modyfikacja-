#!/bin/bash
set -eu
mkdir -p build output
avr-gcc -mmcu=atmega32 -DF_CPU=16000000UL -DDRIVER=4426 -std=gnu11 -O2 -Wall -Wextra -Wno-missing-braces -funsigned-char -fwrapv AVR/main.c -o build/97.elf
avr-size build/97.elf
avr-objcopy --set-start 0 -j .text -j .data -O ihex build/97.elf output/RC9_7_ATmega32.hex
