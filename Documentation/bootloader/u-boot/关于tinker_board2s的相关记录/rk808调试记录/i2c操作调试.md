# 

## 读取调试

reg=2: rk808 的寄存器
data: 读取寄存器保存的值
len=1

- rk8xx_read(dev, reg,  &data, len)

  - dm_i2c_read(dev, reg, data, len);
  
  - rockchip_i2c_xfer()