VScode 远程调试

```
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "GDB-QEMU-VIRT",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceRoot}/board/qemu/virt/build/matrix.elf",
            "cwd": "${workspaceRoot}",
            "stopAtEntry": true,
            "linux": {
                "MIMode": "gdb",
                "miDebuggerPath": "aarch64-none-linux-gnu-gdb",
                "miDebuggerServerAddress": ":1234"
            }
        }
    ]
}
```