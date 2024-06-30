# *记录PLL的初始化*

## **大概流程**

start_kernel -> time_init -> of_clk_init

---
## **of_clk_init** 
函数 `of_clk_init` 的作用是搜索设备树中定义的时钟提供者(provider)并初始化它。

函数定义格式:
```
void __init of_clk_init(const struct of_device_id *matches)
```
参数：
- matches

---
### ***__clk_of_table的作用***

时钟的驱动在时钟设备发现时不进行初始化，由 of_clk_init 获取 __clk_of_table 执行初始化

__clk_of_table的定义

```c
extern struct of_device_id __clk_of_table
```

__clk_of_table 由时钟模块通过宏`CLK_OF_DECLARE`定义在__clk_of_table段中由`drivers/clk.c`引用.

例如clk-rk33pp.c中的

```c
CLK_OF_DECLARE(rk3399_cru_pmu, "rockchip,rk3399-pmucru", rk3399_pmu_clk_init);

CLK_OF_DECLARE(rk3399_cru, "rockchip,rk3399-cru", rk3399_clk_init);
```



我们来看看他在函数 of_clk_init 中的作用

```
	if (!matches)
		matches = &__clk_of_table;
```

这里我们可以看出如果参数 matches 为空 就引用 __clk_of_table

### 生成 clk_provider

通过 `for_each_matching_node_and_match` 遍历 `matches` 中的 of_device_id获取匹配的 device_node 与当前 of_device_id 并分别保存到 np, match中。

```c
	for_each_matching_node_and_match(np, matches, &match) {
		struct clock_provider *parent;

    //判断np是否启用, 如果为禁用跳出当前循环开始下一次循环
		if (!of_device_is_available(np)) 
			continue;
    //分配一个clock_provider
		parent = kzalloc(sizeof(*parent), GFP_KERNEL);
    //如果分配失败清理掉 clk_provider_list 里的 clock_provider 并退出
		if (!parent) {
			list_for_each_entry_safe(clk_provider, next,
						 &clk_provider_list, node) {
				list_del(&clk_provider->node);
				of_node_put(clk_provider->np);
				kfree(clk_provider);
			}
			of_node_put(np);
			return;
		}

		parent->clk_init_cb = match->data;
		parent->np = of_node_get(np); //np 的引用计数加一
		list_add_tail(&parent->node, &clk_provider_list); //添加 clk_provider clk_provider_list到 
	}
```
### 初始化 clk_provider

```c
  // 循环 clk_provider_list 直到列表为空 
	while (!list_empty(&clk_provider_list)) {
		is_init_done = false;
    
		list_for_each_entry_safe(clk_provider, next,
					&clk_provider_list, node) {
			if (force || parent_ready(clk_provider->np)) {

				/* 设置当前设备为已创建 */
				of_node_set_flag(clk_provider->np,
						 OF_POPULATED);

        //初始化clk_provider

				clk_provider->clk_init_cb(clk_provider->np);
				of_clk_set_defaults(clk_provider->np, true); //从设备树中获取时钟并设置默认值

				list_del(&clk_provider->node);
				of_node_put(clk_provider->np);
				kfree(clk_provider);
				is_init_done = true;
			}
		}

		/*
		 * We didn't manage to initialize any of the
		 * remaining providers during the last loop, so now we
		 * initialize all the remaining ones unconditionally
		 * in case the clock parent was not mandatory
		 */
		if (!is_init_done)
			force = true;
	}
```

### ***of_clk_set_defaults 解析***

设置 clk_provider 时钟的默认值

```c
int of_clk_set_defaults(struct device_node *node, bool clk_supplier)
{
	int rc;

	if (!node)
		return 0;
	//设置父时钟
	rc = __set_clk_parents(node, clk_supplier);
	if (rc < 0)
		return rc;

	return __set_clk_rates(node, clk_supplier);
}
```

#### __set_clk_parents

```c
	num_parents = of_count_phandle_with_args(node, "assigned-clock-parents",
						 "#clock-cells");
```

根据 #clock-cells 添加 `assigned-clock-parents` 的元素个数,这里是统计要设置的父设置的个数

