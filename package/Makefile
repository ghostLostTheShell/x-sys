
package-$(CONFIG_BUSYBOX)+=busybox

install@$(package-y):
	
	@echo $(subst install@, "", $@)

menuconfig@$(package-y):

clean@$(package-y):

#安装软件包到rootfs
package-install: install@$(package-y)

	@echo install $^

package-help:
	echo package-help