# i2c指南

## module_i2c_driver


## i2c 从设备的添加

### rk3399-i2c 流程

- rk3x_i2c_probe

  i2c: struct rk3x_i2c
  adapter = i2c->adap: 

  - i2c_add_adapter(adapter)


    - i2c_register_adapter(adapter)

      - of_i2c_register_devices(adapter)


