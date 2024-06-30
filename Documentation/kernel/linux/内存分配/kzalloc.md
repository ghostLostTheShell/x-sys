# kzalloc

kzalloc( )函数与kmalloc( )函数功能类似，都是基于slab分配在物理上连续的实际的内存。但是kzalloc( )函数在分配了内存之后，又将内存中的内容都初始化为0。