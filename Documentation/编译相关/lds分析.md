# lds


## 语法：

### 定位符 **.**

. 是定位器符号，可以对定位器符号赋值指定接下来内容的存储位置，如“ .= 0x10000”，也可以通过定位器符获取此位置的地址，比如 ”_stext = .;”，此后就可以用变量 _stext 表示此位置地址

### 入口地址

ENTRY(SYMBOL)：将符号 SYMBOL 的值设置为入口地址，入口地址是进程执行的第一条指令在进程地址空间的地址（比如 ENTRY(Reset_Handler) 表示进程最开始从复位中断服务函数处执行）

有多种方法设置进程入口地址，以下编号越小，优先级越高

1. ld 命令行的 -e 选项

2. 链接脚本的 ENTRY(SYMBOL) 命令

3. 在汇编程序中定义了 start 符号，使用 start 符号值

4. 如果存在 .text section，使用 .text section 首地址的值

5. 使用地址 0 的值

### 内存布局

脚本中以MEMORY命令定义了存储空间，其中以ORIGIN定义地址空间的起始地址，LENGTH定义地址空间的长度。

结构：
```
MEMORY {
NAME1 [(ATTR)] : ORIGIN = ORIGIN1, LENGTH = LEN2
NAME2 [(ATTR)] : ORIGIN = ORIGIN2, LENGTH = LEN2
…
```

NAME ：存储区域的名字。（自己可以随意命名）

ATTR ：定义该存储区域的属性。ATTR属性内可以出现以下7 个字符：

R 只读section
W 读/写section
X 可执行section
A 可分配的section
I 初始化了的section
L 同 I
! 不满足该字符之后的任何一个属性的section
ORIGIN ：关键字，区域的开始地址，可简写成 org 或 o

LENGTH ：关键字，区域的大小，可简写成 len 或 l

例子:
```
MEMORY
{
    ROM (rx) : ORIGIN = 0x08000000, LENGTH =  1024k /* 1024K flash */
    RAM (rw) : ORIGIN = 0x20000000, LENGTH =  128k /* 128K sram */
}
```


## 在链接文件中定义的变量（符号）可以在目标文件中使用

在链接文件中定义变量 

```
  _init_start = .;
  .application_init  : { *(.application_init) }
  _init_end = .;
```

在源文件中使用变量 _init_start

```
#include <stdio.h>
#include <string.h>

struct _s_application_init {
    int(*function)(void);
};

extern struct _s_application_init _init_start;//段".application_init"的起始地址，在*.lds文件中定义
extern struct _s_application_init _init_end;//段".application_init"的末尾地址，在*.lds文件中定义

#define __app_init_section __attribute__((section(".application_init")))
#define __application_init(function) \
    struct _s_application_init _s_a_init_##function  __app_init_section = {function}

static int application_init_a(void)
{
    printf("execute funtion : %s\n", __FUNCTION__);
    return 0;
}
__application_init(application_init_a);int main(int argc, char **argv)
{
    /*
     * 从段的起始地址开始获取数据，直到末尾地址
     */

    struct _s_application_init *pf_init = &_init_start;
    do {
        printf("Load init function from address %p\n", pf_init);
        pf_init->function();
        ++pf_init;
    } while (pf_init < &_init_end);

    return 0;
}
```

## 

1. https://www.cnblogs.com/god-of-death/p/14879078.html