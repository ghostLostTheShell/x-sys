# Kconifg配置


## 类型

1. bool：布尔类型 y，n

2. tristate三态：内建、模块、移除 y， n， M

3. string：字符串

4. hex：十六进制

5. int：整型


## 操作符

1. !

2. &&

## select



```text
config A
    bool "A"
    select B

config B
    bool "B"

# A选中自动选中B
```

## depends on

```txt

config A
	bool "A"
	help
		this is A

config B
	bool "B"
	depends on A
	help
		this is B

# 只有A选中了，才能使用

#应用于菜单

menu "Network device support"
   depends NET

config NETDEVICES
   ...

endmenu

#当 NET 为真才开启菜单 Network device support


```
## def_bool 

```txt

config SGETMASK_SYSCALL
	bool "sgetmask/ssetmask syscalls support" if EXPERT //显示取决于EXPERT
	def_bool PARISC // 默认值取决于 PARISC
	help
	  sys_sgetmask and sys_ssetmask are obsolete system calls
	  no longer supported in libc but still enabled by default in some
	  architectures.

	  If unsure, leave the default option here.

```

## choice
单选菜单
```
choice
    prompt "Device type"
    default STM32F100RC # 默认值
    config STM32F100RC
        bool "STM32F100RC"
    config STM32F100RD
        bool "STM32F100RD"
endchoice
```

## default 

```txt
config A
	bool "A"
	default y
	help
		this is A
#A默认为真
config B
	bool "B"
	default y if A
	help
		this is B

#B默认的默认值是否为真取决于A
```

## range

```txt
config LOG_BUF_SHIFT
	int "Kernel log buffer size (16 => 64KB, 17 => 128KB)"
	range 12 25 if !H8300
	range 12 19 if H8300
	default 17
	depends on PRINTK
```

## imply

弱反向依赖

```txt

```