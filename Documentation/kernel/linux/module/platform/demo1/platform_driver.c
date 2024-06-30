/*
*
*
*/
#include<linux/init.h>
#include<linux/module.h>
#include<linux/platform_device.h>
#include<linux/ioport.h>

static int hello_probe(struct platform_device *pdev)
{
  printk("match ok\n");
  return 0;
}

static int hello_remove(struct platform_device *pdev)
{
  printk("hello_remove");

  return 0;
}

static struct platform_driver hello_driver = 
{
  .probe        = hello_probe,
  .driver.name  = "duang",
  .remove       = hello_remove 
};

static int hello_init(void){
  printk("hello_module_init \n");
  return platform_driver_register(&hello_driver);
  //设备注册后会在 /sys/bus/platform/drivers/ 添加一个 duang 文件夹
}

static void hello_exit(void){
  printk("hello_module_exit \n");
  platform_driver_unregister(&hello_driver);
  return;
}

MODULE_LICENSE("GPL");
module_init(hello_init);
module_exit(hello_exit);




