# 

内存分配标记

- GFP_KERNEL: 我们不能在中断处理程序中使用这个标志，因为它的代码可能会休眠。它总是从 LOM_MEM 区域返回内存(因此是一个逻辑地址)。
              在内核空间申请内存,如果内存不足时,进程会睡眠等待,因此不能在自旋锁和中断上下文中使用   

- GFP_ATOMIC:  这保证了分配的原子性。在中断上下文中使用的唯一标志。请不要滥用它，因为它使用一个应急内存池。

- GFP_USER: ：这将内存分配给用户空间进程。与分配给内核的内存是截然不同的。

- GFP_HIGHUSER:  这将从HIGH_MEMORY区域分配内存。

- GFP_DMA: 从DMA_ZONE中分配内存。

## 内存分配函数

### **vmalloc**

一般用于申请大块物理内存，但只是虚拟地址连续，物理地址不一定连续。对应释放函数 vfree。

### **kmalloc**

一般用于申请小于一页的物理内存。对应释放函数 kfree。

### **kvmalloc**

智能判断到底用 kmalloc 还是 vmalloc，对应释放函数 kvfree

### **kzalloc**

kzalloc( )函数与kmalloc( )函数功能类似，都是基于slab分配在物理上连续的实际的内存。但是kzalloc( )函数在分配了内存之后，又将内存中的内容都初始化为0。

### **kcalloc**

基于slab分配在物理上连续的实际的内存，并且在分配了内存之后，又将内存中的内容都初始化为0。但kcalloc( )是为一个数组分配内存空间，数组中的一个元素对应一个内存对象。

### kcalloc函数定义
```
static inline void *kcalloc(size_t n, size_t size, gfp_t f lags)
```
参数说明
- n：数组中的元素个数。
- size：指定数组中每个元素所对应的内存对象的大小。
- flags：分配标志，它提供了多种分配行为，其选项取值参考alloc_pages( )函数分析说明。

### kstrdup_const

分配一个字符串常量