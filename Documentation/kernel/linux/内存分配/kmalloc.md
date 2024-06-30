#kmalloc

kmalloc函数功能描述：kmalloc( )分配在物理上连续的内存，虚拟地址自然也是连续的，它基于slab分配实际上存在的连续的内存。

```
static __always_inline void *kmalloc(size_t size, gfp_t flags)
```

- GFP_KERNEL

- GFP_NOWAIT

- GFP_ATOMIC 