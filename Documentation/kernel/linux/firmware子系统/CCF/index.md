# CCF(Common Clock Framework)

Linux内核提供了良好的CCF(Common Clock Framework)，框架的两端一个是provider，一个是consumer。

provider指的是提供时钟模块，包括晶振、PLL、Mux、Divider、Gate等，consumer指的是使用这些时钟的模块。

- 晶振
  
  用于产生clock的Oscillator（有源振荡器，也称作谐振荡器）或者Crystal（无源振荡器，也称晶振）

- PLL
  
  用于倍频的PLL（锁相环，Phase Locked Loop

- divide

  用于分频

- Mux

  用于多路选择

- Gate

  用于clock enable控制的与门


## provider

provider包含基本硬件元素：Oscillator/Crystal-提供时钟晶振、PLL-倍频、Mux-多路选择、Divider-分频器、Gate-控制开关，还有Fixed-Divider-固定分频器。


## consumer