## 

TPL(Tertiary Program Loader)

## TPL 编译

## TPL编译生成的文件

TPL 生成的文件保存在tpl文件夹中
| 文件 | 说明 |
|---|---|
|u-boot-tpl|初步链接后得到的spl文件|
|u-boot-tpl-nodtb.bin|在u-boot-spl的基础上，经过objcopy去除符号表信息之后的可执行程序|
|u-boot-tpl.bin|在不需要dtb的情况下，直接由u-boot-spl-nodtb.bin复制而来，也就是编译spl的最终目标|
|u-boot-tpl-rockchip.bin||
|u-boot-spl.lds|spl的连接脚本|
|u-boot-spl.map|连接之后的符号表文件|
|u-boot-spl.cfg|由spl配置生成的文件|

## 修改的配置项

* CONFIG_SUPPORT_TPL # 在kconfig 里开启

* CONFIG_TPL #在kconfig 里开启

* CONFIG_TPL_BUILD  # 不知道那里配置的，好像是开启上面的两个就可以了

---
## **dtb编译分析**

### 配置

* CONFIG_DEFAULT_DEVICE_TREE 
  
  配置编译的设备树


### scripts/Makefile.spl

  这个配置是配置SPL或TPl的


### 编译配置

  **scripts/Makefile.lib**

  ```makefile
  quiet_cmd_dtc = DTC     $@
  cmd_dtc = mkdir -p $(dir ${dtc-tmp}) ; \
    #追加 include "$(u_boot_dtsi) 
    (cat $<; $(if $(u_boot_dtsi),echo '$(pound)include "$(u_boot_dtsi)"')) > $(pre-tmp); \
    $(foreach f,$(subst $(quote),,$(CONFIG_DEVICE_TREE_INCLUDES)), \
      echo '$(pound)include "$(f)"' >> $(pre-tmp);) \
    $(HOSTCC) -E $(dtc_cpp_flags) -x assembler-with-cpp -o $(dtc-tmp) $(pre-tmp) ; \
    $(DTC) -O dtb -o $@ -b 0 \
      -i $(dir $<) $(DTC_FLAGS) \
      -d $(depfile).dtc.tmp $(dtc-tmp) || \
      (echo "Check $(shell pwd)/$(pre-tmp) for errors" && false) \
      ; \
    sed "s:$(pre-tmp):$(<):" $(depfile).pre.tmp $(depfile).dtc.tmp > $(depfile)

  #编译dtb
  $(obj)/%.dtb: $(src)/%.dts FORCE
    $(call if_changed_dep,dtc)

  ```

  > 追加的dtsi 的命名为 要编译的文件名称 + -u-boot.dtsi



  **dts/makefile**
  
  这里是生成dtb的

  ```makefile
  ifeq ($(CONFIG_OF_DTB_PROPS_REMOVE),y)
  $(obj)/dt.dtb: $(DTB) $(objtree)/tools/fdtgrep FORCE
    $(call if_changed,fdt_rm_props)
  else
  # 编译dts
  #
  $(obj)/dt.dtb: $(DTB) FORCE
    $(call if_changed,shipped)
  endif
  ```

  **scripts/Makefile.spl**

  ```makefile
  
  #生成 TPL 到 tpl/dts/dt-tpl.dtb
  $(obj)/dts/dt-$(SPL_NAME).dtb: dts/dt.dtb
	  $(Q)$(MAKE) $(build)=$(obj)/dts spl_dtbs

  # 复制 tpl/dts/dt-tpl.dtb 为 tpl/u-boot-tpl.dtb
  $(obj)/$(SPL_BIN).dtb: $(obj)/dts/dt-$(SPL_NAME).dtb FORCE
    $(call if_changed,copy)

  ```


## 添加 tinker_board_2s-u-boot.dtsi

```

```