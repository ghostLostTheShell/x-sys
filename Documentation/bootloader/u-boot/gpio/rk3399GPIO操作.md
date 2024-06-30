#


## 端口复用切换

## 

例子

1. 设置RK3399 GPIO0的某个寄存器的值为输出高电平

GPIO0的地址为 0xff720000
方向寄存器的地址偏移地址为  ）0X0004
数据寄存器的地址偏移地址为  ）0X0000


操作的GPIO0的引脚为3


```c
uint32_t reg_gpio0_ddr = readl((void *)0xff720004); // 需要保留其它引脚的状态所有要把当前GPIO0的所有引脚状态读出来
uint32_t reg_gpio0_dr = readl((void *)0xff720000);

writel(reg_gpio0_ddr | (1 << 3), 0xff720004); //设置方向寄存器的值为1
writel(reg_gpio0_dr | (1 << 3), 0xff720000); //设置数据寄存器的值为1

```


##RK3399 GPIO地址

1. PWR-led 


  GPIO0 偏移位置为 第4位

2. act-led

  GPIO0 偏移位置为 第3位

3. rsv-led


  GPIO0 偏移位置为 第10位

## 


writel 定义在 #include <asm/io.h>


	uint32_t reg_gpio0_ddr = readl((void *)0xff720004); // 需要保留其它引脚的状态所有要把当前GPIO0的所有引脚状态读出来
	uint32_t reg_gpio0_dr = readl((void *)0xff720000);

	writel(reg_gpio0_ddr | (1 << 3), 0xff720004); //设置方向寄存器的值为1
	writel(reg_gpio0_dr | (1 << 3), 0xff720000); //设置数据寄存器的值为1