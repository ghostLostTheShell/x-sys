## 

## 环境

uboot版本 v2022.04

## 现象

上电后仅仅输出

```sh
U-Boot TPL 2022.04-dirty (Jul 17 2022 - 19:33:07)
```

## 分析

1. 把日志等级开到9
    
    终端输出以下内容就卡住了
    
    ```
    Looking for clock-controller@ff760000
          - checking pmu-clock-controller@ff750000
          - checking clock-controller@ff760000
      - result for clock-controller@ff760000: clock-controller@ff760000 (ret=0)
      - result for clock-controller@ff760000: clock-controller@ff760000 (ret=0)
    ```

2. 


