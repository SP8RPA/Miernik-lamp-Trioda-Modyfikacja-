set -eu
D="${AVR95:-/tmp/avr95/usr}"
export PATH=$D/bin:$PATH LD_LIBRARY_PATH=$D/lib/x86_64-linux-gnu
avr-nm build/95.elf | awk '$2~/^[BbDd]$/&&$3!~/[.]/{print "#define V_"$3" (0x"$1" - 0x800000)"}' >build/vars.h
gcc -DDRIVER=4426 -Ibuild -I$D/include/simavr -c tests/sim.c -o build/sim95.o
g++ -std=c++14 tests/panel.cpp build/sim95.o -L$LD_LIBRARY_PATH -lsimavr -o build/test95
for i in "$@"; do build/test95 build/95.elf "$i" >build/test95-$i.log; tail -1 build/test95-$i.log;done
