#

# 定义项目目录
export project_root=$(shell pwd)
export out_root=$(project_root)/out
export rootfs=$(out_root)/rootfs
export bootfs=$(out_root)/bootfs
export scripts=$(project_root)/scripts
export srctree=$(project_root)

JOB=$(shell sed -n "/processor/p" /proc/cpuinfo|wc -l)

unexport LC_ALL
LC_COLLATE=C
LC_NUMERIC=C
SHELL=/bin/bash

export LC_COLLATE LC_NUMERIC
export KERNEL=kernel8
export ARCH=arm64
export ARCHV=aarch64
export COMPILE_PATH=/mnt/sda2/mypoject/X-sys/tool/compiler/gcc-linaro-11.0.1-2021.03-x86_64_aarch64-linux-gnu
export CROSS_COMPILE=$(COMPILE_PATH)/bin/aarch64-linux-gnu-
export HOSTCC	= gcc
export HOSTCXX	= g++

help:
	
	@echo "现在还不能帮到你什么呢!!"


include $(project_root)/.config
include $(project_root)/package/Makefile
include $(project_root)/bootloader/Makefile
include $(project_root)/kernel/Makefile
##
include $(project_root)/scripts/Kbuild.include

PHONY += scripts_basic
scripts_basic:
	$(Q)$(MAKE) $(build)=scripts/basic


config: FORCE
	$(Q)$(MAKE) $(build)=scripts/kconfig $@

%config: FORCE
	$(Q)$(MAKE) $(build)=scripts/kconfig $@


$(out_root):
	mkdir $@

$(rootfs): $(out_root)
#创建rootfs并初始化它
	mkdir $@
	
# 	TODP 添加config 控制开关
	#$(scripts)/initrootfs.sh $@



outroot-clean: $(out_root)

	sudo rm -rf $(out_root)/*


out_root-clean:

	sudo rm -rf $(out_root)

clean: out_root-clean
	@echo "清理成功"

rootfs_image:
	echo rootfs_image::功能未完成

debian@build: $(rootfs)

	make -C scripts/build_debain build OUT=$(rootfs)


debian@clean:
	make -C scripts/build_debain clean OUT=$(rootfs)


build: debian@build kernel@install bootloader@install
	@echo "成功"


list-var:
	@echo "JOB\t$(JOB)"
	@echo "package-y\t"$(package-y)

PHONY += FORCE
FORCE: