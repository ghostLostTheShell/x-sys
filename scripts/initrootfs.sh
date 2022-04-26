#!/bin/sh
# 初始化rootfs

set -e

mkdir -p ${1}/proc
mkdir -p ${1}/sys
mkdir -p ${1}/tmp
mkdir -p ${1}/root
mkdir -p ${1}/var
mkdir -p ${1}/mnt
mkdir -p ${1}/etc
mkdir -p ${1}/dev

mkdir -p ${1}/lib
mknod ${1}/dev/tty1 c 4 1
mknod ${1}/dev/tty2 c 4 2
mknod ${1}/dev/tty3 c 4 3
mknod ${1}/dev/tty4 c 4 4
mknod ${1}/dev/console c 5 1
mknod ${1}/dev/null c 1 3