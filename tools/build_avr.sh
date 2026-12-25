#!/bin/bash
# Збирає UTFTUa_example.ino для Arduino Mega 2560. Потрібні пакети: gcc-avr avr-libc arduino-core-avr
R=$(cd "$(dirname "$0")/.." && pwd); C=${CORE:-/usr/share/arduino/hardware/arduino/avr}; O=$(mktemp -d)
F="-mmcu=atmega2560 -DF_CPU=16000000L -DARDUINO=10819 -DARDUINO_AVR_MEGA2560 -DARDUINO_ARCH_AVR -Os -ffunction-sections -fdata-sections -flto -I$C/cores/arduino -I$C/variants/mega -I$R/UTFT -I$R/UTFTUa"
set -e
for f in $C/cores/arduino/*.c; do avr-gcc $F -std=gnu11 -w -c "$f" -o "$O/$(basename $f).o"; done
# -Werror=comment: зворотна риска в кінці коментаря викинула б зі шрифту цілий символ
for f in $R/UTFT/*.c $R/UTFTUa/*.c; do avr-gcc $F -std=gnu11 -Werror=comment -c "$f" -o "$O/$(basename $f).o"; done
for f in $C/cores/arduino/*.S; do avr-gcc $F -x assembler-with-cpp -c "$f" -o "$O/$(basename $f).o"; done
for f in $C/cores/arduino/*.cpp; do avr-g++ $F -std=gnu++11 -fpermissive -fno-exceptions -fno-threadsafe-statics -w -c "$f" -o "$O/$(basename $f).o"; done
for f in $R/UTFT/*.cpp $R/UTFTUa/*.cpp; do avr-g++ $F -std=gnu++11 -fpermissive -fno-exceptions -fno-threadsafe-statics -Wall -c "$f" -o "$O/$(basename $f).o"; done
(echo '#include <Arduino.h>'; cat ${SK:-$R/UTFTUa_example.ino}) > $O/s.cpp
avr-g++ $F -std=gnu++11 -fpermissive -fno-exceptions -fno-threadsafe-statics -Wall -c $O/s.cpp -o $O/s.o
avr-gcc -mmcu=atmega2560 -Os -flto -fuse-linker-plugin -Wl,--gc-sections $O/*.o -lm -o $O/a.elf
avr-size $O/a.elf
