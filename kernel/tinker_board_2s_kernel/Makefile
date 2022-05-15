root=$(shell pwd)
#源码位置
src=$(root)/src


fetch-src: $(src)
	echo "--ok"

make: fetch-src
	export COMPILE_PATH=/home/junjie/app/gcc-linaro-6.3.1-2017.05-x86_64_aarch64-linux-gnu && \
	export CROSS_COMPILE=$(COMPILE_PATH)/bin/aarch64-linux-gnu- && \
	make -C $(src) distclean && \
	make -C $(src) tinker2_defconfig && \
	make -C $(src) -j12

%:

	make -C $(src) $@