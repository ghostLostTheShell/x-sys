# *Linux内核Symbols*

## **什么是符号(Symbols)?**

什么是Symbol？ 其实就是kernel中的变量（Variable Name）或函数名称（Function Name）

这样可以方便程序员在写程序时可以直接参照这一份Symbol的索引文件，找到所需要的kernel信息，这一份Symbol的索引文件又称为kernel symbol table。

## System.map 与 /proc/kallsyms 

System.map

磁盘中真实存在的文件，存储内核中静态编译的函数和变量地址，每个新编译内核对应一个System.map文件，当klogd输出内核消息时，会通过/boot/System.map来将函数、变量地址转换为名称，方便用户理解。该文件对应不同的编译内核有对应的实现文件。

/proc/kallsyms

内核启动时候创建,供oops时定位错误，文件大小总为0，包含当前内核导出的、可供使用的变量或者函数；它只是内核数据的简单表示形式。
注意：如果发现符号地址均为0，那是因为系统保护。使用root权限查看即可。


## 开启kallsyms

要在一个内核中启用 kallsyms 功能。须设置 CONFIG_KALLSYMS 选项为y；如果要在 kallsyms 中包含全部符号信息，须设置 CONFIG_KALLSYMS_ALL 为y


## 导出符号

驱动程序中，如果该驱动程序中有被其他内核代码调用的部分，可以用下面的宏导出到内核符号表中。

- EXPORT_SYMBOL 
 
  导出的符号可以被包含GPL许可权的模块和不包含GPL许可权的模块调用

- EXPORT_SYMBOL_GPL

  导出的符号只能被包含GPL许可权的模块调用
  
## 内核符号表类型

|符号类型|名称|说明|
|----|----|----|
|A|Absolute|符号的值是绝对的，并且在进一步链接过程中不会改变|
|B|BSS|符号在未初始化数据区或区(section)中，即在BSS段中|
|C|Common|符号是公共的。公共符号是未初始化的数据。在连接时，多个公共符号可能具有同一名称，如果该符号定义在其他地方，则公共符号被看作未定义的引用|
|D|Data|在已初始化数据区中|
|G|Global|符号是在小对象已初始数据区中的符号。某些目标文件的格式允许对小数据对象(例如一个全局整形变量)可进行更有效的访问|
|I|Inderect|对另一个符号的间接引用|
|N|Debugging|是一个调试符号|
|R|Read only|在只读数据区中|
|S|Small|小对象未初始化数据区中的符号|
|T|Text|代码区中的符号|
|U|Undefined|表示外部符号，并且其值为0(未定义)|
|-|stabs|表示a.out目标文件的一个stab，用于保存调试信息|
|?|Unknown|表示符号类型未知|