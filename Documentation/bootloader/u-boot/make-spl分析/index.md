# 分析 makefile 编译 spl 的流程

相关变量

- **INPUTS-y**

  all 目标的依赖主要目标有 u-boot.bin， u-boot.sym ，System.map，spl/u-boot-spl.bin u-boot.img tpl/u-boot-tpl.bin u-boot.dtb u-boot-dtb.img u-boot.itb等

- **VENDOR**

  当前编译的品牌在 config.mk 中定义和初始，通过 CONFIG_SYS_VENDOR 进行设置

- BOARD

  当前编译的品牌在 config.mk 中定义和初始，通过 CONFIG_SYS_BOARD 进行设置

- CPU

  当前编译的品牌在 config.mk 中定义和初始，通过 CONFIG_SYS_CPU 进行设置

- SOC

  当前编译的品牌在 config.mk 中定义和初始，通过 CONFIG_SYS_SOC 进行设置

相关配置项

- CONFIG_SPL

  表示是否编译 CONFIG_SPL, 用于控制INPUTS-y

  ```
  
  INPUTS-$(CONFIG_SPL) += spl/u-boot-spl.bin
  
  ```

- CONFIG_SPL_OF_CONTROL
  
  表示是否使用 dtb

## Makefiel 中的依赖关系

![](./u-boot-spl依赖.drawio.svg)

上图表明 spl 相关的编译目标 spl/u-boot-spl 调用 scripts/makefile.spl 完成。


## scripts/makefile.spl

该脚本用于生成 spl,vpl,tpl 相关的内容


### **相关变量**

- **INPUTS-y**

  all 目标的依赖

- **SPL_BIN**

  用于指定编译类型

  由配置变量 CONFIG_VPL_BUILD，CONFIG_TPL_BUILD 指定。默认为spl

  值

  - u-boot-vpl
  - u-boot-tpl
  - u-boot-spl

-**SPL_NAME**

  配置类型信息，支持 spl,vpl,tpl

  值

  - vpl
  - tpl
  - spl


- **KBUILD_CPPFLAGS**

  作用

  1. 定义宏 **CONFIG_SPL_BUILD**
  2. 定义宏 **DCONFIG_TPL_BUILD** 如果当前为编译 tpl 
  3. 定义宏 **DCONFIG_VPL_BUILD** 如果当前为编译 vpl 

---
### **编译目标：**


#### $(obj)/$(SPL_BIN)

$(SPL_BIN) 可以是 u-boot-spl,u-boot-tpl ,u-boot-vpl 这个三个编译目标 

作用

1. 生成 $(SPL_BIN).map 的map文件
2. 根据 $(SPL_BIN) 使用连接器生成 u-boot-spl , u-boot-tpl , u-boot-vpl, 的其中一个
3. 