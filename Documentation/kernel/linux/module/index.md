# 

## 模块初始化
    module_init(fun)

## 模块卸载

    module_exit(fun)

## 模块描述

    
    MODULE_DESCRIPTION("描述信息")

## 模块别称

    MODULE_ALIAS

## 声明使用的许可证

MODULE_LICENSE($(license))


## 




## 加载模块传参

相关操作

* module_param
* module_param_named
* module_param_string
* module_param_arry
* module_param_arry_named
* MODULE_PARM_DESC
* 



### 暴露属性到 /sys

1. module_param_named

```c
static int value;

mmodult_param_named(${name}, value, int, 权限)

```

访问 echo /sys/module/${modulename}/parameters/${name}

