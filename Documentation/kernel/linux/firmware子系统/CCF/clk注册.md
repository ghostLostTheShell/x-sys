# clk注册

## 相关的注册函数

- ***<del>clk_register</del>*** 
    
    新版本请使用 clk_hw_register 

- ***clk_hw_register***


- ***of_clk_hw_register***


- ***devm_clk_hw_register***



## __clk_register 解析

```c 
static struct clk *
__clk_register(struct device *dev, struct device_node *np, struct clk_hw *hw)

```
作用
1. 创建 clk_core

2. 将 hw->init 的内容填充到 clk_core ，并将 hw->init 设置为空。 

3. 创建 clk, 初始化。 并赋予 hw->clk



