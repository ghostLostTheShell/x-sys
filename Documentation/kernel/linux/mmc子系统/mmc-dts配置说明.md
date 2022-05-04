# mmc-dts配置说明

1. clock-frequency = <150000000>

    此配置设置 SD 卡的运行频率，虽然设置为 150M，但是还要根据 SD 卡的不同模式进行调整。 这部分不需要用户关心，实际运行频率和模块的关系软件会关联。最大不超过 150MHz。

2. clock-freq-min-max = <400000 150000000>

    此配置设置 SD 卡的运行频率范围。默认不需要调整。

3. supports-sd

    此配置标识此插槽为 SD 卡功能，为必须添加项。否则无法初始化 SD 卡。

4. bus-width = <4>;

    此配置标识需要使用 SD 卡的线宽。SD 卡最大支持 4 线模式，如果不配置就模式使用 1 线模 式。另外，这个位只支持的数值为 1，4，配置其他数值会认为是非法数值，强制按照 1 线模式进行使用。

5. cap-mmc-highspeed; cap-sd-highspeed;

    此配置为标识此卡槽支持 highspeed 的 SD 卡。 如果不配置，表示不支持 highspeed 的 SD卡。

6. sd-uhs-sdr104;

    此配置为标识此卡槽支持 UHS-I 的 SD 卡。如果不配置，表示不支持 UHS-I 的 SD 卡。 但需要注意，如果要支持这种模式的卡，需要 SD 卡的 IO 电压供电可以在 3.3V 和 1.8v 进行切换。并且需要引用 vqmmc-supply 到实际板级的控制电源，例如 vqmmc-supply = <&vcc_sd>。

7. pinctrl-names = "default";

8. pinctrl-0 = <&sdmmc_clk &sdmmc_cmd &sdmmc_cd &sdmmc_bus4>

    配置 SD 卡电路的 IOMUX 功能，为必须配置项。

9. vmmc-supply = <&vcc_sd>;

10. vqmmc-supply = <&vccio_sd>;

11. broken-cd

    表示没有热插拔探测引脚，使用轮询检测

12. cd-gpios

    使用gpio管脚作为热插拔探测引脚

13. non-removable

    表示不能进行热插拔，设备一直连接(比如eMMC)