# *uboot的驱动模型*

## **1. 使能uboot的DM功能#**

- 配置CONFIG_DM

  ```
  CONFIG_DM=y
  ```

- 使能相应的uclass driver

  ```
  CONFIG_DM_XXX
  ```

## **2. uboot DM整体架构#**

uboot的DM主要有四个组成部分

- udevice
  
  简单就是指设备对象，可以理解为kernel中的device。

- driver

  udevice的驱动，可以理解为kernel中的device_driver。和底层硬件设备通信，并且为设备提供面向上层的接口。

- uclass

  一组同类型的devices，uclass为同一个group的device，提供一个相同的接口。比如：I2C、GPIO等

- uclass_driver
  
  对应uclass的驱动程序。主要提供uclass操作时，如绑定udevice时的一些操作。


### **2.1 dm_root, dm_root_f与uclass_root**

dm_root,dm_root_f,uclass_root用来管理整个DM模型中的udevice设备信息和uclass驱动类。存放在global_data结构体中

```c
typedef struct global_data {
...
#ifdef CONFIG_DM
    struct udevice  *dm_root;   /* DM模型的根设备 */
    struct udevice  *dm_root_f; /* 重定向前的根设备 */
    struct list_head uclass_root;   /* uclass链表的头 */
#endif
...
}


```

### **2.2 uclass**

#### **uclass id**
每一种uclass都有自己对应的ID号。定义于其uclass_driver中。其附属的udevice的driver中的uclass id必须与其一致。

有uclass id定义于`include/dm/uclass-id.h`中

#### **uclass数据结构**

```c
struct uclass {
    void *priv;                             //uclass的私有数据
    struct uclass_driver *uc_drv;           //uclass类的操作函数集合
    struct list_head dev_head;              //该uclass的所有设备
    struct list_head sibling_node;          //下一个uclass的节点
};
```

### **2.2 uclass_driver**

## **术语#**

- driver model(DM)