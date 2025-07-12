
```txt
70+"run distro_bootcmd\0" \
71+"boot_linux=" \
72+"ext4load mmc 1:3 0x48080000 /boot/Image;" \
73+"ext4load mmc 1:3 0x48000000 /boot/rk3399-morepork.dtb;" \
74+"setenv bootargs earlycon=uart8250,mmio32,0xff1a0000 swiotlb=1 console=ttyS2,115200 root=/dev/mmcblk1p3 rw init=/sbin/init rootfstype=ext4 rootwait;" \
75+"70+booti 0x48080000 - 0x48000000\0"
```