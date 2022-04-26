#!/bin/python

import argparse
import os
from pathlib import Path
import sys


parser = argparse.ArgumentParser(description='用于创建ramdisk')
parser.add_argument('-O', "--out", help='输出目录', default="./out")
parser.add_argument('-S', "--source", help='源目录', default="./")
parser.add_argument('-s', "--size", help='ramdisk 的大小单位为MB', default="./")

a = os.system("lsb_release  -a")

args = parser.parse_args()
size=args.size
out_path = Path(args.out)
source_path = Path(args.source)
rootfs_ext4 = out_path / "rootfs.ext4"
ramdisk_gz =  out_path / "ramdisk.gz"
ramdisk_img = out_path / "ramdisk.img"

mount_dir = out_path / "ramdisk_tmpfs"

if not mount_dir.exists():
  mount_dir.mkdir()
  

code = os.system(f"dd if=/dev/zero of={str(rootfs_ext4)} bs=1M  count={size}")

if code != 0:
  sys.exit(-1)

code = os.system(f"mount -t ext4 {str(rootfs_ext4)} {str(mount_dir)} -o loop")

if code != 0:
  sys.exit(-1)

code = os.system(f"cp -raf {str(source_path)}/*  {str(mount_dir)}")
os.system(f"umount {str(mount_dir)}")

if code != 0:
  sys.exit(-1)

code = os.system(f"gzip --best -c {str(mount_dir)} > {str(ramdisk_gz)}")

if code != 0:
  sys.exit(-1)

code = os.system("mkimage -n \"ramdisk\" -A arm -O linux -T ramdisk -C gzip -d "
                  f"{str(ramdisk_gz)} {ramdisk_img}")

if code != 0:
  sys.exit(-1)

sys.exit(0)