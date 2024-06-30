#

## **of_device_is_available**

```
bool of_device_is_available(const struct device_node *device)
```

判断 `device_node` 是否可用，如果 status 属性为"okay" 或 "ok" 则返回 true 

---

## **of_find_matching_node_and_match**

```
struct device_node *of_find_matching_node_and_match(struct device_node *from,
					const struct of_device_id *matches,
					const struct of_device_id **match)
```

根据 `of_device_id` matches 寻找 `device_node`
---

## **for_each_matching_node_and_match**

```
#define for_each_matching_node_and_match(dn, matches, match) \
	for (dn = of_find_matching_node_and_match(NULL, matches, match); \
	     dn; dn = of_find_matching_node_and_match(dn, matches, match))
```

遍历设备树提取与 matches 中 of_device_id 相同的设备节点与这个节点的of_device_id 保存到 dn 和 match中

例子
```c
static const struct of_device_id clk_rk3399_match_table[] = {
	{
		.compatible = "rockchip,rk3399-cru",
		.data = &clk_rk3399_cru_init,
	},  {
		.compatible = "rockchip,rk3399-pmucru",
		.data = &clk_rk3399_pmucru_init,
	},
	{ }
};

const struct of_device_id *match;
struct device_node *np;

for_each_matching_node_and_match(np, matches, &match) {

  printk("Current: %s\n", np->name);

}

```


