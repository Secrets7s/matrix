#!/bin/bash

qemu-system-aarch64 -cpu cortex-a53 -M virt -kernel ./build/matrix.bin -nographic
