# 从extx4中加载

ext4load mmc 1:3 0x48080000 Image 加载内核到内存 boot.img

ext4load mmc 1:3 0x48000000 rk3399-tinker_board_2.dtb 加载dtb到内存 rk3399-evb.dtb

setenv bootargs earlycon=uart8250,mmio32,0xff1a0000 swiotlb=1 console=ttyS2,115200 root=/dev/mmcblk1p3 rw init=/linuxrc rootfstype=ext4
booti 0x48080000 - 0x48000000