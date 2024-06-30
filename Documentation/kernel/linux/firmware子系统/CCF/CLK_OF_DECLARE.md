# CLK_OF_DECLARE 

## CLK_OF_DECLARE y与 of_clk_init

of_clk_init 调用关系

```
start_kernel(void) : init/maic.c
-  time_init():
  - of_clk_init(NULL)
```