```c
	for (index = 0; index < num_parents; index++) {
		/**
		 * 根据 "#clock-cells" 获取 node 的 "assigned-clock-parents" 属性第 index 元素并转化为 of_phandle_args 类型
		 * 
		 */
		rc = of_parse_phandle_with_args(node, "assigned-clock-parents",
					"#clock-cells",	index, &clkspec);
		if (rc < 0) {
			/* skip empty (null) phandles */
			if (rc == -ENOENT)
				continue;
			else
				return rc;
		}
		if (clkspec.np == node && !clk_supplier)
			return 0;
		//根据 clkspec 获取 时钟
		pclk = of_clk_get_from_provider(&clkspec);
		if (IS_ERR(pclk)) {
			if (PTR_ERR(pclk) != -EPROBE_DEFER)
				pr_warn("clk: couldn't get parent clock %d for %pOF\n",
					index, node);
			return PTR_ERR(pclk);
		}

		rc = of_parse_phandle_with_args(node, "assigned-clocks",
					"#clock-cells", index, &clkspec);
		if (rc < 0)
			goto err;
		if (clkspec.np == node && !clk_supplier) {
			rc = 0;
			goto err;
		}
		clk = of_clk_get_from_provider(&clkspec);
		if (IS_ERR(clk)) {
			if (PTR_ERR(clk) != -EPROBE_DEFER)
				pr_warn("clk: couldn't get assigned clock %d for %pOF\n",
					index, node);
			rc = PTR_ERR(clk);
			goto err;
		}
		//设置时钟pclk
		rc = clk_set_parent(clk, pclk);
		if (rc < 0)
			pr_err("clk: failed to reparent %s to %s: %d\n",
			       __clk_get_name(clk), __clk_get_name(pclk), rc);
		clk_put(clk);
		clk_put(pclk);
	}
```
#### __set_clk_rates 

```c
static int __set_clk_rates(struct device_node *node, bool clk_supplier)
{
	struct of_phandle_args clkspec;
	struct property	*prop;
	const __be32 *cur;
	int rc, index = 0;
	struct clk *clk;
	u32 rate;
	/**
	 * 迭代 node 的 assigned-clock-rates 属性
	 * prop 为当前属性
	 * cur 为指向 属性值地址
	 * rate 为当前迭代的值
	 * assigned-clock-rates 结构
	 * assigned-clock-rates = <594000000>,  <800000000>;
	 * */
	of_property_for_each_u32(node, "assigned-clock-rates", prop, cur, rate) {
		if (rate) {
			/**
		 		* 根据 "#clock-cells" 获取 node 的 "assigned-clock-parents" 属性第 index 元素并转化为 of_phandle_args 类型
		 		* 
		 		*/
			rc = of_parse_phandle_with_args(node, "assigned-clocks",
					"#clock-cells",	index, &clkspec);
			if (rc < 0) {
				/* skip empty (null) phandles */
				if (rc == -ENOENT)
					continue;
				else
					return rc;
			}
			if (clkspec.np == node && !clk_supplier)
				return 0;

			clk = of_clk_get_from_provider(&clkspec);
			if (IS_ERR(clk)) {
				if (PTR_ERR(clk) != -EPROBE_DEFER)
					pr_warn("clk: couldn't get clock %d for %pOF\n",
						index, node);
				return PTR_ERR(clk);
			}

			rc = clk_set_rate(clk, rate);
			if (rc < 0)
				pr_err("clk: couldn't set %s clk rate to %u (%d), current rate: %lu\n",
				       __clk_get_name(clk), rate, rc,
				       clk_get_rate(clk));


			// pr_info("clk: set %s clk rate to %u (%d), current rate: %lu\n",
			// 	       __clk_get_name(clk), rate, rc,
			// 	       clk_get_rate(clk));
			pr_info("clk: set %s clk rate to %u (%d)\n", __clk_get_name(clk), rate, rc);
			clk_put(clk);
		}
		index++;
	}
	return 0;
}
```
---
## PLL的初始化

rk3399 拥有两个 clock-controller , pmucru 和 cru，这里主要分析pmucru的初始化流程


```c
CLK_OF_DECLARE(rk3399_cru_pmu, "rockchip,rk3399-pmucru", rk3399_pmu_clk_init);
```

我们这里声明的 rk3399_pmu_clk_init 就是pmucru的初始化回调函数由 `of_clk_init` 执行

```

```

### PLL初始化

```c
	rockchip_clk_register_plls(ctx, rk3399_pmu_pll_clks,
				   ARRAY_SIZE(rk3399_pmu_pll_clks), -1);
```

### of_clk_set_defaults 


```c
int of_clk_set_defaults(struct device_node *node, bool clk_supplier)
{
	int rc;

	if (!node)
		return 0;

	rc = __set_clk_parents(node, clk_supplier);
	if (rc < 0)
		return rc;

	return __set_clk_rates(node, clk_supplier);
}
```

### __set_clk_rates



