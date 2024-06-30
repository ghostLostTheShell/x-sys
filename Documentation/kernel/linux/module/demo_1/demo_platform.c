#define pr_fmt(fmt) KBUILD_MODNAME ":%s:" fmt, __func__

#include<linux/init.h>
#include<linux/module.h>
#include<linux/kobject.h>
#include<linux/device.h>

static struct kobject *k_obj = NULL;
static struct kobject *k_object_2 = NULL;

static char node_one_buf[20] = {0};

static ssize_t sysfs_demo_show_node_one(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  pr_info("enter, node:%s\n", attr->attr.name);
  return sprintf(buf, "%s:%s \n", attr->attr.name, node_one_buf);
}

static ssize_t sysfs_demo_store_node_one(struct kobject *kobj， struct kobj_attribute *attr, const char *buf, size_t n)
{
  pr_info("enter, node: %s\n", attr->attr.name);
  sprintf(node_one_buf, "%s", buf);
  return n;
}

static struct kobj_attribute node_one_attribute = 
  __ATTR(node_two, S_IWUST|S_IRUGO, sysfs_demo_show_node_one, sysfs_demo_store_node_one);

static static ssize_t sysfs_demo_show_node_two(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  return sprintf(buf, "%s\n", attr->attr.name);
}


static struct kobj_attribute node_two_attribute = 
  __ATTR(node_two, S_IWUSR|S_IRUGO, sysfs_demo_show_node_two, NULL);

static struct attribute *sysfs_demo_attributes = {
  &node_one_attribute.attr,
  &node_two_attribute.attr,
  NULL
};

static const struct attribute sysfs_demo_attr_group = {
  .attrs = sysfs_demo_attributes
};

static char node_three_buf[20] = {0};

static ssize_t sysfs_demo_show_node_three(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
  pr_info("enter,node: %s\n", attr->attr.name);
  return sprintf(buf, "%s: %s\n", attr->attr.name, node_three_buf);
}

static ssize_t sysfs_demo_store_node_three(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t n)
{
  pr_info("enter, node: %s\n", attr->attr.name);

  sprintf(node_three_buf, "%s", buf);
  return n;
}

static struct kobj_attribute node_three_attribute =
  __ATTR(node_three, S_IWUSR|S_IRUGO, sysfs_demo_show_node_three, sysfs_demo_store_node_three);