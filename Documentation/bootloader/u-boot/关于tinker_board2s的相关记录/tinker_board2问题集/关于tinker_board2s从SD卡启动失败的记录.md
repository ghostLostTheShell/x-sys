# 

## 现象

串口输出
``` 
U-Boot TPL 2022.07-rc1-00162-gb28498efbb-dirty (Jul 03 2022 - 00:23:10)
sdram_init: LPDDR3 - 800MHz failed!
rk3399_dmc_init DRAM init failed -22
Missing DTB
```

## 问题

1. sdram_init 初始化失败 

    原因内存型号不匹配 tinker_board2s 是 LPDDR4的

2. rk3399_dmc_init 初始化失败
  
    和上面是同一个问题

3. Missing DTB
  
    不知道什么原因造成的再次烧录现象消失了
## 解决

  添加文件 `tinker_board_2s-u-boot.dtsi`
  ```dts
  ...
-  #include "rk3399-sdram-lpddr3-4GB-1600.dtsi"
+  #include "rk3399-sdram-lpddr4-100.dtsi"
  ...
  ```
