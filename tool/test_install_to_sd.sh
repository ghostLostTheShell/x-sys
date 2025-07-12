#!/bin/bash
# set -e
# sudo parted -s /dev/mmcblk0 mklabel gpt
# sudo parted -s -a minimal /dev/mmcblk0 mkpart uboot  16384s 24575s
# sudo parted -s -a minimal /dev/mmcblk0 mkpart trust 24576s 32767s
# sudo parted -s -a minimal /dev/mmcblk0 mkpart rootfs ext4 32768s 5G
# sudo mkfs.ext4 /dev/mmcblk0p3
# set +e
# sudo dd if=out/idbloader.img of=/dev/mmcblk0 seek=64
# sudo dd if=out/u-boot.itb of=/dev/mmcblk0 seek=16384


##rootfs
set -e
sudo mount /dev/mmcblk0p3 /mnt/tmp/
set +e

# sudo cp -pr out/rootfs/*  /mnt/tmp/
sudo cp -pr out/bootfs/*  /mnt/tmp/boot

sudo du --max-depth=1 /mnt/tmp/ -h
sudo sync
sudo umount  /mnt/tmp/


## 安装模块
# echo "安装模块"
# set -e
# sudo make modules_install@kernel 
# set +e
# sudo mount /dev/mmcblk0p3 /mnt/tmp/
# sudo rm -rf /mnt/tmp/lib/modules
# sudo cp -r out/rootfs/lib/modules/ /mnt/tmp/lib
# sudo umount  /mnt/tmp/
