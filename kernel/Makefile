kernel_cwd=$(project_root)/kernel

kernel-$(CONFIG_TINKER_BOARD_2S_KERNEL)+=tinker_board_2s_kernel
kernel-$(CONFIG_LINUX_KERNEL)+=linux


kernel@%:
	
	@if [ "$(kernel-y)" == "" ]; then echo "未选择编译的内核"; exit 1 ; fi
	@make -C $(kernel_cwd)/$(kernel-y) $(subst kernel@, , $@ )

kernel@make:

	@if [ "$(kernel-y)" == "" ]; then echo "未选择编译的内核"; exit 1 ; fi
	make -C $(kernel_cwd)/$(kernel-y) make


# kernel@clean:

# 	@ echo 不是 $@

kernel@dtb:
