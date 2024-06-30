# gnumake使用指南

## Makefile的基本规则

- 当 TARGET 比它的任何一个DEPENDENCES旧时，TARGET会被执行

- 当 TARGET 没有命令或者依赖，而且不是一个存在的文件名，TARGET总会被认为是最新的。

## FORCE 

