
## 设备打印
dev_info(priv->device, "Ring mode enabled\n");


## pr_fmt

pr_fmt (fmt)

  used by the pr_*() macros to generate the printk format string

  Parameters

  fmt
  format string passed from a pr_*() macro

  Description

  This macro can be used to generate a unified format string for pr_*() macros. A common use is to prefix all pr_*() messages in a file with a common string. For example, defining this at the top of a source file:

  #define pr_fmt(fmt) KBUILD_MODNAME “: ” fmt

  would prefix all pr_info, pr_emerg... messages in the file with the module name.