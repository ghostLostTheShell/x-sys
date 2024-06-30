#


- **board_init_f** [arch/arm/mach-rockchip/tpl.c:53:0]
  
  ```c
  # 打印标识
  # 通过控制 CONFIG_TPL_BANNER_PRINT 是否打印
	printascii("\nU-Boot TPL " PLAIN_VERSION " (" U_BOOT_DATE " - " \
				U_BOOT_TIME ")\n");
  ```

