# 关于在board_init_r中调用log_debug造成死循环的分析

## 环境

uboot 2022.07

## 现象
  调用 log 模块的API会造成死循环

## 推断

1. 由于调用board_init_r 前会清掉BSS段,推断由于 log 模块没有初始化造成的。
   可能是LOG模块的BUG



   解决方法：
	 	
		禁用 SPL TPL 使用 LOG模块

		结果： PASS



## 分析问题需要的知识

1. gd_flags

    ```c
		enum gd_flags {
		/**
		 * @GD_FLG_RELOC: code was relocated to RAM
		*/
		GD_FLG_RELOC = 0x00001,
		/**
		 * @GD_FLG_DEVINIT: devices have been initialized
		*/
		GD_FLG_DEVINIT = 0x00002,
		/**
		 * @GD_FLG_SILENT: silent mode
		*/
		GD_FLG_SILENT = 0x00004,
		/**
		 * @GD_FLG_POSTFAIL: critical POST test failed
		*/
		GD_FLG_POSTFAIL = 0x00008,
		/**
		 * @GD_FLG_POSTSTOP: POST sequence aborted
		*/
		GD_FLG_POSTSTOP = 0x00010,
		/**
		 * @GD_FLG_LOGINIT: log Buffer has been initialized
		*/
		GD_FLG_LOGINIT = 0x00020,
		/**
		 * @GD_FLG_DISABLE_CONSOLE: disable console (in & out)
		*/
		GD_FLG_DISABLE_CONSOLE = 0x00040,
		/**
		 * @GD_FLG_ENV_READY: environment imported into hash table
		*/
		GD_FLG_ENV_READY = 0x00080,
		/**
		 * @GD_FLG_SERIAL_READY: pre-relocation serial console ready
		*/
		GD_FLG_SERIAL_READY = 0x00100,
		/**
		 * @GD_FLG_FULL_MALLOC_INIT: full malloc() is ready
		*/
		GD_FLG_FULL_MALLOC_INIT = 0x00200,
		/**
		 * @GD_FLG_SPL_INIT: spl_init() has been called
		*/
		GD_FLG_SPL_INIT = 0x00400,
		/**
		 * @GD_FLG_SKIP_RELOC: don't relocate
		*/
		GD_FLG_SKIP_RELOC = 0x00800,
		/**
		 * @GD_FLG_RECORD: record console
		*/
		GD_FLG_RECORD = 0x01000,
		/**
		 * @GD_FLG_RECORD_OVF: record console overflow
		*/
		GD_FLG_RECORD_OVF = 0x02000,
		/**
		 * @GD_FLG_ENV_DEFAULT: default variable flag
		*/
		GD_FLG_ENV_DEFAULT = 0x04000,
		/**
		 * @GD_FLG_SPL_EARLY_INIT: early SPL initialization is done
		*/
		GD_FLG_SPL_EARLY_INIT = 0x08000,
		/**
		 * @GD_FLG_LOG_READY: log system is ready for use
		*/
		GD_FLG_LOG_READY = 0x10000,
		/**
		 * @GD_FLG_WDT_READY: watchdog is ready for use
		*/
		GD_FLG_WDT_READY = 0x20000,
		/**
		 * @GD_FLG_SKIP_LL_INIT: don't perform low-level initialization
		*/
		GD_FLG_SKIP_LL_INIT = 0x40000,
		/**
		 * @GD_FLG_SMP_READY: SMP initialization is complete
		*/
		GD_FLG_SMP_READY = 0x80000,
		};

    ```



