#

## uclass_get_device

  **声明:**
  ```c
  int uclass_get_device(enum uclass_id id, int index, struct udevice **devp);
  ```
  * id 设备类型

  * index 设备号

  根据 `uclass_id` 和 `index` 探测并使能设备 devp 为设备的指针。

  
## uclass_find_device


## uclass_get_device_tail