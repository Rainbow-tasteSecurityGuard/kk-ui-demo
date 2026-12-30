# KK_UI 移植 Demo（ESP32 + SSD1306）

> **适用范围：ESP32（Arduino-ESP32）上的 KK_UI 移植后 Demo。**

本仓库是 [KK_UI](https://gitee.com/keysking/kk_ui) 官方标准 Demo 的 **ESP32 移植版本**：把 Gitee 原仓库 `skills/kk-ui-use/assets/kk-ui-demo/` 的应用、字模、图标原样搬过来，配上本仓库自写的 **ESP32 + SSD1306（I²C）驱动**，用 Arduino 工具链即可编译、烧录、实机运行。

- 开源上游（**KK_UI 原仓库**）：**https://gitee.com/keysking/kk_ui**
- 依赖的图形库上游（**KK_OLED 原仓库**）：**https://gitee.com/keysking/kk_oled**
- 上游许可证：MIT（Qingdao BaudDance Technology Co., Ltd.），本仓库保留原 [LICENSE](LICENSE)

---

## 适用范围（先看这个，不符就别直接烧）

| 项目 | 本仓库支持的取值 | 说明 |
|---|---|---|
| MCU | **ESP32 DevKit（ESP-WROOM-32 / ESP32-D0WDQ6）** | Arduino-ESP32 core 4.0.0 验证 |
| 构建 | **Arduino IDE / arduino-cli**（`.ino` + `src/`） | 非 PlatformIO，非 ESP-IDF |
| 屏幕 | **SSD1306，128×64，1 bit 单色** | 页式显存，水平寻址 |
| 总线 | **I²C，地址 0x3C，SDA=GPIO21，SCL=GPIO22** | 与其它设备共总线时先 `Wire.begin` 一次 |
| 按键 | **GPIO33 → 按键 → GND，内部上拉** | 单键；短按=DOWN，长按=OK |
| 刷新 | **阻塞 I²C** | IT / DMA 入口返回 `OLED_UNSUPPORTED` |

**不适用的场景**（需要自己改驱动/参数）：

- SH1106 等非 SSD1306 控制器（列偏移、初始化不同）
- 128×32、64×48 等非 128×64 分辨率（驱动常量 + KK_UI 布局都要改）
- SPI 接口 OLED（驱动只写了 I²C）
- STM32 / ESP-IDF 等非 Arduino 工程
- 三个独立按键（UP/DOWN/OK）的面板 —— 本移植用单键模拟，见「按键」一节

---

## 效果预览

以下动图来自官方 KK_UI 运行时 + KK_OLED 图形核心在 128×64 上的真实 framebuffer（原仓库 `assets/previews/`，随仓库一起同步）：

| 首页图标选择器 | 普通菜单与嵌套导航 |
|---|---|
| ![首页图标选择器](docs/previews/home.gif) | ![普通菜单与嵌套导航](docs/previews/menu.gif) |

| 整数编辑 | 布尔开关编辑 |
|---|---|
| ![整数编辑](docs/previews/integer_editor.gif) | ![布尔开关编辑](docs/previews/bool_editor.gif) |

| 只读信息页与滚动 | 全屏自定义页、波形与进度条 |
|---|---|
| ![只读信息页与滚动](docs/previews/info_page.gif) | ![全屏自定义页、波形与进度条](docs/previews/custom_page.gif) |

| 确认框与消息框 | Toast 提示 |
|---|---|
| ![确认框与消息框](docs/previews/dialogs.gif) | ![Toast 提示](docs/previews/toast.gif) |

| 条目隐藏、禁用与返回 |
|---|
| ![条目隐藏、禁用与返回](docs/previews/menu_states.gif) |

---

## To 人类

这个仓库是 **ESP32 上的 KK_UI 移植 Demo**，不是原仓库的 STM32 参考工程。你要做的事：

1. **确认硬件匹配**：ESP32 DevKit + SSD1306 128×64（I²C 0x3C）+ 一个按键接 GPIO33 与 GND。表里不匹配的硬件，先看下面的「适配到你的硬件」。
2. **打开工程**：用 Arduino IDE 打开 `kk-ui-demo.ino`，开发板选 **ESP32 Dev Module**（或你的 ESP32 开发板型号）。
3. **编译上传**：点上传；上传速度用 115200（921600 在部分 CH340 板子上会失败）。
4. **操作**：上电出现图标首页 → **短按**切换条目，**长按**进入/确认；菜单里选「返回」退回首页。
5. **看串口**（115200）：`OLED_Init: 0` 表示屏幕初始化成功；`KK_UI_Init` 返回 0 表示 UI 初始化成功。

如果你的屏或引脚不一样，把下面这段交给你的编程 Agent 即可改适配（不用重新设计 UI）：

> 这是 KK_UI 在 ESP32 上的移植 Demo：https://github.com/Rainbow-tasteSecurityGuard/kk-ui-demo
> 请把它适配到我的硬件：屏幕 <控制器型号> <分辨率>，I²C SDA=<引脚> SCL=<引脚>，<地址>；按键 <引脚>。
> 只改 `src/kk_oled_driver.cpp/.h` 和 `kk-ui-demo.ino` 的引脚/输入部分，不要改 KK_UI 运行时和 Demo 应用逻辑。

如果你的工程里**还没有** KK_OLED / KK_UI，想从零接入，请按上游原仓库 README 的「To 人类」让 Agent 做移植：

- **KK_UI 原仓库：https://gitee.com/keysking/kk_ui**
- **KK_OLED 原仓库：https://gitee.com/keysking/kk_oled**

> 原仓库给人类的指引（保持原文，供参考）：
>
> > 将 https://gitee.com/keysking/kk_oled 和 https://gitee.com/keysking/kk_ui 中所提供的 Skills 添加到当前工程。根据项目实际情况接入 KK_OLED 和 KK_UI，并制作kk_ui的演示Demo。
> >
> > 需要你帮我使用如下硬件：使用<IIC1（或者IIC2、SPI等）>，SDA引脚为<PB9>，SCL引脚为<PB8>，UP按键引脚为<PB7>, DOWN按键引脚为<PB6>，OK按键引脚为<PB5>

## To Agent

以下是本仓库（ESP32 移植 Demo）的接入建议，一切以用户的实际工程和命令为准：

1. **先确认目标工程现状**：读 `README.md`、`kk-ui-demo.ino`、`src/kk_oled_driver.cpp/.h`、`src/kk_ui_config.h`。本仓库已经是一份可编辑的项目副本，**不要用上游 Skill 资产覆盖或回退**它。
2. **可改的边界**：硬件相关只改 `src/kk_oled_driver.cpp/.h`（控制器、地址、初始化、寻址）和 `kk-ui-demo.ino`（引脚、按键映射、初始化顺序）；刷新模式在 `src/kk_ui_config.h`（当前 `KK_UI_REFRESH_BLOCKING`）。
3. **不要动的部分**：`src/kk_oled*.c/.h` 图形核心、`src/kk_ui*.c/.h` 运行时、`kk_ui_app.c/.h`、`kk_ui_fonts.c`、`kk_home_icons.h` 来自上游，只做用户明确要求的增量修改。应用与自定义页不得绕过 KK_UI 并行清屏或提交完整画面。
4. **输入约定**：本 Demo 是单键 —— 短按（<2 s）=`KK_UI_KEY_DOWN`，长按（≥2 s）=`KK_UI_KEY_OK`。目标硬件有三键（UP/DOWN/OK）或编码器时，把 `kk-ui-demo.ino` 的按键状态机替换为对应引脚/编码器，填 `KK_UI_Input.keys` / `encoder_delta`；不要在 KK_UI 里复制硬件驱动。
5. **跨平台/换屏/换尺寸**：按上游 Skill 流程处理，`kk-oled-port`（MCU/SDK/总线/控制器/分辨率）、`kk-ui-port`（构建/刷新/输入/128×64 以外的尺寸）、`kk-ui-use`（页面/菜单/事件/提示）、`kk-oled-font`（字模子集）。上游地址见下。
6. **分层验证，分开报告**：静态检查 / 编译 / 烧录 / 总线观测 / 实屏显示各算一层，不能用编译成功代替实屏通过。本仓库目前只完成**编译验证**，烧录和实屏请按目标硬件执行并明确标注。
7. **刷新能力如实声明**：阻塞刷新已实现；IT/DMA 入口返回 `OLED_UNSUPPORTED`。若目标平台需要异步，先确认外设/中断/DMA 能力，再改驱动和 `kk_ui_config.h`，不要用阻塞调用冒充。
8. **硬件驱动只此一处**：屏幕/总线差异都留在 `src/kk_oled_driver.*`；在 KK_UI 层改硬件属于越界。
9. **不要引入动态内存、额外帧缓冲或运行时控件树**：这是 KK_UI 的设计约束。

上游原仓库（**KK_UI**）：**https://gitee.com/keysking/kk_ui**　（依赖的 **KK_OLED**：https://gitee.com/keysking/kk_oled）

## 适配到你的硬件

| 你想换的 | 改哪里 |
|---|---|
| I²C 引脚 / 地址 | `kk-ui-demo.ino` 的 `PIN_I2C_SDA/SCL`、`src/kk_oled_driver.cpp` 的 `OLED_I2C_ADDR` |
| 按键引脚 / 三键 / 编码器 | `kk-ui-demo.ino` 的 `PIN_BTN` 与按键状态机；三键直接把 3 个引脚映射进 `KK_UI_Input.keys` |
| OLED 控制器（如 SH1106） | `src/kk_oled_driver.cpp` 的初始化序列、列偏移、寻址命令 |
| 分辨率（如 128×32） | `src/kk_oled_driver.h` 的 `OLED_PHYSICAL_*`、初始化里的 multiplex/COM 引脚，以及 `kk-ui-port` 要求的布局参数 |
| 异步刷新（IT/DMA） | 先确认平台能力，再实现驱动接口与 `kk_ui_config.h` |

---

## 本仓库做了什么（相对原仓库）

原仓库是 **Agent Skills + 平台无关 C 源码**，不提供 Arduino 库；内置 driver 只是 STM32 HAL + I2C1 + CH1116 的**参考实现**。本仓库在它的基础上补了 ESP32 侧移植：

| 层 | 来源 | 本仓库处理 |
|---|---|---|
| KK_UI 运行时 `src/kk_ui_*.c/.h` | 原仓库 `kk-ui-port/assets/kk-ui-runtime/` | 原样复制，**未改** |
| KK_OLED 图形核心 `src/kk_oled*.c/.h` | 原仓库 `kk-oled-port/assets/kk-oled-runtime/` | 原样复制，**未改** |
| Demo 应用 `kk_ui_app.c/.h`、字模 `kk_ui_fonts.c`、图标 `kk_home_icons.h` | 原仓库标准 Demo 资产 | 原样复制，**未改** |
| 驱动 `src/kk_oled_driver.cpp/.h` | 本仓库新增 | **ESP32 SSD1306 I²C 阻塞驱动**（替换 STM32/CH1116 参考实现） |
| `src/kk_ui_config.h` | 原仓库配置 | 仅把 `KK_UI_REFRESH_MODE` 改为 `KK_UI_REFRESH_BLOCKING` |
| `kk-ui-demo.ino` | 本仓库新增 | Arduino 入口：I2C + OLED_Init + KK_UI_Init + 主循环 |

---

## 目录

```text
kk-ui-demo/
  kk-ui-demo.ino          入口：I2C + OLED_Init + KK_UI_Init + 主循环
  README.md               本文件
  LICENSE                 上游 MIT 许可证
  src/
    kk_oled.* kk_ui.*     KK_OLED / KK_UI 运行时（上游源码）
    kk_oled_driver.cpp    ESP32 SSD1306 I2C 驱动（阻塞刷新，本仓库实现）
    kk_ui_app.c/.h        官方 Demo 应用（首页 4 入口 / 菜单 / 对话框 / Toast / 波形页）
    kk_ui_fonts.c         官方 Demo 字模
    kk_home_icons.h       首页图标
  docs/previews/*.gif     官方效果预览动图
```

---

## 硬件与按键

| 项目 | 取值 |
|---|---|
| 主控 | ESP32 DevKit（ESP-WROOM-32） |
| OLED | SSD1306 128×64，I²C 地址 0x3C |
| I²C | SDA = GPIO21，SCL = GPIO22 |
| 按键 | GPIO33 → GND，`INPUT_PULLUP`，按下为低 |

官方 Demo 原生是 **UP / DOWN / OK 三键**；本移植只用一个按键，映射如下：

| 动作 | 映射到 KK_UI |
|---|---|
| 短按（< 2 s） | `KK_UI_KEY_DOWN`（下移 / 切换焦点 / 加值） |
| 长按（≥ 2 s） | `KK_UI_KEY_OK`（进入 / 确认 / 退出） |

进入菜单后仍可用「返回」项退出。要接三个按键，把 `kk-ui-demo.ino` 里的单键逻辑换成三个引脚即可，KK_UI 原生支持。

---

## 编译与烧录

依赖：**Arduino-ESP32 core 4.0.0**（仅用内置 `Wire` 库，无第三方库）。

```powershell
$cli = "$env:LOCALAPPDATA\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
$cfg = "$env:USERPROFILE\.arduinoIDE\arduino-cli.yaml"
& $cli --config-file $cfg compile --fqbn "esp32:esp32:esp32" <本目录>
```

已验证编译结果：`Sketch uses 341421 bytes (26%) of program storage space.`

烧录（COM 口按实际改）：

```powershell
& $cli --config-file $cfg upload -p COM3 --fqbn "esp32:esp32:esp32" <本目录>
```

---

## 页面内容

- 首页四个图标入口：设置、数据监测、波形、关于设备
- 设置菜单：屏幕亮度（10–100%，实时预览对比度）、开关、组件演示、确认框、消息框、Toast
- 组件演示：动画间隔、显示条目、禁用条目、操作示例
- 数据监测：运行时间、亮度参数、开关状态、动画间隔、亮度控制状态
- 波形：自动/手动进度条 + FPS 统计

---

## 说明与已知限制

- 驱动只实现**阻塞刷新**，IT/DMA 返回 `OLED_UNSUPPORTED`；KK_UI 已相应设为阻塞模式。
- 单键方案不能上移（只能循环下移），这是单按键的固有限制。
- 屏幕亮度通过 `OLED_SetContrast()` 已接入实屏；Demo 中"亮度控制状态"按驱动能力显示。
- 本仓库仅完成**编译验证**；烧录与实屏显示请在目标硬件上自行验证。
- 本仓库不是 KK_UI 官方发布，只是按官方 Skill 流程完成的 **ESP32 移植示例**。原仓库地址：**https://gitee.com/keysking/kk_ui**

---

## 许可

上游 KK_UI / KK_OLED 为 MIT，见 [LICENSE](LICENSE)。本仓库新增的 ESP32 驱动与入口同样以 MIT 提供。
