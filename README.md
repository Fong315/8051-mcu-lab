# 51 单片机实验课 · 8051 MCU Lab

从闪烁两盏 LED 开始，逐步学会按键输入、中断、串口、传感器和电机控制。最后把这些模块组合成一个能显示温湿度、控制风扇和照明的智能家居小项目。

**30 Keil C51 projects for the AT89C52** covering GPIO, timers, interrupts, UART, ESP8266 TCP, I²C, DHT11 and motor control. Original lesson numbers are preserved. Bring your own Keil startup file. Ten projects also need the matching OLED driver and fonts.

## 第一次实验

1. 按下文补入启动文件，在 Keil 中打开 [2LED/mcu51.uvproj](2LED/mcu51.uvproj)。
2. 打开 [main.c](2LED/main.c)，找出 LED2 和 LED4 对应的 P1.1、P1.3。先核对自己的开发板接线。
3. 观察循环中两次取反和一次延时。预测把第二次取反注释掉会发生什么，再在实验板上验证。延时代码按 11.0592 MHz 标注，请核对实际晶振。

## 从现象找代码

| 实验目标 | 阅读入口 | 观察点 |
| --- | --- | --- |
| 按键与中断 | [输入检测](3.2输入检测/main.c) · [外部中断](4.2外部中断/main.c) | 按键状态在哪里被读取？ |
| 定时触发 | [定时器 0](5.2定时器0/main.c) · [定时器 1](5.3定时器1/main.c) | 比较寄存器和中断入口 |
| 串口回环 | [收一个字节再发回](6.4串口回环/main.c) | 发送字节 0x41，检查返回值 |
| Wi-Fi 与 TCP | [ESP8266 收发](8.4ESP8266TCP接收/main.c) | 区分加入网络和建立 TCP 连接 |
| I²C 与显示 | [IIC 驱动](9.2IIC驱动代码) · [OLED 移植](9.3OLED移植) | 找出起始条件和应答位 |
| 温湿度采集 | [DHT11](10.3DHT11代码_代码优化) | 跟踪读取结果及错误分支 |
| 电机实验 | [直流电机](11.2直流电机) · [舵机](11.4舵机) · [步进电机](11.5步进电机) | 对比占空比和步进时序 |
| 综合项目 | [智能家居](12智能家居小项目/main.c) · [引脚定义](12智能家居小项目/main.h) | 从串口接收到 PWM 输出 |

## 准备工程

使用 Python 3.10 或更新版本在仓库根目录运行脚本，无需安装 Python 依赖。示例路径请换成本机路径。省略 `--apply` 可预览数量。脚本不会覆盖已有文件。

**有本课程同版资料**时，指定包含 2LED 等文件夹的「代码」目录。只复制与清单 SHA-256 一致的启动文件、OLED 驱动和字库。

```sh
python tools/restore_local.py "D:/51单片机教学篇/代码" --apply
python tools/check_projects.py
```

**只有 Keil C51** 时，请使用自己安装的标准启动文件。以下命令将它复制到各课目录。先从不依赖 OLED 的 20 个工程入手。

```sh
python tools/add_startup.py "C:/Keil_v5/C51/LIB/STARTUP.A51" --apply
python tools/check_projects.py
```

9.3 和第 10 至 12 章另需匹配的 OLED/oled.c、oled.h 和 oledfont.h。中文显示依赖配套字模的顺序。检查脚本逐项显示工程文件引用和本地头文件缺项。标记 OK 表示静态路径检查通过，未验证编译、链接或实板效果。中文注释如出现乱码，请以 GBK 打开源码。

### 如何确认依赖已补齐

在仓库根目录运行 `python tools/check_projects.py --strict`。默认检查允许缺少已列入本地清单的依赖，遇到意外缺失的文件会报错。严格模式下，只要仍有检查项缺失就会返回非零退出码。它不能替代编译和实板验证。

## 智能家居串口练习

打开[串口绘图工具](https://fong315.github.io/serial-log-plotter/)，点击「51 智能家居」可预览模拟曲线。接上实板后，把串口助手里连续几行 `H:55% T:24C` 粘贴进去，切换 H 和 T 观察变化。横轴表示日志行号。

在串口工具中选择 HEX 发送，每次只发一个字节。字符“1”的编码为 0x31，与控制字节 0x01 不同。

| 字节 | 代码行为 |
| --- | --- |
| 01 / 02 | 将 LED2 对应引脚置低 / 置高 |
| 03 / 04 | 风扇档位加一 / 减一，范围 0 至 10 |

第 8 章使用 YOUR_SSID、YOUR_PASSWORD、192.0.2.1 等示例值。仅在本地替换，勿提交网络凭据。

## 授权范围

课程原创代码和仓库工具采用 [MIT](LICENSE)。厂商 9.1 例程、Keil 启动代码、第三方显示驱动与字库、配套软件和课件未收录。自行补入的文件遵循各自原许可。工程保留原课程序号，因此编号有间隔。
