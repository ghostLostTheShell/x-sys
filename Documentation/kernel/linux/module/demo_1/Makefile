obj-m += demo_module.o
KERNELDIR:=/usr/src/linux-headers-5.10.0-19-amd64
all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean