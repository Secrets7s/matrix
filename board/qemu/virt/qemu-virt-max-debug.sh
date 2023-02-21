#!/bin/bash

echo "waiting for gdb connect"
# 为了生成可运行在 max 上的代码，编译选项需要更改为（-march=armv8.1-a+nofp+nosimd）
qemu-system-aarch64 -cpu max -M virt,gic-version=3 -kernel ./build/matrix.bin -nographic -s -S
