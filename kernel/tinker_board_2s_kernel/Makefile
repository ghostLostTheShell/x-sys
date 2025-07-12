root=$(shell pwd)
#源码位置
src=$(root)/src


fetch-src: $(src)
	echo "--ok"

make: fetch-src
	make -C $(src) distclean && \
	make -C $(src) tinker_board_2_defconfig && \
	make -C $(src) -j12

install:
	@cp $(src)/arch/arm64/boot/Image $(bootfs)/
	@cp $(src)/arch/arm64/boot/dts/rockchip/rk3399-tinker_board_2.dtb $(bootfs)/

%:

	make -C $(src) $@