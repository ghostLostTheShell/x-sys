#

unexport LC_ALL
LC_COLLATE=C
LC_NUMERIC=C
export LC_COLLATE LC_NUMERIC
export SHELL = bash

# 定义项目目录
export project_root = $(CURDIR)
export out_root = $(project_root)/out
export rootfs = $(out_root)/rootfs
export bootfs = $(out_root)/bootfs
export scripts = $(project_root)/scripts
export srctree = $(project_root)

include $(project_root)/.config
export JOB=$(shell sed -n "/processor/p" /proc/cpuinfo|wc -l)

unexport LC_ALL
LC_COLLATE=C
LC_NUMERIC=C
SHELL=/bin/bash

export LC_COLLATE LC_NUMERIC
export ARCH = $(shell echo $(CONFIG_SYS_ARCH))
export ARCHV = $(shell echo $(CONFIG_SYS_ARCHV))
export COMPILE_PATH=/media/jun/8ed7ac20-d7ab-490a-961b-1653e4b39ec1/linaro/aarch64/gcc-linaro-13.0.0-2022.06-x86_64_aarch64-linux-gnu
export CROSS_COMPILE=$(COMPILE_PATH)/bin/aarch64-linux-gnu-
export HOSTCC	= gcc
export HOSTCXX	= g++


#项目基础目录
$(out_root):
	mkdir $@

$(rootfs): $(out_root)
	@if [ -d $@ ] ; then : ; else mkdir $@; fi ;

$(bootfs): $(out)
	@if [ -d $@ ] ; then : ; else mkdir $@; fi ;

##
include $(project_root)/scripts/Kbuild.include


PHONY += scripts_basic
scripts_basic:
	$(Q)$(MAKE) $(build)=scripts/basic


config: FORCE
	$(Q)$(MAKE) $(build)=scripts/kconfig $@

%config:
	$(Q)$(MAKE) $(build)=scripts/kconfig $@



outroot-clean: $(out_root)

	sudo rm -rf $(out_root)/*


out_root-clean:

	sudo rm -rf $(out_root)

clean: out_root-clean
	@echo "清理成功"

rootfs_image:
	echo rootfs_image::功能未完成

clean@debian:
	make -C scripts/build_debain clean OUT=$(rootfs)

build: kernel@install bootloader@install
	@echo "成功"

## 其它子模块导入
include $(project_root)/package/Makefile
include $(project_root)/bootloader/Makefile
include $(project_root)/kernel/Makefile


PHONY += help
help:

	@echo		'bootloader builder:'
	@echo		'	命令格式为: [subcommand]@bootloader'
	@echo		'	help@bootloader	--查看详情'
	@echo		'--------------------------------'
	@echo		'kernel builder:'
	@echo		'	命令格式为: [subcommand]@kernel'
	@echo		'	help@kernel	--查看详情'

PHONY += showenv

showenv:
	@echo "project_root:	$(project_root)"
	@echo "dist_dir:	$(dist_dir)"
	@echo "shell:	$(SHELL)"
	@echo "CURDIR: $(CURDIR)"
	@echo "COMPILE_PATH: $(COMPILE_PATH)"
	@echo "PATH: $(PATH)"
	@echo "ARCH: $(ARCH)"
	@echo "ARCHV: $(ARCHV)"


PHONY += FORCE
FORCE:

#
.PHONY: $(PHONY)