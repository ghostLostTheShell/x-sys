#include <linux/init.h>             
#include <linux/module.h>           
#include <linux/kernel.h>
#include <linux/kthread.h>      
#include <linux/delay.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/slab.h>
#include <linux/string.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("JUN");
MODULE_DESCRIPTION("sysfs  demo");
MODULE_VERSION("0.1");


static char my_info[50] = {0};

static ssize_t show_my_info(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  pr_info("show %s\n", attr->attr.name);
  return sprintf(buf,"%s", my_info);
}

static ssize_t set_my_info(struct kobject *obj, struct kobj_attribute *attr, const char *buf, size_t count)
{
  pr_info("set %s to %s\n", attr->attr.name, buf);

  sprintf(my_info, "%s", buf);
  return count;
}


static ssize_t version_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  pr_info("show %s\n", attr->attr.name);
  return sprintf(buf, "%s", "0.1-demo");
}

static struct kobj_attribute version_attr = __ATTR_RO(version);
static struct kobj_attribute my_info_attr = __ATTR(my_info, 0660, show_my_info, set_my_info);

static struct attribute *demo_sysfs_attrs[] = {
    &version_attr.attr,
    &my_info_attr.attr,
    NULL,
};

static struct attribute_group attr_g ={
  .name = "kobject_test",
  .attrs = demo_sysfs_attrs
};

static struct kobject *kob;



static int __init sysfs_demo_init(void)
{
  pr_info("sysfs_demo_init...");
  kob = kobject_create_and_add("obj_test",kernel_kobj->parent);
  sysfs_create_group(kob, &attr_g);
  return 0;
}

static void __exit sysfs_demo_exit(void)
{
  pr_info("sysfs_demo_exit...");
  kobject_put(kob);
}


module_init(sysfs_demo_init);
module_exit(sysfs_demo_exit);