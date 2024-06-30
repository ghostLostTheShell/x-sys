#include<linux/init.h>
#include<linux/module.h>
#include<linux/kernel.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("jun");
MODULE_DESCRIPTION("A simple example Linux module.");
MODULE_VERSION("0.01");



static int __init demo_init(void){
  printk(KERN_INFO "Hello, World\n");
  return 0;
}

static void __exit demo_exit(void){
  printk(KERN_INFO "Bye!!\n");
}

module_init(demo_init);
module_exit(demo_exit);