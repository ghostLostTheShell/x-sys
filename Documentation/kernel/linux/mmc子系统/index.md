# MMC子系统

    linux kernel 使用MMC 子系统统一管理MMC、SD、SDIO等设备。

## 概念

### MMC(MultiMediaCard)

    MMC是一种用于固态非易失性存储的内存卡（memory card）规范，定义了诸如卡的形态、尺寸、容量、电气信号、和主机之间的通信协议等方方面面的内容。从产业化的角度看，这些存储介质一般集成在一个独立的外部模块中（卡、WIFI模组等），通过物理总线和mmc主机控制器、CPU连接。也就是说，WiFi模组也可以模拟为MMC设备。

    从1997年MMC规范发布至今，基于不同的考量（物理尺寸、电压范围、管脚数量、最大容量、数据位宽、clock频率、安全特性、是否支持SPI mode、是否支持DDR mode、等等），进化出了MMC、SD、microSD、SDIO、eMMC等不同的规范


