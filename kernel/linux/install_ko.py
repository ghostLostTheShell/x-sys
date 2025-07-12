#!/bin/python
"""安装ko模块文件到rootfs"""
import argparse
import os
from os import path


parser = argparse.ArgumentParser(description='用于创建ramdisk')
parser.add_argument('-o', "--out", help='输出目录', default="./out")
parser.add_argument('-s', "--source", help='源目录', default="./")

args = parser.parse_args()

out = args.out


source = args.source
if not source.endswith("/"):
    source = source + "/"



for curDir, dirs, files in os.walk(source):
    for file in files:
        if file.endswith(".ko"):
            target = path.join(curDir, file)
            to = path.join(out, target.replace(source, ""))
            # print(f"install -p -g root -o root {target} {to}")
            os.system(f"install -p -D -g root -o root {target} {to}") 

