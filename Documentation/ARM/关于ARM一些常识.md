

# armel, armhf 和 arm64区别 

出于低功耗、封装限制等种种原因，之前的一些ARM架构处理器因为内部资源宝贵，加入浮点运算单元是十分奢侈的，因为需要额外的软件实现。之前的ARM处理器架构是什么样的？(http://www.cnblogs.com/zhangjiankun/p/4852749.html)

随着技术发展，目前高端的ARM处理器已经具备了硬件执行浮点操作的能力。这样新旧两种架构之间的差异，就产生了两个不同的嵌入式应用程序二进制接口（EABI）——软浮点与矢量浮点（VFP）。矢量浮点和硬浮点什么关系？(http://www.arm.com/zh/products/processors/technologies/vector-floating-point.php http://www.eefocus.com/ayayayaya/blog/14-03/302211_6ecdc.html )

但是软浮点（soft float）和硬浮点（hard float）之间有向前兼容却没有向后兼容的能力，也就是软浮点的二进制接口（EABI）仍然可以用于当前的高端ARM处理器。

## fpu单元

在ARM体系架构内核中，有些有浮点运算单元（fpu），有些没有。对于没有fpu内核，是不能使用armel和armhf的。在有fpu的情况下，就可以通过gcc的选项-mfloat-abi来指定使用哪种，有如下三种值：

soft：不用​fpu计算，即使有fpu浮点运算单元也不用。

armel：也即softfp，用fpu计算，但是传参数用普通寄存器传，这样中断的时候，只需要保存普通寄存器，中断负荷小，但是参数需要转换成浮点的再计算。

armhf：也即hard，用fpu计算，传参数用fpu中的浮点寄存器传，省去了转换性能最好，但是中断负荷高。

kernel、rootfs和app编译的时候，指定的必须保持一致才行。

使用softfp模式，会存在不必要的浮点到整数、整数到浮点的转换。而使用hard模式，在每次浮点相关函数调用时，平均能节省20个CPU周期。对ARM这样每个周期都很重要的体系结构来说，这样的提升无疑是巨大的。

在完全不改变源码和配置的情况下，在一些应用程序上，虽然armhf比armel硬件要求（确切的是指fpu硬件）高一点，但是armhf能得到20-25%的性能提升。对一些严重依赖于浮点运算的程序，更是可以达到300%的性能提升。


注： arm64: 64位的arm默认就是hf的，因此不需要hf的后缀。


## ABI 和 EABI
 

ABI：二进制应用程序接口(Application Binary Interface (ABI) for the ARM Architecture)。在计算机中，应用二进制接口描述了应用程序（或者其他类型）和操作系统之间或其他应用程序的低级接口。

 

EABI：嵌入式ABI。嵌入式应用二进制接口指定了文件格式、数据类型、寄存器使用、堆积组织优化和在一个嵌入式软件中的参数的标准约定。开发者使用自己的汇编语言也可以使用 EABI 作为与兼容的编译器生成的汇编语言的接口。

 

两者主要区别是，ABI是计算机上的，EABI是嵌入式平台上（如ARM，MIPS等）。

 

armel与armhf
之前EABI中，armel（低端ARM硬件，支持armv4以上版本），在执行浮点运算之前，浮点参数必须首先通过整数寄存器，然后传递到浮点运算单元。新的EABI ，也就是armhf，通过直接传递参数到浮点寄存器优化了浮点运算的调用约定。

相比我们熟悉的armel，armhf代表了另一种不兼容的二进制标准。在一些社区的支持下，armhf目前已经得到了很大的发展。像 Ubuntu，已经计划在之后的发行版中放弃armel，转而支持armhf编译的版本。正如目前依然很火热的Raspberry Pi（ARM11），由于ubuntu只支持armv7架构的编译，Raspberry Pi将不能直接安装ubuntu系统。而BB Black（Cortex-A8）和Cubietruct（Cortex-A7）则同时支持ubuntu的armel与armhf的编译。