# 从extx4中加载

ext4load mmc 1:3 0x30007FC0 Image 加载内核到内存 boot.img

ext4load mmc 1:3 0x32000000 rk3399-tinker_board_2.dtb 加载dtb到内存

#bootargs=noinitrd root=/dev/mtdblock3 init=/linuxrc console=ttySAC0,115200 rootfstype=yaffs2 rw mem=64M
booti 0x30007FC0 - 0x32000000