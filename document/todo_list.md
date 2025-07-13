# 待办事项

## 功能新增

- [x] 将 menuconfig 移植到系统中去；
- [ ] 编写 RAMFS 文件系统，并给系统添加文件下同框架；
- [ ] 增加内核 DEBUG 功能，串口初始化前也需要有 Log ，此时打印信息可以放到指定的内存中；
- [x] 规划 ITC 具体内容，以 SPIN-LOCK 作为基础实现其他锁机制；
- [x] 系统中断处理函数需要添加注册机制，允许回调第三方代码（例如 terminal 可以注入回调到指定串口中断）；
- [ ] 增加系统全局 tick 时间，使用 64 位计数器，这样就可以做性能分析功能；

## 细节优化

- [ ] 将 utils/ansi.h 改命为 ecam48.h，因为 ansi escap ctrl code 是 ecam48 的一个子集；
- [ ] 解决 Makefile 不能根据文档修改情况编译的问题，目前是只要编译过了，就算修改源文件再进行 make 也不会编译工程，必须 make clean 一下；
- [ ] BSP 工程问题，是否改成像 Linux 那样先选择开发板，然后再进行编译，这是有好处的（在 Testcase 时有过想法，现在给忘记了，不知道具体的好处）；
- [x] 内核软件定时器的命名容易让人迷惑，建议修改为 lanch->start、start->continue，增加 restart 函数（原来的挺好）；
- [x] 把中断线程调度函数放到 mx_interrupt_leave 中去，中断中其他调用线程调度是只是设置一个 need_interrupt_schdule 的标记，这样可以解决在中断中多次调用调度函数的问题（比如内核线程定时器）；
- [ ] 程序里面该加 const 的地方要加 const ，例如 mx_terminal_runnm 就是一个典型的例子，还有各种字符串处理函数；
- [ ] 动态创建、静态创建、静态构建（现 register）的 API 名称统一；
- [x] 中断数组由对象数组改为指针数组，否则占用内存过高；
- [ ] 错误的使用本地中断来保证原子性，需要改用原子操作；
- [ ] Shell 的线程优先级需要可以在 Kconfig 中配置而不是写死；
- [ ] kprocess 模块的 kapp 程序支持将 .symbol 节去除以减少 kapp 体积，诸如 `__kdata_start` 这些必要的符号放置到 `.kapp.label` 节中；
- [ ] 在进行 Meta 编程时，很难获得板级的信息，即无法使用 arch.h
  - 方案 1：在使用到 arch.h 的地方利用 `MX_ARCH_ARM_ARMV8` 手动补充上 arch.h 的文件路径，但这无疑增加了项目维护成本
  - 方案 2：在 arch/ 下增加 kcofnig 文件以将 arch.h 文件中的信息生成到 mxsetup.h 文件中，但是这样 kconfig 的路径就成为问题，形成了 “死锁”

## 未解决问题

- main 函数的栈空间结束后如何回收？其他线程退出后，栈如何回收？

