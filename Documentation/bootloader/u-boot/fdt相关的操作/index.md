## fdt_path_offset

  定义

  `int fdt_path_offset(const void *fdt, const char *path)`


  获取  fdt 的 path 相对路径

  例子
  ```c

  int chosen_node = fdt_path_offset(blob, "/chosen");
  //如果返回值小于 0 为错误 
	if (chosen_node < 0) {
		printf("%s: /chosen not found\n", __func__);
		return;
	}

  /*
  获取 /chosen 里的属性为 `u-boot,spl-boot-order` 的字符串数组中下标为0的内容
  */
  fdt_stringlist_get(blob, chosen_node,
					"u-boot,spl-boot-order", 0, NULL))
  ```

## fdt_get_alias


## ofnode_is_np

  检查引用是否是节点指针

## ofnode_to_np()

  convert an ofnode to a live DT node pointer

    