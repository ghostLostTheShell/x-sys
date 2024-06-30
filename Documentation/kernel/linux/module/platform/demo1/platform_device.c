#include<linux/init.h>
#include<linux/module.h>
#include<linux/platform_device.h>
#include<linux/ioport.h>

static void hello_release(struct device *dev)
{
  return;
}

static struct platform_device hello_device = 
{
  .name = "duang",
  .id   = -1,
  .dev.release = hello_release
};

static int hello_init(void)
{
  printk("register hello device\n");
  return platform_device_register(&hello_device);
  //设备注册后会在 /sys/bus/platform/devices/ 添加一个 duang 文件夹
}

static void hello_exit(void)
{
  printk("unregister hello device\n");
  platform_device_unregister(&hello_device);
}


MODULE_LICENSE("GPL");
module_init(hello_init);
module_exit(hello_exit);