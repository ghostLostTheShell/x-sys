- reset
  
  - arch/arm/cpu/armv8/start.S  
    
    - bl lowlevel_init -> arch/arm/cpu/armv8/lowlevel_init.S
      
      - (b _main) --> <arch/arm/lib/crt0.S> 
        
        [！ CONFIG_DEBUG_UART && CONFIG_IS_ENABLED(SERIAL)]
        -  debug_uart_init -> drivers/serial/ns16550.c

            - board_debug_uart_init -> arch/arm/mach-rockchip/rk3399/rk3399
  
              ```
                //端口复用
              	rk_clrsetreg(&grf->gpio4c_iomux,
		              GRF_GPIO4C3_SEL_MASK,
		              GRF_UART2DGBC_SIN << GRF_GPIO4C3_SEL_SHIFT);
	              
                rk_clrsetreg(&grf->gpio4c_iomux,
		              GRF_GPIO4C4_SEL_MASK,
		              GRF_UART2DBGC_SOUT << GRF_GPIO4C4_SEL_SHIFT);
	              /* Set channel C as UART2 input */
	              
                rk_clrsetreg(&grf->soc_con7,
		              GRF_UART_DBG_SEL_MASK,
		              GRF_UART_DBG_SEL_C << GRF_UART_DBG_SEL_SHIFT);
              
              ```

            - 


        - (bl board_init_f) --> arch/arm/mach-rockchip/spl.c board_init_f
          
          - common/spl/spl.c

            board_init_r

## 遇到的错误


1. arch/arm/mach-rockchip/spl-boot-order.c 中  spl_node_to_boot_device 调用 uclass_get_device_by_of_offset 出错 无响应问题分析

  uclass_get_device_by_of_offset(UCLASS_MMC, node, &parent);

  函数的作用是根据 


找到的原因是

1. alloc_priv 
    
    #调用calloc时crash了
    priv = calloc(1, size);


1. 推断是不是


## board_init_f 





