#!/bin/bash

echo "waiting for gdb connect"
qemu-system-aarch64 -cpu cortex-a53 -M virt,gic-version=3 -kernel ./build/matrix.bin -nographic -s -S
