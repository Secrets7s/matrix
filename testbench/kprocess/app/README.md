该 kprocess app 用例是针对于 board/qemu/virt 开发板。执行 make 命令即可完成以下动作：

1. 使用 kprocess/link.lds 及 /board/qemu/virt/build/matrix.sym 链接生成 kapp.elf 程序；
2. 通过 elf2arr.py 程序将 kapp.elf 转化为 c 数组并保存到 output.h 文件中

清理 kprocess app 工程可以通过 make clean 命令完成。
