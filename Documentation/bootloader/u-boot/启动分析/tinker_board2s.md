# tinker_board2s

配置：
[sco] RK3399 

## RK3399 启动

RK3399 supports to boot from internal bootrom, which supports remap function by software 
programming. Remap is controlled by SGRF_PMU_CON0[15]. When remap is set to 0, the 
0xFFFF0000 address is mapped to bootrom. When remap is set to 1, the 0xFFFF0000 address 
is mapped to INTMEM0.


## 追踪 tpl/u-boot-tpl.dtb 的生成

makefile 生成 tpl/u-boot-tpl.dtb 为

```makefile path:scripts/Makefile.spl[339:0]
$(obj)/$(SPL_BIN).dtb: $(obj)/dts/dt-$(SPL_NAME).dtb FORCE
  $(call if_changed,copy)
```

查看生成命令
`.u-boot-tpl.dtb.cmd`
```txt
cmd_tpl/u-boot-tpl.dtb := cp tpl/dts/dt-tpl.dtb tpl/u-boot-tpl.dtb
```
可以看到 u-boot-tpl.dtb 是 从tpl/dts/dt-tpl.dtb 复制过来的


