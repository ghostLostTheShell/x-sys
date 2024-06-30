
## ARM32

1. bootz

  bootz 用于加载 zImage

## ARM64

! ARM64 只支持 booti
# 从extx4中加载

ext4load mmc 1:3 0x48080000 /boot/Image 加载内核到内存 boot.img

ext4load mmc 1:3 0x48000000 /boot/rk3399-morepork.dtb 加载dtb到内存 rk3399-evb.dtb

setenv bootargs earlycon=uart8250,mmio32,0xff1a0000 swiotlb=1 console=ttyS2,115200 root=/dev/mmcblk1p3 rw init=/sbin/init rootfstype=ext4 rootwait
booti 0x48080000 - 0x48000000