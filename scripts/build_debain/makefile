ifeq ($(OUT), "")

	$(error 输出目录未指定)
endif

ifeq ($(project_root), "")

	$(error 未找到项目根目录)
endif

CACHE_DIR=$(project_root)/.debian_os_tmp_cache

tmp_build_dir = /tmp/debian_os_tmp

repository_URL=http://mirrors.ustc.edu.cn/debian

#  BIND 9 提供的客户端
# _INCLUDE_PACKGE += bind9-dnsutils
#  简单的dns服务器
_INCLUDE_PACKGE += dnsmasq-base
# client for setting system time from NTP servers (
#_INCLUDE_PACKGE += ntpdate
# 这个包提供 ifup 和 ifdown，它们可以用来根据 /etc/network/interfaces 文件 中的接口定义配置和取消配置网络接口。
_INCLUDE_PACKGE += ifupdown
# ssh 服务及客户端 openssh-server openssh-client  openssh-sftp-server  
_INCLUDE_PACKGE += openssh-server
_INCLUDE_PACKGE += openssh-client
# 可以检测和设置连接到 PCI 总线的设备。
_INCLUDE_PACKGE += pciutils
_INCLUDE_PACKGE += usbutils
# 用于启用和禁用无线设备的工具
_INCLUDE_PACKGE += rfkill




comma:= ,
empty:=
# space变量用两个空变量作为标识符，当中是一个空格
space:= $(empty) $(empty)
INCLUDE_PACKGE = $(subst $(space),$(comma),$(_INCLUDE_PACKGE))

$(CACHE_DIR):
	mkdir -p $(CACHE_DIR)


define mount_os_fs
	sudo mount -o bind /dev $(tmp_build_dir)/dev
	sudo mount -o bind /dev/pts $(tmp_build_dir)/dev/pts
	sudo mount -t proc /proc $(tmp_build_dir)/proc
	sudo mount -t sysfs /sys $(tmp_build_dir)/sys
	@echo "mount成功"
endef

define umount_os_fs
	
	-@sudo umount $(tmp_build_dir)/dev/pts
	-@sudo umount $(tmp_build_dir)/dev
	-@sudo umount $(tmp_build_dir)/proc
	-@sudo umount $(tmp_build_dir)/sys
	@echo "unmount成功"
endef

$(tmp_build_dir): $(CACHE_DIR)

	sudo debootstrap  --cache-dir=$(CACHE_DIR) --include=$(INCLUDE_PACKGE) --foreign --arch $(ARCH) stable $(tmp_build_dir) $(repository_URL) 

	sudo cp /usr/bin/qemu-aarch64-static $(tmp_build_dir)/usr/bin
	

build: $(tmp_build_dir)

	$(call mount_os_fs)
	sudo chroot $(tmp_build_dir) debootstrap/debootstrap  --second-stage
	$(call umount_os_fs)
	sudo chroot $(tmp_build_dir) passwd
	echo "MaineCoon" | sudo tee $(tmp_build_dir)/etc/hostname

	sudo mv $(tmp_build_dir)/* $(OUT)
	sudo rm -rf $(OUT)/bin/qemu-aarch64-static
	sudo rm -rf $(tmp_build_dir)



clean:
	$(call umount_os_fs)
	sudo rm -rf $(tmp_build_dir)
	sudo rm -rf $(OUT)