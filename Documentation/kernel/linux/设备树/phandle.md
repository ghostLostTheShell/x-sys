# phandle 属性
phandle 属性为devicetree中唯一的节点指定一个数字标识符，节点中的phandle属性，它的取值必须是唯一的(不要跟其他的phandle值一样)，例如

```
pic@10000000 {
    phandle = <1>;
    interrupt-controller;
};
another-device-node {
    interrupt-parent = <1>;   // 使用phandle值为1来引用上述节点
};
```

>>DTS中的大多数设备树将不包含显式的phandle属性，当DTS被编译成二进制DTB格式时，DTC工具会自动插入phandle属性


## 操作



- of_count_phandle_with_args

```c
int of_count_phandle_with_args(const struct device_node *np, const char *list_name,
				const char *cells_name)
```

获取节点 `np` 的 list_name 属性所引用的 phandles 数量

- of_parse_phandle_with_args

```c
static inline int of_parse_phandle_with_args(const struct device_node *np,
					     const char *list_name,
					     const char *cells_name,
					     int index,
					     struct of_phandle_args *out_args)
```

根据索引 index 获取设备 np 的 list_name 属性下的 phandle 列表里面的元素