# rk808 i2c 通信调试
rk808采用 smbus 驱动与sco进行交互

## 调试追踪

参数：

client:struct i2c_client
command = 0x02

- i2c_smbus_read_byte_data(client, command)

  data: union i2c_smbus_data
	status: int
  adapter = client->adapter
  addr = 0x1b[client->addr]
  
  status = i2c_smbus_xfer(client->adapter, client->addr, client->flags,
				I2C_SMBUS_READ, command,
				I2C_SMBUS_BYTE_DATA, &data);
