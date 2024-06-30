# AMBA(Advanced Microcontroller Bus Architecture)

AMBA（Advanced Microcontroller Bus Architecture） 总线是由ARM公司提出的一种开放性的片上总线标准，它独立于处理器和工艺技术，具有高速度低功耗等特点。其中AMBA包含了四种不同的总线标准，分别是：

- AHB: Advanced High-performance Bus，用于高性能、高时钟工作频率模块。
- ASB: Advanced System Bus，用于高性能系统模块。
- APB: Advanced Peripheral Bus，用于慢速外设模块。
- AXI

系统芯片中各个模块之间需要有接口来连接；
总线作为子系统之间共享的通信链路；

其优点：低成本，方便易用
缺点：容易有性能瓶颈

<p align="center">
  <img src="./AMBA_SYS.drawio.svg" alt="AMBA_SYS">
</p>