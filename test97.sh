#!/bin/bash
set -eu
mkdir -p build CYD/build
for t in nav97 views views28 rc96 memory96; do
 g++ -std=c++14 tests/$t.cpp -o build/$t
 build/$t
done
g++ -std=c++14 -DMINI tests/nav97.cpp -o build/nav28
build/nav28
(cd CYD && g++ -std=c++14 check_web.cpp -o build/test && build/test)
node tests/web96.js
gcc -std=gnu11 tests/protect97.c -o build/protect && build/protect
g++ -std=c++14 tests/check97b.cpp -o build/b && build/b
