# kobject

 
## kobject 的功能

### **引用计数**

用了来记录Kobject被引用的次数，并在引用次数变为0时把它释放

#### **sysfs虚拟文件系统配合**

，将每一个Kobject及其特性，以文件的形式，开放到用户空间

## 主要代码

- lib/kobject.c
- include/linux/kobject.h

## Kobject, Kset和Ktype这三个概念

- **Kobject** 是基本数据类型，每个Kobject都会在"/sys/“文件系统中以目录的形式出现
- **Ktype**代表Kobject的属性操作集合
- **Kset**是一个特殊的Kobject，它用来集合相似的Kobject

## 