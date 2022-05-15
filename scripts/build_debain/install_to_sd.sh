#!/bin/bash



sudo dd if=out/idbloader.img of=/dev/mmcblk0 seek=64
sudo dd if=out/uboot.img of=/dev/mmcblk0 seek=16384

##bootfs
set -e
sudo mount /dev/mmcblk0p3 /mnt/tmp/
set +e
sudo rm -rf /mnt/tmp/*
sudo cp -a out/bootfs/*  /mnt/tmp/  

sudo umount  /mnt/tmp/

##rootfs
set -e
sudo mount /dev/mmcblk0p4 /mnt/tmp/
set +e
sudo rm -rf /mnt/tmp/*
sudo cp -a out/rootfs/*  /mnt/tmp/  

sudo umount  /mnt/tmp/