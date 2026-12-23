# 矩阵键盘与 OLED 计算器 · Matrix keypad and OLED calculator

[中文](#中文) · [English](#english)　`Calculator15 · K030`

## 中文

主循环分开调用 KeyCtrl 和 Display。按键分支管理操作数、运算符和退格，显示分支刷新 OLED。再测试 1.5 + 2.25，预期为 3.75。输入 12.3 后退格并补入 4，观察是否得到 12.4。

### 工程与硬件

- 目标芯片  `STC32G12K128 Series`
- 开发工具  Keil µVision · STC32G · `Target 1`
- 工程文件  [keyborad.uvproj](keyborad.uvproj)
- 源码入口  [main.c](main.c)
- 相关源码  [UART.c](UART.c) · [keyborad.c](keyborad.c) · [oled.c](oled.c) · [delay.c](delay.c)

| 定义位置 | 引脚、外设与速率定义（节选） |
| --- | --- |
| [UART.h](UART.h) | `BRT2 = 115200`, `BRT1 = 115200` |
| [oled.h](oled.h) | `OLED_CS = P2^0`, `OLED_RST = P2^2`, `OLED_DC = P2^1`, `OLED_SCL = P2^5`, `OLED_SDIN = P2^3` |

以上是当前文件中的定义。板上接线和实际启用的通道还取决于目标配置及条件编译。

### 代码导读

- 入口调用节选  `GPIO_config` → `UART1_config` → `Keyborad_GPIO_config` → `OLED_Init` → `OLED_Clear` → `KeyCtrl` → `Display`

### 编译与验证

打开上方工程文件，在 µVision 中核对器件、时钟和头文件搜索路径。选择原目标，执行 `Rebuild all target files`，先查看构建日志。 如需烧录，按实际器件核实下载工具与生成的 HEX，避免把工程中的兼容器件名当作实物型号。

先测试单个数字和清除，再试 12 + 3。若本版已实现结果状态，核对能否显示 15 并开始下一次输入。

### 版本与限制

- 与 `Calculator14` 对照，入口文件内容有变化，部分初始化和调用名称沿用前版。
- 本说明来自静态源码检查，未重新编译或烧录。

---

## English

The main loop calls KeyCtrl and Display separately. Key handling manages operands, operators and deletion while the display path redraws the OLED. Try 1.5 + 2.25 and expect 3.75. Type 12.3, delete the last digit and enter 4 to check for 12.4.

### Project and hardware

- Device  `STC32G12K128 Series`
- Tools  Keil µVision · STC32G · `Target 1`
- Project file  [keyborad.uvproj](keyborad.uvproj)
- Source entry  [main.c](main.c)
- Related files  [UART.c](UART.c) · [keyborad.c](keyborad.c) · [oled.c](oled.c) · [delay.c](delay.c)

| Source | Selected pin, peripheral and rate definitions |
| --- | --- |
| [UART.h](UART.h) | `BRT2 = 115200`, `BRT1 = 115200` |
| [oled.h](oled.h) | `OLED_CS = P2^0`, `OLED_RST = P2^2`, `OLED_DC = P2^1`, `OLED_SCL = P2^5`, `OLED_SDIN = P2^3` |

These are source definitions. Confirm board wiring and active channels against the target configuration and conditional compilation.

### Code guide

- Selected calls in source order  `GPIO_config` → `UART1_config` → `Keyborad_GPIO_config` → `OLED_Init` → `OLED_Clear` → `KeyCtrl` → `Display`

### Build and verification

Open the linked project in µVision. Check the device, clock and include paths. Select the original target, run `Rebuild all target files` and review the build log. Before programming, verify the physical chip, the required programming tool and the generated HEX. A compatible target name may differ from the actual device.

Start with a digit and clear. Try 12 + 3 if this revision handles results. Check for 15 and verify that a new entry can start.

### Revision notes and limitations

- Compared with `Calculator14`, entry source content differs while some setup and call names carry over.
- Reviewed from source. No fresh build or hardware programming was performed.
