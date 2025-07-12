#
# 需要引用的外部变量
#	out_root - 输出目录
# rootfs - 构建根文件系统的目录
#	ARCH - 指定CPU框架
#
# 注意事项
# 1. 正常运行需要依赖qemu, 必须确保 /usr/bin/qemu-[arch]-static 的存在
# 2. 正常运行需要依赖 debootstrap
# 3. 必须确保 out 目录的存在
# 4. 必须确保 rootfs 目录的存在
# 
# vim-common
# vim-tiny   

ifeq ($(out_root), "")
	$(error 输出目录未指定)
endif

ifeq ($(rootfs), "")
	$(error 未找到项目根目录)
endif

qemu_static=qemu-$(ARCH)-static
ifeq ($(ARCH), arm64)
	qemu_static=qemu-aarch64-static
endif

include $(project_root)/.config

repository_url = http://mirrors.ustc.edu.cn/debian


# deb_package-$(CONFIG_DEB-BIND9-DNSUTILS) += bind9-dnsutils
# deb_package-$(CONFIG_DEB-DNSMASQ-BASE) += dnsmasq-base
deb_package-$(CONFIG_DEB-IFUPDOWN) += ifupdown
# deb_package-$(CONFIG_DEB-IFUPDOWN) += policykit-1
# deb_package-$(CONFIG_DEB-IFUPDOWN) += network-manager
# deb_package-$(CONFIG_DEB-OPENSSH-SERVER) += openssh-server
# deb_package-$(CONFIG_DEB-OPENSSH-CLIENT) += openssh-client
deb_package-y += pciutils
deb_package-y += curl
deb_package-y += iw

comma:= ,
empty:=
# space变量用两个空变量作为标识符，当中是一个空格
space:= $(empty) $(empty)

INCLUDE_PACKGE = $(subst $(space),$(comma),$(deb_package-y))




cache_dir = $(out_root)/.debian_os_tmp_cache
deb_build_dir = /tmp/debian_build_dir

$(cache_dir):
	mkdir -p $(cache_dir)

$(deb_build_dir): $(cache_dir)

	sudo debootstrap  --cache-dir=$(cache_dir) --include=$(INCLUDE_PACKGE) \
  --foreign --arch $(ARCHV) bullseye $(deb_build_dir) $(repository_url) 

	sudo cp /usr/bin/$(qemu_static) $(deb_build_dir)/usr/bin


define mount_os_fs
	sudo mount -o bind /dev $(1)/dev
	@echo "mount host /dev to $(1)/dev"
	sudo mount -o bind /dev/pts $(1)/dev/pts
	@echo "mount host /dev/pts to $(1)/dev/pts"
	sudo mount -t proc /proc $(1)/proc
	@echo "mount host /proc to $(1)/proc"
	sudo mount -t sysfs /sys $(1)/sys
	@echo "mount host /sys to $(1)/sys"
endef

define umount_os_fs
	
	-sudo umount $(1)/dev/pts
	-sudo umount $(1)/dev
	-sudo umount $(1)/proc
	-sudo umount $(1)/sys
endef

login:
	$(call mount_os_fs, $(rootfs))
	sudo cp /usr/bin/$(qemu_static) $(rootfs)/usr/bin
	sudo chroot $(rootfs) bash
	sudo rm -rf $(rootfs)/usr/bin/$(qemu_static)
	$(call umount_os_fs, $(rootfs))


build: $(deb_build_dir)
	$(call mount_os_fs, $(deb_build_dir))
#TODO 改成无论如何执行下面这条命令一定会执行 $(call umount_os_fs)	
	sudo chroot $(deb_build_dir) debootstrap/debootstrap  --second-stage \
	--no-resolve-deps
	$(call umount_os_fs, $(deb_build_dir))
	sudo chroot $(deb_build_dir) passwd
#TODO 定义/hostname	
	echo "unknown" | sudo tee $(deb_build_dir)/etc/hostname

#	sudo chroot $(deb_build_dir) dpkg-query -l

	sudo mv $(deb_build_dir)/* $(rootfs)
	sudo rm -rf $(rootfs)/usr/bin/qemu-$(ARCH)-static
	sudo rm -rf $(deb_build_dir)

clean:
	$(call umount_os_fs, $(rootfs))
	$(call umount_os_fs, $(deb_build_dir))
	sudo rm -rf $(deb_build_dir)
	sudo rm -rf $(rootfs)
