#

# 空语句
:

``bash
:
``
## 合并输出 

```bash
( cat test1.txt; echo "newline\n" ) >  test2.txt

# 获取 arch/arm/dts/rk3399-evb.dts 的内容, 并追加 #include "rk3399-evb-u-boot.dtsi 报错为 new.dts
(cat arch/arm/dts/rk3399-evb.dts; echo '#include "rk3399-evb-u-boot.dtsi"') > new.dts

```