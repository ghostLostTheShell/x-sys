# 

## **dts定义#**

```dts
xxx:xxx@addr {
  pinctrl-names = "default", "sleep"; //使用pinctrl-names来表示设备的状态(state),这里有2个，分别为默认状态和休眠状态。
	pinctrl-0 = <&uart2c_xfer>; //第0个状态对应于"default"状态，对应的引脚在pinctrl-0里面定义。
  pinctrl-1 = <&uart2c_xfer>; //第1个状态对应于"sleep"状态，对应的引脚在pinctrl-1里面定义。
}
```

default 对应 pinctrl-0， pinctrl-1对应 sleep。由其
