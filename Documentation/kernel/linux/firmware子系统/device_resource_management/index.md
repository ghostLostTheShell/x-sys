#

Linux设备模型借助device resource management（设备资源管理）可以帮助我们自动释放申请多种资源

## 设备资源

一个设备能工作，需要依赖很多的外部条件，如供电、时钟等等，这些外部条件称作设备资源（device resouce）。

对于现代计算机的体系结构，可能的资源包括：
- power，供电。
- clock，时钟。
- memory，内存，在kernel中一般使用kzalloc分配。
- GPIO，用户和CPU交换简单控制、状态等信息。
- IRQ，触发中断。
- DMA，无CPU参与情况下进行数据传输。
- 虚拟地址空间，一般使用ioremap、request_region等分配。

而在Linux kernel的眼中，“资源”的定义更为广义，比如PWM、RTC、Reset，都可以抽象为资源，供driver使用。

## **device resource management** 相关的代码

- drivers/base/devres.c

  核心代码