# 



## 宏定义

Kconfig 也支持宏定义，和 Makefile 语法非常相似。

## 变量

和 Makefile 相似，Kconfig 变量作为一个宏变量，被扩展为一个字符串。有两种类型的变量

## 函数

Kconfig 提供和 Makefile 类似的定义使用宏函数的功能。调用函数的语法如下：

```make

```

### 内建函数


## 按条件自动配置

方法1


```kconfig 

config CUSTOM
	string

if 条件1

config CUSTOM
	string
  default "x1"

endif

if 条件2

config CUSTOM
	string
  default "x2"

endif


```



## 参考

(Kconfig 语言)[https://www.cnblogs.com/fluidog/p/15176680.html]