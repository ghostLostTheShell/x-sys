#


## 1. `__attribute__((section))`

__attribute__((section("xxx"))) 允许你强制某个变量或函数被放入特定段，然后结合链接脚本，精准控制物理地址。

用例

1. 定义结构体和段宏

    ```c
    // module.h
    #ifndef MODULE_H
    #define MODULE_H

    typedef void (*module_func_t)(void);

    typedef struct {
        const char *name;
        module_func_t init;
    } module_entry_t;

    // 将模块项放入名为 .mod_table 的段中
    #define REGISTER_MODULE(_name, _func) \
        static const module_entry_t _mod_##_name __attribute__((section(".mod_table"), used)) = { \
            .name = #_name, \
            .init = _func \
        };

    #endif

    ```

2. 编写多个模块并注册它们

    ```c
    // module_a.c
    #include "module.h"
    #include <stdio.h>

    static void init_A(void) {
        printf("Initializing Module A\n");
    }

    REGISTER_MODULE(ModuleA, init_A)

    ```
    ---

    ```c
    // module_b.c
    #include "module.h"
    #include <stdio.h>

    static void init_B(void) {
        printf("Initializing Module B\n");
    }

    REGISTER_MODULE(ModuleB, init_B)

    ```
    ---

3. 在主程序中扫描 .mod_table 段并调用所有注册的模块

    ```c
    // main.c
    #include "module.h"
    #include <stdio.h>

    // 声明段的起止地址（链接器提供）
    extern const module_entry_t __start_mod_table[];
    extern const module_entry_t __stop_mod_table[];

    int main(void) {
        const module_entry_t *mod;

        printf("🚀 Auto-registration system started\n");

        for (mod = __start_mod_table; mod < __stop_mod_table; mod++) {
            printf("Calling module: %s\n", mod->name);
            mod->init();
        }

        return 0;
    }
    ```

4. 链接脚本（关键）

    ```ld
    SECTIONS {
        . = ALIGN(4);
        .mod_table :
        {
            __start_mod_table = .;
            KEEP(*(.mod_table))
            __stop_mod_table = .;
        }
    }

    ```

    |-xx-|-xx-|
    |--|--|
    |*()|	表示来自所有对象文件的这些段内容|
    |SORT(...)|	对这些段进行按名字（或地址）排序，确保命令注册顺序一致|
    |KEEP(...)|	告诉链接器：即使这些段没有被显式引用，也不要优化掉它们！|



5. 编译指令（使用 GCC）

    ```bash
    gcc -c main.c module_a.c module_b.c
    gcc -o auto_register main.o module_a.o module_b.o -Wl,-Tlink.ld
    #-T <脚本文件>：指定 LD 脚本。
    #-Map <映射文件>：生成内存映射文件，用于调试。
    ```