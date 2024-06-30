# EMMC

 embedded MultiMedia Card


## **MMC总线 dts SPEED相关属性配置**

| 属性 | 最大总线带宽 MB/s | 最大时钟频率MHz | 工作电压V |
| ---- | ---- | ---- | ---- |
| cap-sd-highspeed | 25 | 50 | 3.3 |
| sd-uhs-sdr12 | 12.5 | 25 | 1.8 |
| sd-uhs-sdr25 | 25 | 50 | 1.8 |
| sd-uhs-sdr50 | 50 | 100 | 1.8 |
| sd-uhs-sdr104 | 104 | 208 | 1.8 |
| sd-uhs-ddr50 | 50 | 50 | 1.8 |
| mmc-ddr-1_8v | 104 | 52 | 1.8 |
| mmc-ddr-1_2v | 104 | 52 | 1.2 |
| mmc-hs200-1_8v | 200 | 200 | 1.8 |
| mmc-hs200-1_2v | 200 | 200 | 1.2 |
| mmc-hs400-1_8v | 400 | 200 | 1.8 |
| mmc-hs400-1_2v | 400 | 200 | 1.2 |

- max-frequency mmc总线最大时钟频率

- bus-width mmc总线位宽，常用值：8

- no-1-8-v 该属性表示系统不支持1.8v MMC设备

- cap-power-off-card 该属性表示关闭电源很安全

- keep-power-in-suspend 该属性表示MMC设备待机时不掉电

- cd-gpios 该属性表示使用gpio作为热插拔探测引脚

- broken-cd 该属性表示没有热插拔探测引脚，使用轮询检测

- non-removable 该属性表示不需要热插拔探测功能，设备一直存在(比如eMMC)


