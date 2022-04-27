# 构建busybox
cwd=$(shell pwd)

src=$(cwd)/src
out=$(cwd)/out
build_dir=$(cwd)/build

ifdef O
out=$(O)
endif

out=$(cwd)/out

# 拉取源码

fetch-src:

	ln -s ../../../../source-lib/busybox  src

$(src): fetch-src


$(out_dir) $(build_dir):
	mkdir $(@)

clean:
	rm $(src)
	rm -rf $(build_dir)

build: $(src) $(out_dir) $(build_dir)


install:


menuconfig: $(src) $(build_dir)

	make -C $(src) CROSS_COMPILE=$(CROSS_COMPILE) ARCH=$(ARCH) O=$(build_dir) menuconfig

