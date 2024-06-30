# Driver model (DM)


## 使能uboot的DM功能

在kconig 中设置 CONFIG_DM

## uboot DM整体架构

* udevice

  简单就是指设备对象，可以理解为kernel中的device。

* driver

  udevice的驱动，可以理解为kernel中的device_driver。和底层硬件设备通信，并且为设备提供面向上层的接口。

* uclass
  
* uclass_driver

  对应uclass的驱动程序。主要提供uclass操作时，如绑定udevice时的一些操作。

### uclass



## 

## 参考

doc/driver-model/README.txt
