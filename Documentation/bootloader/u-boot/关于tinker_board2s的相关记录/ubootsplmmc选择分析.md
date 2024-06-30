# 
该文档记录分析 RK3399 spl是如何选择mmc设备启动uboot的


**spl_mmc.c:**

SPL_LOAD_IMAGE_METHOD("MMC1", 0, BOOT_DEVICE_MMC1, spl_mmc_load_image);
SPL_LOAD_IMAGE_METHOD("MMC2", 0, BOOT_DEVICE_MMC2, spl_mmc_load_image);
SPL_LOAD_IMAGE_METHOD("MMC2_2", 0, BOOT_DEVICE_MMC2_2, spl_mmc_load_image);

以上语句定义了如何从mmc中加载 image



## 分析



- board_init_r #common/spl/spl.c
  
  ---
  **变量**



  * spl_boot_list 
  
  * spl_image 

  ---
  **函数**

  - board_boot_order # common/spl/spl.c 
  	对 `spl_boot_list` 排序
  
  - boot_from_devices # common/spl/spl.c 
		转载启动信息到 `spl_image`

    for i in spl_boot_list:

      loader = spl_ll_find_loader(bootdev)

      - spl_load_image(spl_image, loader)

        - loader->load_image(spl_image, &bootdev) # common/spl/spl_mmc.c::spl_mmc_load_image

					- spl_mmc_load # common/spl/spl_mmc.c


---
## 相关的数据类型

### spl_image_info


```c
// os type 定义在 include/image.h
//


struct spl_image_info {
	const char *name;
	u8 os; // os type
	uintptr_t load_addr;
	uintptr_t entry_point;
#if CONFIG_IS_ENABLED(LOAD_FIT) || CONFIG_IS_ENABLED(LOAD_FIT_FULL)
	void *fdt_addr;
#endif
	u32 boot_device;
	u32 offset;
	u32 size;
	u32 flags;
	void *arg;
#ifdef CONFIG_SPL_LEGACY_IMAGE_CRC_CHECK
	ulong dcrc_data;
	ulong dcrc_length;
	ulong dcrc;
#endif
};
```

### spl_image_loader

记录关于如何载入SPL镜像信息的方法

```c
struct spl_image_loader {
#ifdef CONFIG_SPL_LIBCOMMON_SUPPORT
	const char *name;
#endif
	uint boot_device;
	/**
	 * load_image() - Load an SPL image
	 *
	 * @spl_image: place to put image information
	 * @bootdev: describes the boot device to load from
	 */
	int (*load_image)(struct spl_image_info *spl_image,
			  struct spl_boot_device *bootdev);
};

```

### spl_boot_device

```c
struct spl_boot_device {
	uint boot_device;
	const char *boot_device_name;
};
```